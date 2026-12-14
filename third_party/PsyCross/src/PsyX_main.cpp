#include "PsyX_main.h"
#include "cd/PsyX_CDStream.h"

#include "PsyX/PsyX_version.h"
#include "PsyX/PsyX_globals.h"
#include "PsyX/PsyX_public.h"
#include "PsyX/util/timer.h"

#include "gpu/PsyX_GPU.h"
#include "pad/PsyX_pad.h"

#include "platform.h"
#include "util/crash_handler.h"

#include "psx/libetc.h"
#include "psx/libgte.h"
#include "psx/libgpu.h"
#include "psx/libspu.h"

#include <assert.h>
#include <string.h>

#include <stdio.h>
#include <SDL.h>

#include "PsyX/PsyX_render.h"

#ifdef _WIN32
#include <pla.h>
#endif // _WIN32

#ifdef __EMSCRIPTEN__
int strcasecmp(const char* _l, const char* _r)
{
	const u_char* l = (u_char*)_l, * r = (u_char*)_r;
	for (; *l && *r && (*l == *r || tolower(*l) == tolower(*r)); l++, r++);
	return tolower(*l) - tolower(*r);
}
#elif !defined(_WIN32)
#include <strings.h>
#endif

SDL_Window* g_window = NULL;
int g_swapInterval = 1;
int g_enableSwapInterval = 1;
int g_skipSwapInterval = 0;
timerCtx_t g_vblTimer;

int							g_cfg_swapInterval = 1;	/* Tenchu port: vsync on (TENCHU_VSYNC=0: off) */
PsyXKeyboardMapping			g_cfg_keyboardMapping;
PsyXControllerMapping		g_cfg_controllerMapping;
GameOnTextInputHandler		g_cfg_gameOnTextInput = NULL;

GameDebugKeysHandlerFunc	g_dbg_gameDebugKeys = NULL;
GameDebugMouseHandlerFunc	g_dbg_gameDebugMouse = NULL;
int							g_dbg_polygonSelected = 0;

enum EPsxCounters
{
	PsxCounter_VBLANK,

	PsxCounter_Num
};

volatile int g_psxSysCounters[PsxCounter_Num];

SDL_Thread* g_intrThread = NULL;
/* Tenchu port: the interrupt thread runs game callbacks, which store stack addresses in 32-bit fields,
   so its stack must be in the low mapped area (src/port/psxmem.c) */
extern "C" void* psx_start_low_thread(int (*fn)(void*), void* data);
extern "C" void psx_join_low_thread(void* t);
static void* g_intrThreadLow = NULL;
SDL_mutex* g_intrMutex = NULL;
volatile char g_stopIntrThread = 0;

/* Tenchu port: app lifecycle (Android). See PsyX_main.h. */
volatile int g_psyxSuspended = 0;
static SDL_threadID s_gameThreadId = 0;		// the thread of PsyX_Initialise: the GL context and the event pump
extern "C" void PsyX_SPUAL_Pause(int pause);

#if defined(_LANGUAGE_C_PLUS_PLUS)||defined(__cplusplus)||defined(c_plusplus)
extern "C" {
#endif

extern void(*vsync_callback)(void);

#if defined(_LANGUAGE_C_PLUS_PLUS)||defined(__cplusplus)||defined(c_plusplus)
}
#endif

extern int	PsyX_Pad_InitSystem();
extern void PsyX_Pad_Event_ControllerRemoved(Sint32 deviceId);
extern void PsyX_Pad_Event_ControllerAdded(Sint32 deviceId);

extern int	GR_InitialisePSX();
extern int	GR_InitialiseRender(char* windowName, int width, int height, int fullscreen);

extern void GR_ResetDevice();
extern void GR_RestoreDevice();
extern void GR_Shutdown();
extern void GR_BeginScene();
extern void GR_EndScene();
extern void GR_UpdateSwapIntervalState(int swapInterval);

int g_vmode = -1;
int g_frameSkip = 0;

#ifdef __EMSCRIPTEN__

int g_emIntrInterval = -1;
int g_intrVMode = MODE_NTSC;
double g_emOldDate = 0;

void emIntrCallback(void* userData)
{
	double timestep = g_vmode == MODE_NTSC ? FIXED_TIME_STEP_NTSC : FIXED_TIME_STEP_PAL;

	int newVBlank = (Util_GetHPCTime(&g_vblTimer, 0) / timestep) + g_frameSkip;

	int diff = newVBlank - g_psxSysCounters[PsxCounter_VBLANK];

	while (diff--)
	{
		if (vsync_callback)
			vsync_callback();

		g_psxSysCounters[PsxCounter_VBLANK]++;
	}
}

EM_BOOL emIntrCallback2(double time, void* userData)
{
	emIntrCallback(userData);
	return g_stopIntrThread ? EM_FALSE : EM_TRUE;
}

#endif

int PsyX_Sys_SetVMode(int mode)
{
	int old = g_vmode;
	g_vmode = mode;

#ifdef __EMSCRIPTEN__
	if (old != g_vmode)
	{
		//if(g_emIntrInterval != -1)
		//	emscripten_clear_interval(g_emIntrInterval);
		g_stopIntrThread = 1;

		emscripten_sleep(100);

		g_stopIntrThread = 0;
		emscripten_set_timeout_loop(emIntrCallback2, 1.0, NULL);
	}
#endif

	return old;
}

static void PsyX_Sys_WaitWhileSuspended();

int PsyX_Sys_GetVBlankCount()
{
	PsyX_Sys_WaitWhileSuspended();	// a game loop polling VSync(-1) must not spin forever

	if (g_skipSwapInterval)
	{
		// extra speedup.
		// does not affect `vsync_callback` count
		g_psxSysCounters[PsxCounter_VBLANK] += 1;
		g_frameSkip++;
	}
	
	return g_psxSysCounters[PsxCounter_VBLANK];
}

/* Tenchu port: game time.
   The game's time is the vblank count, and only the clock advances it: the interrupt thread below counts
   vblanks on a fixed schedule of CLOCK_MONOTONIC (NTSC 59.94 Hz, PAL 50 Hz), whatever the display does.
   VSync(0) / VSync(n) wait on that count as on the PS1 (they did not wait at all for n >= 2, so the
   game ran as fast as the presents went: the display's refresh rate under vsync).
   For smooth motion the presents go out under vsync, and when the display's refresh is a whole multiple
   of the PS1 rate (60, 120, 240 Hz; 90 Hz for a 30 fps game: 3 refreshes a frame) the vblank period is
   taken from the display (1/60 s instead of 1/59.94: 0.1% faster), so a game frame always covers the
   same number of refreshes:
   - Android: each frame carries the time of the vblank after the one it was drawn on as its
     presentation time (EGL_ANDROID_presentation_time), so it is shown on the first refresh from then on,
     independent of how long it took to draw;
   - elsewhere: when a swap blocks (vsync), it returns at a refresh, and the vblank schedule is pulled
     towards ~2.5 ms before the refreshes (a phase lock: it also absorbs the small rate error of the display).
   Other refresh rates (75, 144 Hz) keep the 59.94 Hz clock; the frames then cover an uneven number of
   refreshes (144 Hz: 5,5,5,5,4 for 30 fps), which no pacing can avoid. Gaps (the app paused, a stall)
   restart the schedule: missed vblanks are dropped, never run as a burst. */
