#include "psx/libetc.h"

#include "../PsyX_main.h"
#include "PsyX/PsyX_public.h"

#include <SDL_timer.h>

#ifdef DEBUG
char scratchData[4096 + 8];
char* _scratchData = scratchData + 4;
#else
char scratchData[4096];
char* _scratchData = scratchData;
#endif

void(*vsync_callback)(void) = NULL;

int StopCallback(void)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

int ResetCallback(void)
{
	int old = (int)(intptr_t)vsync_callback;  // PsyQ API returns int; only tested for non-zero
	vsync_callback = NULL;
	return old;
}

int VSync(int mode)
{
	/* Tenchu port: game time is the vblank count of PsyX's clock (PsyX_main.cpp, "game time"):
	   VSync(n >= 2) waits for n vblanks since the last waiting VSync as on the PS1 (it did not wait, so
	   the game ran at the rate of the presents: 120 frames a second on a 120 Hz phone), and VSync(1)
	   returns the horizontal lines since then (it returned the vblank count, so the game always took
	   its "late frame" path) */
	extern void PsyX_VSyncPresent();

	PsyX_MDEC_Update();

	if (mode < 0)
	{
		// don't wait but still return vblank count
		return PsyX_Sys_GetVBlankCount();
	}

	if (mode == 1)
	{
		PsyX_UpdateInput();
		return PsyX_Sys_VSyncHCount();
	}

	PsyX_Sys_VSyncWait(mode);
	g_psyxVSyncWaits++;

	/* Tenchu port: the PS1 refreshes the pad buffers (PadInitDirect) at each vertical blank */
	PsyX_UpdateInput();
	PsyX_VSyncPresent();

	return PsyX_Sys_GetVBlankCount();
}

int VSyncCallback(void(*f)(void))
{
	int old = (int)(intptr_t)vsync_callback;  // PsyQ API returns int; only tested for non-zero
	vsync_callback = f;
	return old;
}

int SetVideoMode(int mode)
{
#ifdef DEBUG
	// debug marks for overflow cheks
	*(uint*)&scratchData[0] = 0xdeadb33f;
	*(uint*)&scratchData[4096 + 4] = 0xdeadb33f;
#endif
	
	return PsyX_Sys_SetVMode(mode);
}

int GetVideoMode()
{
	return g_vmode;
}

void PadInit(int mode)
{
	PSYX_UNIMPLEMENTED();

	// TODO: call PadInitDirect
}

u_int PadRead(int id)
{
	PSYX_UNIMPLEMENTED();
	
	// TODO: return pad data as u_int
	return 0;
}

void PadStop(void)
{
	PSYX_UNIMPLEMENTED();

	// TODO: stop pad reads
}