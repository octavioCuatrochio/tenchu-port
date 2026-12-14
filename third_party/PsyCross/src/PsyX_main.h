#ifndef EMULATOR_SETUP_H
#define EMULATOR_SETUP_H

#include "platform.h"

//Disc image filename to load for disc image builds
#define DISC_CUE_FILENAME "IMAGE.CUE"

#if defined(_LANGUAGE_C_PLUS_PLUS)||defined(__cplusplus)||defined(c_plusplus)
extern "C" {
#endif

extern unsigned int g_swapTime;
extern int g_vmode;
extern int g_activeKeyboardControllers;

extern int PsyX_Sys_GetVBlankCount();
extern int PsyX_Sys_SetVMode(int mode);
extern int PsyX_Sys_VSyncWait(int mode);	// Tenchu port: VSync(0) and VSync(n >= 2)
extern int PsyX_Sys_VSyncHCount(void);		// Tenchu port: VSync(1)
extern int g_psyxVSyncWaits;				// waiting VSync calls (TENCHU_TIMING)

extern void PsyX_ShowScreen24(int x, int y, int w, int h);	// shows a 24 bit display, w 0: black
extern void PsyX_MDEC_Update(void);	// LibPress.c: completes the MDEC transfers and calls their callbacks

/* Tenchu port: the app is in the background (Android: SDL_APP_WILLENTERBACKGROUND until
   SDL_APP_DIDENTERFOREGROUND). The vblank interrupt thread, the CD drive thread and the audio output
   stand still meanwhile; the game thread is blocked by SDL in its event pump (PsyX_Sys_DoPollEvent). */
extern volatile int g_psyxSuspended;
extern void PsyX_Sys_Suspend(int suspend);

#if defined(_LANGUAGE_C_PLUS_PLUS)||defined(__cplusplus)||defined(c_plusplus)
}
#endif

#endif