#include <atomic>
#include <math.h>
#include <errno.h>
#if !defined(_WIN32)
#include <time.h>
#endif

static double PsyX_Clock()	// seconds; CLOCK_MONOTONIC is the clock of EGL presentation times
{
#if defined(_WIN32)
	return (double)SDL_GetPerformanceCounter() / (double)SDL_GetPerformanceFrequency();
#else
	struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
#endif
}

static void PsyX_SleepUntil(double t)
{
#if defined(_WIN32) || defined(__EMSCRIPTEN__)
	const double d = t - PsyX_Clock();
	if (d > 0.0)
		SDL_Delay((Uint32)(d * 1000.0));
#else
	struct timespec ts;
	ts.tv_sec = (time_t)t;
	ts.tv_nsec = (long)((t - (double)ts.tv_sec) * 1e9);
	if (ts.tv_nsec >= 1000000000L)
	{
		ts.tv_sec++;
		ts.tv_nsec -= 1000000000L;
	}
	while (clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &ts, NULL) == EINTR) {}
#endif
}

#define PSYX_NTSC_PERIOD	(1001.0 / 60000.0)
static std::atomic<double> s_vblPeriod(PSYX_NTSC_PERIOD);	// the vblank period in use
static std::atomic<double> s_vblShift(0.0);			// phase correction for the schedule (s), from the presents
static std::atomic<double> s_vblLastTime(0.0);		// scheduled time of the last vblank
static double s_refreshPeriod = 0.0;				// display refresh the vblank period is a multiple of (0: none)
static SDL_mutex* s_vblMutex = NULL;				// with s_vblCond: a game thread waits for the next vblank
static SDL_cond* s_vblCond = NULL;

int intrThreadMain(void* data)
{
	double nextVbl = 0.0;

	while (!g_stopIntrThread)
	{
		// Tenchu port: no vblanks (and no game callbacks) while the app is in the background
		if (g_psyxSuspended)
		{
			SDL_Delay(10);
			nextVbl = 0.0;
			s_vblShift.store(0.0);
			continue;
		}

		const double period = s_vblPeriod.load();
		const double now = PsyX_Clock();

		if (nextVbl == 0.0)
			nextVbl = now + period;
		nextVbl += s_vblShift.exchange(0.0);

		if (now < nextVbl)
		{
			// wake at least every 10 ms to see the app being paused or the thread being stopped
			PsyX_SleepUntil(nextVbl < now + 0.010 ? nextVbl : now + 0.010);
			continue;
		}

		SDL_LockMutex(g_intrMutex);

		if (vsync_callback)
			vsync_callback();

		SDL_UnlockMutex(g_intrMutex);

		// do vblank events
		s_vblLastTime.store(nextVbl);
		SDL_LockMutex(s_vblMutex);
		g_psxSysCounters[PsxCounter_VBLANK]++;
		SDL_CondBroadcast(s_vblCond);
		SDL_UnlockMutex(s_vblMutex);

		// counted against a schedule (next = previous + period), not by restarting a timer at each
		// vblank (that lost the time past each step: 30 fps games drifted against a 60 Hz display)
		nextVbl += period;

		// more than a vblank behind (the process was stopped, a debugger, a long stall): restart the
		// schedule instead of a burst of vblanks
		if (now - nextVbl > period)
			nextVbl = now + period;
	}

	return 0;
}

/* waits until the vblank count reaches target */
static void PsyX_Sys_WaitVBlank(int target)
{
	while (PsyX_Sys_GetVBlankCount() - target < 0)	// pumps the events while the app is in the background
	{
#ifdef __EMSCRIPTEN__
		emscripten_sleep(1);
#else
		SDL_LockMutex(s_vblMutex);
		if (g_psxSysCounters[PsxCounter_VBLANK] - target < 0 && !g_psyxSuspended)
			SDL_CondWaitTimeout(s_vblCond, s_vblMutex, 20);
		SDL_UnlockMutex(s_vblMutex);
#endif
	}
}

static int s_lastVSync = 0;				// the vblank the last waiting VSync returned on
static double s_lastVSyncTime = 0.0;	// and its time

/* VSync(0): waits for the next vblank. VSync(n), n >= 2: waits until n vblanks have passed since the
   last waiting VSync, and at least for the next one (libetc: Vcount >= last + n - 1, then the vblank) */
extern "C" int PsyX_Sys_VSyncWait(int mode)
{
	const int now = PsyX_Sys_GetVBlankCount();
	int target = now + 1;

	if (mode > 1 && s_lastVSync + mode - target > 0)
		target = s_lastVSync + mode;

	PsyX_Sys_WaitVBlank(target);

	s_lastVSync = PsyX_Sys_GetVBlankCount();
	s_lastVSyncTime = s_vblLastTime.load();
	return s_lastVSync;
}

/* VSync(1): the time since the last waiting VSync, in horizontal lines (the game uses it to skip a frame
   when it is late) */
extern "C" int PsyX_Sys_VSyncHCount()
{
	const int lines = g_vmode == MODE_PAL ? 314 : 263;
	double t = PsyX_Clock() - s_lastVSyncTime;
	if (t < 0.0)
		t = 0.0;
	const double h = t / s_vblPeriod.load() * lines;
	return h > 65535.0 ? 65535 : (int)h;
}

/* the vblank period for this display (see above). refresh: the display's (Hz, 0 unknown) */
static void PsyX_UpdateVBlankRate(int refresh, int vsync)
{
	const double base = g_vmode == MODE_PAL ? 50.0 : 1.0 / PSYX_NTSC_PERIOD;
	double period = 1.0 / base;
	double refreshPeriod = 0.0;

	if (vsync && refresh > 0)
	{
		// SDL truncates the rate: 59 and 119 are 59.94 and 119.88 Hz
		const double r = (refresh % 60 == 59) ? (refresh + 1) * 1000.0 / 1001.0 : (double)refresh;
		int k;

		for (k = 1; k <= 8; k++)		// whole refreshes per vblank
		{
			if (fabs(r / k - base) < base * 0.006)
			{
				period = k / r;
				refreshPeriod = 1.0 / r;
				break;
			}
		}

		if (refreshPeriod == 0.0)		// whole refreshes per two vblanks (90 Hz)
		{
			for (k = 1; k <= 15; k += 2)
			{
				if (fabs(2.0 * r / k - base) < base * 0.006)
				{
					period = k / (2.0 * r);
					break;
				}
			}
		}
	}

	s_refreshPeriod = refreshPeriod;
	if (s_vblPeriod.load() != period)
	{
		s_vblPeriod.store(period);
		eprintinfo("vblank clock: %.3f Hz (display %d Hz, vsync %s)\n", 1.0 / period, refresh, vsync ? "on" : "off");
	}
}

