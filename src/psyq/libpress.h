/* Movie playback for the game code: MDEC (libpress) and the CD stream ring (libcd St*).
 *
 * Both are implemented in PsyCross (third_party/PsyCross/src/psx/LibPress.c, src/cd/PsyX_CDStream.cpp, with
 * "Tenchu port" patches); this header adds what the game's 32-bit view of memory needs.
 *
 * How the movie player of MENU.EXE / ENDING.EXE (MENU 0x80017B30..0x80018338) maps onto it:
 *  - Pointers the game holds are PS1 addresses: pass P(x) where PsyQ takes u_long* (u_long is 8 bytes on a
 *    64-bit PC, so never read game words through u_long: e.g. the 24-bit flag at 0x8007E2C8 is a u32).
 *  - StGetNext writes two pointers; the game keeps them in 32-bit locals: use psx_StGetNext below. The
 *    header it returns lies in the ring (PS1 RAM), so its address fits in 32 bits; read it as u32 words
 *    (word 2: frame number, halfwords 8 / 9: width / height), as the game does.
 *  - DecDCToutCallback(PSX_CB(ADDR_<callback>)): the callback runs on the game thread, from inside
 *    DecDCTout (each DecDCTout completes at once, with its callback, which asks for the next slice), so the
 *    frame is complete when the first DecDCTout of the frame returns, and the game's wait loop on the flag
 *    the callback sets (MENU 0x80018208) ends at once.
 *  - CdRead2(0x1C0) starts the drive thread (2x speed, 150 sectors/s): video sectors go to the ring,
 *    XA sectors to OpenAL. StGetNext polls sleep 1 ms while nothing is there (the game's 0x800000-count
 *    loops do not time out while the drive reads; they do at once when it does not).
 *  - StUnSetRing + CdControlB(CdlPause) stop it (the game's FUN_80029C88 = StUnSetRing).
 *  - DecDCTvlcBuild / the table given to DecDCTvlc2 are not used (the decoder has its own); StCdInterrupt
 *    does nothing and StCdIntrFlag stays 0 (the game's own copy at 0x800939CC stays 0 too).
 *  - GetDrawEnv returns the last PutDrawEnv: libgs must PutDrawEnv the drawing buffer with its offset
 *    (GsSwapDispBuff / GsSetDrawBuffOffset), as the player LoadImages each slice at clip origin + ofs. */
#ifndef TENCHU_PSYQ_LIBPRESS_H
#define TENCHU_PSYQ_LIBPRESS_H

#include <stdint.h>
#include <types.h>
#include <libcd.h>
#include <libpress.h>

/* StGetNext for 32-bit pointer variables: 0 and *addr / *header set (PS1 addresses), or 1: no frame yet */
static inline u_long psx_StGetNext(uint32_t* addr, uint32_t* header)
{
    u_long *a, *h;
    u_long r = StGetNext(&a, &h);
    if (r == 0) {
        *addr = (uint32_t)(uintptr_t)a;
        *header = (uint32_t)(uintptr_t)h;
    }
    return r;
}

#endif