#if defined(__ANDROID__)
#include <dlfcn.h>
#include <stdint.h>
/* EGL_ANDROID_presentation_time: the time (CLOCK_MONOTONIC) the next swapped frame is to be shown at */
static int PsyX_SetPresentationTime(double t)
{
	typedef void* (*GetCurrentDisplay_t)(void);
	typedef void* (*GetCurrentSurface_t)(int);
	typedef const char* (*QueryString_t)(void*, int);
	typedef void* (*GetProcAddress_t)(const char*);
	typedef unsigned (*PresentationTime_t)(void*, void*, int64_t);
	static int state = -1;
	static GetCurrentDisplay_t getDisplay;
	static GetCurrentSurface_t getSurface;
	static PresentationTime_t presentationTime;

	if (state < 0)
	{
		state = 0;
		const char* e = getenv("TENCHU_PRESENT_TIME");
		void* lib = (e && *e == '0') ? NULL : dlopen("libEGL.so", RTLD_NOW);
		if (lib)
		{
			getDisplay = (GetCurrentDisplay_t)dlsym(lib, "eglGetCurrentDisplay");
			getSurface = (GetCurrentSurface_t)dlsym(lib, "eglGetCurrentSurface");
			QueryString_t queryString = (QueryString_t)dlsym(lib, "eglQueryString");
			GetProcAddress_t getProc = (GetProcAddress_t)dlsym(lib, "eglGetProcAddress");
			void* dpy = getDisplay ? getDisplay() : NULL;
			const char* ext = (dpy && queryString) ? queryString(dpy, 0x3055 /* EGL_EXTENSIONS */) : NULL;
			if (getSurface && getProc && ext && strstr(ext, "EGL_ANDROID_presentation_time"))
				presentationTime = (PresentationTime_t)getProc("eglPresentationTimeANDROID");
			state = presentationTime != NULL;
		}
		eprintinfo("frame presentation times: %s\n", state ? "EGL_ANDROID_presentation_time" : "not available");
	}

	if (!state)
		return 0;

	void* dpy = getDisplay();
	void* surface = getSurface(0x3059 /* EGL_DRAW */);
	if (!dpy || !surface)
		return 0;

	return presentationTime(dpy, surface, (int64_t)(t * 1e9)) != 0;
}
#endif

static int PsyX_Sys_InitialiseCore()
{
#ifdef __EMSCRIPTEN__
	Util_InitHPCTimer(&g_vblTimer);
#else

	s_vblMutex = SDL_CreateMutex();
	s_vblCond = SDL_CreateCond();
	g_intrMutex = SDL_CreateMutex();
	g_intrThreadLow = psx_start_low_thread(intrThreadMain, NULL);
	g_intrThread = (SDL_Thread*)g_intrThreadLow;

	if (NULL == g_intrThread)
	{
		eprinterr("SDL_CreateThread failed: %s\n", SDL_GetError());
		return 0;
	}
	
	if (NULL == g_intrMutex || NULL == s_vblMutex || NULL == s_vblCond)
	{
		eprinterr("SDL_CreateMutex failed: %s\n", SDL_GetError());
		return 0;
	}
#endif
	return 1;
}

static void PsyX_Sys_InitialiseInput()
{
	g_cfg_keyboardMapping.kc_square = SDL_SCANCODE_X;
	g_cfg_keyboardMapping.kc_circle = SDL_SCANCODE_V;
	g_cfg_keyboardMapping.kc_triangle = SDL_SCANCODE_Z;
	g_cfg_keyboardMapping.kc_cross = SDL_SCANCODE_C;

	g_cfg_keyboardMapping.kc_l1 = SDL_SCANCODE_LSHIFT;
	g_cfg_keyboardMapping.kc_l2 = SDL_SCANCODE_LCTRL;
	g_cfg_keyboardMapping.kc_l3 = SDL_SCANCODE_LEFTBRACKET;

	g_cfg_keyboardMapping.kc_r1 = SDL_SCANCODE_RSHIFT;
	g_cfg_keyboardMapping.kc_r2 = SDL_SCANCODE_RCTRL;
	g_cfg_keyboardMapping.kc_r3 = SDL_SCANCODE_RIGHTBRACKET;

	g_cfg_keyboardMapping.kc_dpad_up = SDL_SCANCODE_UP;
	g_cfg_keyboardMapping.kc_dpad_down = SDL_SCANCODE_DOWN;
	g_cfg_keyboardMapping.kc_dpad_left = SDL_SCANCODE_LEFT;
	g_cfg_keyboardMapping.kc_dpad_right = SDL_SCANCODE_RIGHT;

	g_cfg_keyboardMapping.kc_select = SDL_SCANCODE_SPACE;
	g_cfg_keyboardMapping.kc_start = SDL_SCANCODE_RETURN;

	//----------------
	g_cfg_controllerMapping.gc_square = SDL_CONTROLLER_BUTTON_X;
	g_cfg_controllerMapping.gc_circle = SDL_CONTROLLER_BUTTON_B;
	g_cfg_controllerMapping.gc_triangle = SDL_CONTROLLER_BUTTON_Y;
	g_cfg_controllerMapping.gc_cross = SDL_CONTROLLER_BUTTON_A;

	g_cfg_controllerMapping.gc_l1 = SDL_CONTROLLER_BUTTON_LEFTSHOULDER;
	g_cfg_controllerMapping.gc_l2 = SDL_CONTROLLER_AXIS_TRIGGERLEFT | CONTROLLER_MAP_FLAG_AXIS;
	g_cfg_controllerMapping.gc_l3 = SDL_CONTROLLER_BUTTON_LEFTSTICK;

	g_cfg_controllerMapping.gc_r1 = SDL_CONTROLLER_BUTTON_RIGHTSHOULDER;
	g_cfg_controllerMapping.gc_r2 = SDL_CONTROLLER_AXIS_TRIGGERRIGHT | CONTROLLER_MAP_FLAG_AXIS;
	g_cfg_controllerMapping.gc_r3 = SDL_CONTROLLER_BUTTON_RIGHTSTICK;

	g_cfg_controllerMapping.gc_dpad_up = SDL_CONTROLLER_BUTTON_DPAD_UP;
	g_cfg_controllerMapping.gc_dpad_down = SDL_CONTROLLER_BUTTON_DPAD_DOWN;
	g_cfg_controllerMapping.gc_dpad_left = SDL_CONTROLLER_BUTTON_DPAD_LEFT;
	g_cfg_controllerMapping.gc_dpad_right = SDL_CONTROLLER_BUTTON_DPAD_RIGHT;

	g_cfg_controllerMapping.gc_select = SDL_CONTROLLER_BUTTON_BACK;
	g_cfg_controllerMapping.gc_start = SDL_CONTROLLER_BUTTON_START;

	g_cfg_controllerMapping.gc_axis_left_x = SDL_CONTROLLER_AXIS_LEFTX | CONTROLLER_MAP_FLAG_AXIS;
	g_cfg_controllerMapping.gc_axis_left_y = SDL_CONTROLLER_AXIS_LEFTY | CONTROLLER_MAP_FLAG_AXIS;
	g_cfg_controllerMapping.gc_axis_right_x = SDL_CONTROLLER_AXIS_RIGHTX | CONTROLLER_MAP_FLAG_AXIS;
	g_cfg_controllerMapping.gc_axis_right_y = SDL_CONTROLLER_AXIS_RIGHTY | CONTROLLER_MAP_FLAG_AXIS;

	PsyX_Pad_InitSystem();
}

#ifdef __GNUC__
#define _stricmp(s1, s2) strcasecmp(s1, s2)
#endif

// Keyboard mapping lookup
int PsyX_LookupKeyboardMapping(const char* str, int default_value)
{
	const char* scancodeName;
	int i;

	if (str)
	{
		if (!_stricmp("NONE", str))
			return SDL_SCANCODE_UNKNOWN;

		for (i = 0; i < SDL_NUM_SCANCODES; i++)
		{
			scancodeName = SDL_GetScancodeName((SDL_Scancode)i);

			if (strlen(scancodeName) && !_stricmp(scancodeName, str))
			{
				return i;
			}
		}
	}

	return default_value;
}

// Game controller mapping lookup
// Available controller binds(refer to SDL2 game controller)
//
// Axes:
//	leftx lefty
//	rightx righty
//	lefttrigger righttrigger
//
// NOTE: adding `-` before axis names makes it inverse, so `-leftx` inverse left stick X axis
//
// Buttons:
// 	a, b, x, y
// 	back guide start
// 	leftstick rightstick
// 	leftshoulder rightshoulder
// 	dpup dpdown dpleft dpright

int PsyX_LookupGameControllerMapping(const char* str, int default_value)
{
	const char* axisStr;
	const char* buttonOrAxisName;
	int i, axisFlags;

	if (str)
	{
		axisFlags = CONTROLLER_MAP_FLAG_AXIS;
		axisStr = str;

		if (*axisStr == '-')
		{
			axisFlags |= CONTROLLER_MAP_FLAG_INVERSE;
			axisStr++;
		}

		if (!_stricmp("NONE", str))
			return SDL_CONTROLLER_BUTTON_INVALID;

		// check buttons
		for (i = 0; i < SDL_CONTROLLER_BUTTON_MAX; i++)
		{
			buttonOrAxisName = SDL_GameControllerGetStringForButton((SDL_GameControllerButton)i);

			if (strlen(buttonOrAxisName) && !_stricmp(buttonOrAxisName, str))
			{
				return i;
			}
		}

		// Check axes
		for (i = 0; i < SDL_CONTROLLER_AXIS_MAX; i++)
		{
			buttonOrAxisName = SDL_GameControllerGetStringForAxis((SDL_GameControllerAxis)i);

			if (strlen(buttonOrAxisName) && !_stricmp(buttonOrAxisName, axisStr))
			{
				return i | axisFlags;
			}
		}
	}

	return default_value;
}

char* g_appNameStr = NULL;

void PsyX_GetWindowName(char* buffer)
{
#ifdef _DEBUG
	sprintf(buffer, "%s | Debug", g_appNameStr);
#else
	sprintf(buffer, "%s", g_appNameStr);
#endif
}

FILE* g_logStream = NULL;

// intialise logging
void PsyX_Log_Initialise()
{
	char appLogFilename[128];
	sprintf(appLogFilename, "%s.log", g_appNameStr);

	g_logStream = fopen(appLogFilename, "wb");

	if (!g_logStream)
		eprinterr("Error - cannot create log file '%s'\n", appLogFilename);
}

void PsyX_Log_Finalise()
{
	PsyX_Log_Warning("---- LOG CLOSED ----\n");

	if (g_logStream)
		fclose(g_logStream);

	g_logStream = NULL;
}

void PsyX_Log_Flush()
{
	if (g_logStream)
		fflush(g_logStream);
}

// spew types
typedef enum
{
	SPEW_NORM,
	SPEW_INFO,
	SPEW_WARNING,
	SPEW_ERROR,
	SPEW_SUCCESS,
}SpewType_t;

#ifdef _WIN32
static unsigned short g_InitialColor = 0xFFFF;
static unsigned short g_LastColor = 0xFFFF;
static unsigned short g_BadColor = 0xFFFF;
static WORD g_BackgroundFlags = 0xFFFF;
CRITICAL_SECTION g_SpewCS;
char g_bSpewCSInitted = 0;

static void Spew_GetInitialColors()
{
	// Get the old background attributes.
	CONSOLE_SCREEN_BUFFER_INFO oldInfo;
	GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &oldInfo);
	g_InitialColor = g_LastColor = oldInfo.wAttributes & (FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
	g_BackgroundFlags = oldInfo.wAttributes & (BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_INTENSITY);

	g_BadColor = 0;
	if (g_BackgroundFlags & BACKGROUND_RED)
		g_BadColor |= FOREGROUND_RED;
	if (g_BackgroundFlags & BACKGROUND_GREEN)
		g_BadColor |= FOREGROUND_GREEN;
	if (g_BackgroundFlags & BACKGROUND_BLUE)
		g_BadColor |= FOREGROUND_BLUE;
	if (g_BackgroundFlags & BACKGROUND_INTENSITY)
		g_BadColor |= FOREGROUND_INTENSITY;
}

static WORD Spew_SetConsoleTextColor(int red, int green, int blue, int intensity)
{
	WORD ret = g_LastColor;

	g_LastColor = 0;
	if (red)	g_LastColor |= FOREGROUND_RED;
	if (green) g_LastColor |= FOREGROUND_GREEN;
	if (blue)  g_LastColor |= FOREGROUND_BLUE;
	if (intensity) g_LastColor |= FOREGROUND_INTENSITY;

	// Just use the initial color if there's a match...
	if (g_LastColor == g_BadColor)
		g_LastColor = g_InitialColor;

	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), g_LastColor | g_BackgroundFlags);
	return ret;
}

static void Spew_RestoreConsoleTextColor(WORD color)
{
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color | g_BackgroundFlags);
	g_LastColor = color;
}

void Spew_ConDebugSpew(SpewType_t type, char* text)
{
	// Hopefully two threads won't call this simultaneously right at the start!
	if (!g_bSpewCSInitted)
	{
		Spew_GetInitialColors();
		InitializeCriticalSection(&g_SpewCS);
		g_bSpewCSInitted = 1;
	}

	WORD old;
	EnterCriticalSection(&g_SpewCS);
	{
		if (type == SPEW_NORM)
		{
			old = Spew_SetConsoleTextColor(1, 1, 1, 0);
		}
		else if (type == SPEW_WARNING)
		{
			old = Spew_SetConsoleTextColor(1, 1, 0, 1);
		}
		else if (type == SPEW_SUCCESS)
		{
			old = Spew_SetConsoleTextColor(0, 1, 0, 1);
		}
		else if (type == SPEW_ERROR)
		{
			old = Spew_SetConsoleTextColor(1, 0, 0, 1);
		}
		else if (type == SPEW_INFO)
		{
			old = Spew_SetConsoleTextColor(0, 1, 1, 1);
		}
		else
		{
			old = Spew_SetConsoleTextColor(1, 1, 1, 1);
		}

		OutputDebugStringA(text);
		printf("%s", text);

		Spew_RestoreConsoleTextColor(old);
	}
	LeaveCriticalSection(&g_SpewCS);
}
#endif

void PrintMessageToOutput(SpewType_t spewtype, char const* pMsgFormat, va_list args)
{
	static char pTempBuffer[4096];
	int len = 0;
	vsprintf(&pTempBuffer[len], pMsgFormat, args);

#ifdef WIN32
	Spew_ConDebugSpew(spewtype, pTempBuffer);
#elif defined(__EMSCRIPTEN__)
	if (spewtype == SPEW_INFO)
	{
		EM_ASM({
			console.info(UTF8ToString($0));
		}, pTempBuffer);
	}
	else if (spewtype == SPEW_WARNING)
	{
		EM_ASM({
			console.warn(UTF8ToString($0));
		}, pTempBuffer);
	}
	else if (spewtype == SPEW_ERROR)
	{
		EM_ASM({
			console.error(UTF8ToString($0));
		}, pTempBuffer);
	}
	else
	{
		EM_ASM({
			console.log(UTF8ToString($0));
		}, pTempBuffer);
	}
#else
	printf(pTempBuffer);
#endif

	if(g_logStream)
		fprintf(g_logStream, pTempBuffer);
}

void PsyX_Log(const char* fmt, ...)
{
	va_list		argptr;

	va_start(argptr, fmt);
	PrintMessageToOutput(SPEW_NORM, fmt, argptr);
	va_end(argptr);
}

void PsyX_Log_Info(const char* fmt, ...)
{
	va_list		argptr;

	va_start(argptr, fmt);
	PrintMessageToOutput(SPEW_INFO, fmt, argptr);
	va_end(argptr);
}

void PsyX_Log_Warning(const char* fmt, ...)
{
	va_list		argptr;

	va_start(argptr, fmt);
	PrintMessageToOutput(SPEW_WARNING, fmt, argptr);
	va_end(argptr);
}

void PsyX_Log_Error(const char* fmt, ...)
{
	va_list		argptr;

	va_start(argptr, fmt);
	PrintMessageToOutput(SPEW_ERROR, fmt, argptr);
	va_end(argptr);
}

void PsyX_Log_Success(const char* fmt, ...)
{
	va_list		argptr;

	va_start(argptr, fmt);
	PrintMessageToOutput(SPEW_SUCCESS, fmt, argptr);
	va_end(argptr);
}


void PsyX_Initialise(char* appName, int width, int height, int fullscreen)
{
	char windowNameStr[128];

	g_appNameStr = appName;

	InstallExceptionHandler();

	PsyX_Log_Initialise();
	PsyX_GetWindowName(windowNameStr);

#if defined(_WIN32) && defined(_DEBUG)
	if (AllocConsole())
	{
		freopen("CONOUT$", "w", stdout);
		SetConsoleTitleA(windowNameStr);
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_RED);
	}
#endif

	eprintinfo("Initialising Psy-X %d.%d\n", PSYX_MAJOR_VERSION, PSYX_MINOR_VERSION);
	eprintinfo("Build date: %s:%s\n", PSYX_COMPILE_DATE, PSYX_COMPILE_TIME);

#if defined(__EMSCRIPTEN__)
	SDL_SetHint(SDL_HINT_EMSCRIPTEN_ASYNCIFY, "0");
#endif

	/* Tenchu port: Android. SDL's event pump blocks this thread while the activity is paused, after
	   SDL_APP_DIDENTERBACKGROUND has been read (SDL's default, set here so it is not lost), and keeps the
	   EGL context; if the context is lost anyway, SDL makes a new one and sends SDL_RENDER_DEVICE_RESET
	   (GR_RestoreDevice). */
	SDL_SetHint(SDL_HINT_ANDROID_BLOCK_ON_PAUSE, "1");
	s_gameThreadId = SDL_ThreadID();
	
	if (SDL_Init(SDL_INIT_VIDEO) != 0)
	{
		eprinterr("Failed to initialise SDL\n");
		PsyX_Shutdown();
		return;
	}
	
	if (!GR_InitialiseRender(windowNameStr, width, height, fullscreen))
	{
		eprinterr("Failed to Intialise Window\n");
		PsyX_Shutdown();
		return;
	}

	if (!PsyX_Sys_InitialiseCore())
	{
		eprinterr("Failed to Intialise Psy-X Core.\n");
		PsyX_Shutdown();
		return;
	}

	if (!GR_InitialisePSX())
	{
		eprinterr("Failed to Intialise PSX.\n");
		PsyX_Shutdown();
		return;
	}

	PsyX_Sys_InitialiseInput();

	// set shutdown function (PSX apps usualy don't exit)
	atexit(PsyX_Shutdown);

	// disable cursor visibility
	SDL_ShowCursor(0);
}

void PsyX_GetScreenSize(int* screenWidth, int* screenHeight)
{
	SDL_GetWindowSize(g_window, screenWidth, screenHeight);
}

void PsyX_SetCursorPosition(int x, int y)
{
	SDL_WarpMouseInWindow(g_window, x, y);
}

extern void PsyX_SetCursorRelative(int enable)
{
	SDL_SetRelativeMouseMode((SDL_bool)enable);
}

void PsyX_Sys_DoDebugKeys(int nKey, char down); // forward decl
void PsyX_Sys_DoDebugMouseMotion(int x, int y, int dx, int dy);

void PsyX_Exit();

int g_activeKeyboardControllers = 0x1;
int g_altKeyState = 0;

/* Tenchu port: the app goes to the background / comes back */
void PsyX_Sys_Suspend(int suspend)
{
	suspend = suspend != 0;
	if (g_psyxSuspended == suspend)
		return;

	eprintinfo("app %s (vblank %d)\n", suspend ? "in the background: suspended" : "in the foreground: resumed",
		g_psxSysCounters[PsxCounter_VBLANK]);
	g_psyxSuspended = suspend;
	PsyX_SPUAL_Pause(suspend);
}

/* Tenchu port, testing without a device: TENCHU_LIFECYCLE=<frame>[c][,...] sends the events of the app
   going to the background at that presented frame, keeps it there 2 s (as SDL's blocking pump), and
   brings it back; with 'c' the GL context is replaced by a new one meanwhile (SDL_RENDER_DEVICE_RESET,
   as android_egl_context_restore does when the old context is gone). */
extern "C" int g_tenchuFrame;
static void PsyX_Sys_LifecycleTest()
{
	static const char* spec = getenv("TENCHU_LIFECYCLE");
	static int pending = 0;		// 1: in the background, 2: and the context is to be lost
	static int lastFrame = -1;
	SDL_Event ev;

	if (!spec)
		return;

	if (pending && g_psyxSuspended)
	{
		const int vbl = g_psxSysCounters[PsxCounter_VBLANK];
		SDL_Delay(2000);
		eprintinfo("lifecycle test: 2 s in the background, vblanks meanwhile: %d\n", g_psxSysCounters[PsxCounter_VBLANK] - vbl);

		if (pending == 2)
		{
			SDL_GLContext old = SDL_GL_GetCurrentContext();
			SDL_GL_MakeCurrent(g_window, NULL);
			SDL_GL_DeleteContext(old);
			SDL_GLContext ctx = SDL_GL_CreateContext(g_window);
			SDL_GL_MakeCurrent(g_window, ctx);
			eprintinfo("lifecycle test: GL context %p replaced by %p\n", (void*)old, (void*)ctx);
			ev.type = SDL_RENDER_DEVICE_RESET;
			SDL_PushEvent(&ev);
		}
		pending = 0;
		ev.type = SDL_APP_WILLENTERFOREGROUND;
		SDL_PushEvent(&ev);
		ev.type = SDL_APP_DIDENTERFOREGROUND;
		SDL_PushEvent(&ev);
		return;
	}

	if (g_tenchuFrame == lastFrame)
		return;
	lastFrame = g_tenchuFrame;

	char key[32];
	snprintf(key, sizeof key, ",%d", g_tenchuFrame);
	char list[512];
	snprintf(list, sizeof list, ",%s,", spec);
	const char* at = strstr(list, key);
	if (!at || (at[strlen(key)] != ',' && at[strlen(key)] != 'c'))
		return;

	pending = at[strlen(key)] == 'c' ? 2 : 1;
	eprintinfo("lifecycle test: frame %d, to the background%s\n", g_tenchuFrame, pending == 2 ? ", context lost" : "");
	ev.type = SDL_APP_WILLENTERBACKGROUND;
	SDL_PushEvent(&ev);
	ev.type = SDL_APP_DIDENTERBACKGROUND;
	SDL_PushEvent(&ev);
}

void PsyX_Sys_DoPollEvent()
{
	SDL_Event event;

	// SDL's event pump (and the GL context) belong to the game thread
	if (s_gameThreadId && SDL_ThreadID() != s_gameThreadId)
		return;

	PsyX_Sys_LifecycleTest();

	while (SDL_PollEvent(&event))
	{
		switch (event.type)
		{
			/* Tenchu port: app lifecycle (Android). The game thread then blocks in SDL_PollEvent until
			   the app is back; vblanks, CD and audio stand still. */
			case SDL_APP_WILLENTERBACKGROUND:
			case SDL_APP_DIDENTERBACKGROUND:
				PsyX_Sys_Suspend(1);
				break;
			case SDL_APP_DIDENTERFOREGROUND:
				PsyX_Sys_Suspend(0);
				break;
			case SDL_APP_LOWMEMORY:
				eprintwarn("the system is low on memory\n");
				break;
			case SDL_RENDER_DEVICE_RESET:
				// the GL context is new: every GL object is made again, VRAM from its CPU copy
				GR_RestoreDevice();
				break;
			case SDL_CONTROLLERDEVICEADDED:
				PsyX_Pad_Event_ControllerAdded(event.cdevice.which);
				break;
			case SDL_CONTROLLERDEVICEREMOVED:
				PsyX_Pad_Event_ControllerRemoved(event.cdevice.which);
				break;
			case SDL_QUIT:
				PsyX_Exit();
				break;
			case SDL_WINDOWEVENT:
				switch (event.window.event)
				{
				case SDL_WINDOWEVENT_RESIZED:
					g_windowWidth = event.window.data1;
					g_windowHeight = event.window.data2;
					GR_ResetDevice();
					break;
				case SDL_WINDOWEVENT_CLOSE:
					PsyX_Exit();
					break;
				}
				break;
			case SDL_MOUSEMOTION:

				PsyX_Sys_DoDebugMouseMotion(event.motion.x, event.motion.y, event.motion.xrel, event.motion.yrel);
				break;
			case SDL_KEYDOWN:
			case SDL_KEYUP:
			{
				int nKey = event.key.keysym.scancode;

				if (nKey == SDL_SCANCODE_RALT)
				{
					g_altKeyState = (event.type == SDL_KEYDOWN);
				}
				else if (nKey == SDL_SCANCODE_RETURN)
				{
					if (g_altKeyState && event.type == SDL_KEYDOWN)
					{
						int fullscreen = SDL_GetWindowFlags(g_window) & SDL_WINDOW_FULLSCREEN > 0;

						SDL_SetWindowFullscreen(g_window, fullscreen ? 0 : SDL_WINDOW_FULLSCREEN_DESKTOP);

						SDL_GetWindowSize(g_window, &g_windowWidth, &g_windowHeight);
						GR_ResetDevice();
					}
					break;
				}

				// lshift/right shift
				if (nKey == SDL_SCANCODE_RSHIFT)
					nKey = SDL_SCANCODE_LSHIFT;
				else if (nKey == SDL_SCANCODE_RCTRL)
					nKey = SDL_SCANCODE_LCTRL;
				else if (nKey == SDL_SCANCODE_RALT)
					nKey = SDL_SCANCODE_LALT;

				if (g_cfg_gameOnTextInput && nKey == SDL_SCANCODE_BACKSPACE && event.type == SDL_KEYDOWN)
				{
					(g_cfg_gameOnTextInput)(NULL);
				}

				PsyX_Sys_DoDebugKeys(nKey, (event.type == SDL_KEYUP) ? 0 : 1);
				break;
			}
			case SDL_TEXTINPUT:
			{
				if(g_cfg_gameOnTextInput)
					(g_cfg_gameOnTextInput)(event.text.text);
				break;
			}			
		}
	}
}

/* Tenchu port, testing the game speed and the frame pacing without a device:
   TENCHU_TIMING=1 prints, once per wall-clock second, the vblanks counted, the frames presented, the
   game's waiting VSync calls of that second (NTSC: ~60 vblanks; the game ~30 frames) and how long the
   frames stayed on screen (in refreshes with TENCHU_FAKE_REFRESH, else in ms between presents).
   TENCHU_FAKE_REFRESH=<hz> pretends the display refreshes at <hz> under vsync: a present blocks until the
   next refresh, as a swap does (the offscreen driver never blocks); with TENCHU_FAKE_PRESENT_TIME=1 it
   does not block but the frame counts as shown on the first refresh at or after both the present and its
   presentation time, as Android's compositor does with EGL_ANDROID_presentation_time. */
static int PsyX_FakeRefreshRate()
{
	static int hz = -1;
	if (hz < 0)
	{
		const char* e = getenv("TENCHU_FAKE_REFRESH");
		hz = e ? atoi(e) : 0;
		if (hz < 0)
			hz = 0;
	}
	return hz;
}

static int PsyX_FakePresentTime()
{
	static int on = -1;
	if (on < 0)
	{
		const char* e = getenv("TENCHU_FAKE_PRESENT_TIME");
		on = e && *e && *e != '0';
	}
	return on;
}

extern "C" int g_tenchuFrame;
extern "C" int g_psyxVSyncWaits;
int g_psyxVSyncWaits = 0;
static double s_phaseError = 0.0;		// last phase of the vblanks against the refreshes (s)

static void PsyX_TimingReport(double shown)
{
	static int on = -1;
	static double next = 0.0, lastShown = 0.0, minIv = 1e9, maxIv = 0.0;
	static int vbl0, frame0, waits0;
	static int hist[9];
	if (on < 0)
	{
		const char* e = getenv("TENCHU_TIMING");
		on = e && *e && *e != '0';
		next = PsyX_Clock() + 1.0;
		vbl0 = g_psxSysCounters[PsxCounter_VBLANK];
		frame0 = g_tenchuFrame;
		waits0 = g_psyxVSyncWaits;
	}
	if (!on)
		return;

	if (lastShown > 0.0)
	{
		const double iv = shown - lastShown;
		if (iv < minIv) minIv = iv;
		if (iv > maxIv) maxIv = iv;
		const int fake = PsyX_FakeRefreshRate();
		if (fake > 0)
		{
			int n = (int)floor(iv * fake + 0.5);
			hist[n < 0 ? 0 : n > 8 ? 8 : n]++;
		}
	}
	lastShown = shown;

	const double now = PsyX_Clock();
	if (now < next)
		return;

	char buf[160] = "";
	if (PsyX_FakeRefreshRate() > 0)
	{
		int len = snprintf(buf, sizeof buf, "refreshes per frame:");
		for (int i = 0; i < 9; i++)
			if (hist[i])
				len += snprintf(buf + len, sizeof buf - len, " %s%d x%d", i == 8 ? ">=" : "", i, hist[i]);
	}
	else
		snprintf(buf, sizeof buf, "present intervals %.1f..%.1f ms", minIv * 1000.0, maxIv * 1000.0);

	// TENCHU_TIMING_TICKS=<address>: a counter of the game's own logic ticks (MAIN: 0x80095358)
	static const char* ticksEnv = getenv("TENCHU_TIMING_TICKS");
	static int ticks0 = 0;
	char tickBuf[48] = "";
	if (ticksEnv)
	{
		const int ticks = *(volatile int*)(uintptr_t)strtoul(ticksEnv, NULL, 0);
		snprintf(tickBuf, sizeof tickBuf, ", game ticks %d", ticks - ticks0);
		ticks0 = ticks;
	}

	const int vbl = g_psxSysCounters[PsxCounter_VBLANK];
	eprintinfo("timing: vblanks %d, presents %d, game VSync waits %d%s, %s, phase %+.2f ms\n", vbl - vbl0,
		g_tenchuFrame - frame0, g_psyxVSyncWaits - waits0, tickBuf, buf, s_phaseError * 1000.0);
	vbl0 = vbl;
	frame0 = g_tenchuFrame;
	waits0 = g_psyxVSyncWaits;
	memset(hist, 0, sizeof hist);
	minIv = 1e9;
	maxIv = 0.0;
	next = now > next + 1.0 ? now + 1.0 : next + 1.0;
}

/* around each swap of the window (see "game time" above) */
static double s_presentStart = 0.0;
static double s_presentRequested = 0.0;
static int s_presentTimed = 0;		// the frame carries a presentation time

static void PsyX_BeforeSwap()
{
	const int fake = PsyX_FakeRefreshRate();

	// the frame is shown on the vblank after the latest one, as the PS1 shows a new display buffer
	s_presentRequested = s_vblLastTime.load() + s_vblPeriod.load();
	s_presentTimed = 0;

	if (g_cfg_swapInterval && g_enableSwapInterval && !g_skipSwapInterval && !g_psyxSuspended)
	{
		if (fake > 0)
			s_presentTimed = PsyX_FakePresentTime();
#if defined(__ANDROID__)
		else
			s_presentTimed = PsyX_SetPresentationTime(s_presentRequested);
#endif
	}

	s_presentStart = PsyX_Clock();
}

static void PsyX_AfterSwap()
{
	const int fake = PsyX_FakeRefreshRate();
	double shown;

	if (fake > 0)
	{
		const double P = 1.0 / fake;
		if (s_presentTimed)
		{
			const double t = s_presentRequested > s_presentStart ? s_presentRequested : s_presentStart;
			shown = ceil(t / P) * P;
		}
		else
		{
			shown = (floor(PsyX_Clock() / P) + 1.0) * P;
			PsyX_SleepUntil(shown);
		}
	}

	const double end = PsyX_Clock();
	if (fake <= 0)
		shown = end;

	/* a swap that blocked returned at a refresh: lock the vblanks to a little before the refreshes. The game
	   presents right after its VSync wait (the frame was drawn before it), so the swap then waits ~2 ms for
	   the refresh instead of most of one (at 60 Hz that ate the game's frame time: it fell into its frame
	   skip), and the frame shows on the refresh right after its vblank. */
	if (!s_presentTimed && s_refreshPeriod > 0.0 && end - s_presentStart > 0.0005 && !g_psyxSuspended)
	{
		const double P = s_refreshPeriod;
		const double target = -(P * 0.3 < 0.0025 ? P * 0.3 : 0.0025);	// vblank - refresh
		double e = fmod(s_vblLastTime.load() - end, P);
		if (e < -P * 0.5) e += P;
		if (e >= P * 0.5) e -= P;
		s_phaseError = e;

		double corr = -(e - target) * 0.2;
		if (corr > 0.0005) corr = 0.0005;
		if (corr < -0.0005) corr = -0.0005;
		s_vblShift.store(corr);
	}

	PsyX_TimingReport(shown);
}

char begin_scene_flag = 0;

char PsyX_BeginScene()
{
	PsyX_Sys_DoPollEvent();

	if (begin_scene_flag)
		return 0;

	assert(!begin_scene_flag);

	{
		static int vsyncEnv = -1;
		if (vsyncEnv < 0)
		{
			const char* e = getenv("TENCHU_VSYNC");
			vsyncEnv = e ? atoi(e) != 0 : 1;
			if (!vsyncEnv)
				g_cfg_swapInterval = 0;
		}

		int swapInterval = (g_cfg_swapInterval && g_enableSwapInterval && !g_skipSwapInterval) ? g_swapInterval : 0;
		int refresh = 0;

		// Maximum is (ScreenRefreshRate / 2). 
		// If our screen refresh rate is lower than our PSX vmode refresh rate, 
		// we reducing swap interval to maintain the framerate.
		// Example:
		//		target 60fps, 50hz screen = no interval (tearing)
		//		target 30fps, 50hz screen = 60hz interval (less tearing)
		//		target 30fps, 60hz screen = 30hz interval (no tearing)
		SDL_DisplayMode curMode;
		const int display = SDL_GetWindowDisplayIndex(g_window);
		if (SDL_GetCurrentDisplayMode(display < 0 ? 0 : display, &curMode) == 0 ||
			SDL_GetWindowDisplayMode(g_window, &curMode) == 0)
		{
			const int mode_frequency = g_vmode == MODE_PAL ? VBLANK_FREQUENCY_PAL : VBLANK_FREQUENCY_NTSC;
			refresh = curMode.refresh_rate;
			if (refresh > 0 && refresh < mode_frequency - 1)
				swapInterval--;
		}

		if (swapInterval < 0)
			swapInterval = 0;
		
		GR_UpdateSwapIntervalState(swapInterval);

		// Tenchu port: game time follows the clock; a display at a multiple of 60 Hz sets its period
		const int fake = PsyX_FakeRefreshRate();
		if (fake > 0)
			PsyX_UpdateVBlankRate(fake, 1);
		else
			PsyX_UpdateVBlankRate(refresh, swapInterval > 0);
	}

	GR_BeginScene();

	if (activeDrawEnv.isbg)
	{
		const RECT16 clipenv = activeDrawEnv.clip;
		const u_char r = activeDrawEnv.r0;
		const u_char g = activeDrawEnv.g0;
		const u_char b = activeDrawEnv.b0;

		// TODO: clear all affected backbuffers
		//GR_ClearVRAM(clipenv.x, clipenv.y, clipenv.w, clipenv.h, r, g, b);
		GR_Clear(clipenv.x, clipenv.y, clipenv.w, clipenv.h, r, g, b);
	}

	begin_scene_flag = 1;

	PsyX_Log_Flush();

	return 1;
}

uint PsyX_CalcFPS();

/* Tenchu port: on the PS1 the screen always shows VRAM. A game loop that draws (DrawPrim + VSync)
 * without swapping buffers (pause screen, fades) is presented after two vertical blanks. */
static int s_vsyncsSincePresent = 0;
void PsyX_VSyncPresent()
{
	if (begin_scene_flag && ++s_vsyncsSincePresent >= 2)
	{
		if (g_splitIndex > 0)          /* primitives DrawPrim queued; DrawSync would draw them */
			DrawAllSplits();
		PsyX_EndScene();
	}
}

void PsyX_EndScene()
{
	PsyX_MDEC_Update();

	if (!begin_scene_flag)
		return;

	assert(begin_scene_flag);
	begin_scene_flag = 0;
	s_vsyncsSincePresent = 0;

#if USE_PGXP
	PGXP_ClearCache();
#endif

	GR_EndScene();

	/* Tenchu port: on a 24 bit screen (movies) the picture is VRAM itself, shown by PutDispEnv
	   (PsyX_ShowScreen24). A scene drawn meanwhile (ENDING draws its subtitle OT every frame) is neither
	   shown nor stored: storing the window into the display area overwrote the left 320 halfword columns
	   of the 24 bit picture. NOTE: on the PSX 16 bit primitives drawn there would show as garbled 24 bit
	   pixels; they are dropped here. */
	if (activeDispEnv.isrgb24)
		return;

	GR_StoreFrameBuffer(activeDispEnv.disp.x, activeDispEnv.disp.y, activeDispEnv.disp.w, activeDispEnv.disp.h);

	PsyX_BeforeSwap();
	GR_SwapWindow();
	PsyX_AfterSwap();
}

// The GPU can't draw to a 24 bit display, so there is no scene: the picture comes from VRAM alone
void PsyX_ShowScreen24(int x, int y, int w, int h)
{
	if (begin_scene_flag)
		PsyX_EndScene();

	if (!PsyX_BeginScene())		// the events and the swap interval
		return;

	begin_scene_flag = 0;

	GR_ShowVRAM24(x, y, w, h);
	PsyX_BeforeSwap();
	GR_SwapWindow();
	PsyX_AfterSwap();
}

#if !defined(__EMSCRIPTEN__) && !defined(__ANDROID__)
void PsyX_TakeScreenshot()
{
	u_char* pixels = (u_char*)malloc(g_windowWidth * g_windowHeight * 4);
	
#if defined(RENDERER_OGL)
	glReadPixels(0, 0, g_windowWidth, g_windowHeight, GL_BGRA, GL_UNSIGNED_BYTE, pixels);
#elif defined(RENDERER_OGLES)
	glReadPixels(0, 0, g_windowWidth, g_windowHeight, GL_RGBA, GL_UNSIGNED_BYTE, pixels);	// FIXME: is that correct format?
#endif

	SDL_Surface* surface = SDL_CreateRGBSurfaceFrom(pixels, g_windowWidth, g_windowHeight, 8 * 4, g_windowWidth * 4, 0, 0, 0, 0);

	SDL_SaveBMP(surface, "SCREENSHOT.BMP");
	SDL_FreeSurface(surface);

	free(pixels);
}
#endif

void PsyX_Sys_DoDebugMouseMotion(int x, int y, int dx, int dy)
{
	if (g_dbg_gameDebugMouse)
		g_dbg_gameDebugMouse(x, y, dx, dy);
}

void PsyX_Sys_DoDebugKeys(int nKey, char down)
{
	if (g_dbg_gameDebugKeys)
		g_dbg_gameDebugKeys(nKey, down);

#if 1 //def _DEBUG
	if (nKey == SDL_SCANCODE_BACKSPACE)
	{
		if (down)
			g_skipSwapInterval = 1;
		else
			g_skipSwapInterval = 0;
	}
#endif

	if (!down)
	{
		switch (nKey)
		{
#ifdef _DEBUG
		case SDL_SCANCODE_F1:
			g_dbg_wireframeMode ^= 1;
			eprintwarn("wireframe mode: %d\n", g_dbg_wireframeMode);
			break;

		case SDL_SCANCODE_F2:
			g_dbg_texturelessMode ^= 1;
			eprintwarn("textureless mode: %d\n", g_dbg_texturelessMode);
			break;
		case SDL_SCANCODE_UP:
		case SDL_SCANCODE_DOWN:
			if (g_dbg_emulatorPaused)
			{
				g_dbg_polygonSelected += (nKey == SDL_SCANCODE_UP) ? 3 : -3;
			}
			break;
		case SDL_SCANCODE_F10:
			eprintwarn("saving VRAM.TGA\n");
			GR_SaveVRAM("VRAM.TGA", 0, 0, VRAM_WIDTH, VRAM_HEIGHT, 1);
			break;
#endif
#if !defined(__EMSCRIPTEN__) && !defined(__ANDROID__)
		case SDL_SCANCODE_F12:
			eprintwarn("Saving screenshot...\n");
			PsyX_TakeScreenshot();
			break;
#endif
		case SDL_SCANCODE_F3:
			g_cfg_bilinearFiltering ^= 1;
			eprintwarn("filtering mode: %d\n", g_cfg_bilinearFiltering);
			break;
		case SDL_SCANCODE_F4:

			g_activeKeyboardControllers++;
			g_activeKeyboardControllers = g_activeKeyboardControllers % 4;

			if (g_activeKeyboardControllers == 0)
				g_activeKeyboardControllers++;

			eprintwarn("Active keyboard controller: %d\n", g_activeKeyboardControllers);
			break;
		case SDL_SCANCODE_F5:
			g_cfg_pgxpTextureCorrection ^= 1;
			break;
		case SDL_SCANCODE_F6:
			g_cfg_pgxpZBuffer ^= 1;
			break;
		}
	}
}

void PsyX_UpdateInput()
{
	// also poll events here
	PsyX_Sys_DoPollEvent();

	if(!g_altKeyState)
		PsyX_Pad_InternalPadUpdates();
}

uint PsyX_CalcFPS()
{
#define FPS_INTERVAL 1.0

	static unsigned int lastTime = 0;
	static unsigned int currentFps = 0;
	static unsigned int passedFrames = 0;

	lastTime = SDL_GetTicks();

	passedFrames++;
	if (lastTime < SDL_GetTicks() - FPS_INTERVAL * 1000)
	{
		lastTime = SDL_GetTicks();
		currentFps = passedFrames;
		passedFrames = 0;
	}

	return currentFps;
}

void PsyX_SetSwapInterval(int interval)
{
	g_swapInterval = interval;
}

void PsyX_EnableSwapInterval(int enable)
{
	g_enableSwapInterval = enable;
}

/* Tenchu port: while the app is in the background no vblank comes; a game thread waiting for one pumps
   the events (SDL blocks it there until the app is back) instead of spinning */
static void PsyX_Sys_WaitWhileSuspended()
{
	while (g_psyxSuspended && s_gameThreadId && SDL_ThreadID() == s_gameThreadId)
	{
		PsyX_Sys_DoPollEvent();
		if (g_psyxSuspended)
			SDL_Delay(10);		// not blocked by SDL (desktop, or between the events): no busy loop
	}
}

void PsyX_WaitForTimestep(int count)
{
	// waits for `count` vblanks since its last call
	if (!g_skipSwapInterval)
	{	
		static int swapLastVbl = 0;

		PsyX_Sys_WaitVBlank(swapLastVbl + count);
		swapLastVbl = PsyX_Sys_GetVBlankCount();
	}
}

void PsyX_Exit()
{
	exit(0);
}

void PsyX_Shutdown()
{
	if (!g_window)
		return;

	PsyX_CDStream_Stop();

	// quit vblank thread
	if (g_intrThread)
	{
		g_stopIntrThread = 1;

		psx_join_low_thread(g_intrThreadLow);   /* Tenchu port */

		SDL_DestroyMutex(g_intrMutex);
	}

	SDL_DestroyWindow(g_window);
	g_window = NULL;

	GR_Shutdown();
	SDL_QuitSubSystem(SDL_INIT_GAMECONTROLLER);

	SDL_Quit();

	UnInstallExceptionHandler();

	PsyX_Log_Finalise();
}
