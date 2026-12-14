/* ENDING.EXE: the STR movie player (the same code as MENU.EXE's, src/game/menu/movie.c).
 *
 * Game code on PsyQ libcd streaming (St*) and libpress (MDEC), both implemented in PsyCross for the port
 * (see src/psyq/libpress.h for how the game's 32-bit memory view maps onto them).
 *   ending_80017A20  open: buffers from the heap, find the file, start the CD stream, decode frame 1
 *   ending_80017B4C  show the decoded frame (MDEC in/out by 16-pixel slices), decode the next; frame number
 *   ending_80017C1C  close
 *
 * Player state at 0x80073AB8 (EndingMovie). Set TENCHU_NOMOVIES=1 to skip every movie (as if Start was
 * pressed at once). */
#include "common.h"
#include "gen/ending_globals.h"
#include "psyq/libpress.h"

typedef struct EndingMovie {     /* PS1 0x80073AB8 */
    u32 vlc[2];                /* +00 run-level buffers (0x28000 bytes) */
    s32 vlcIdx;                /* +08 */
    u32 slice[2];              /* +0C decoded slices (0x7800 bytes) */
    s32 sliceIdx;              /* +14 */
    RECT frame;                /* +18 where the frame goes (x, y, w, h) */
    u32 pad20;                 /* +20 */
    RECT rect;                 /* +24 the slice being decoded */
    s32 done;                  /* +2C the last slice of the frame is loaded */
    s32 rgb24;                 /* +30 24-bit output */
} EndingMovie;
#define MOVIE ((EndingMovie*)0x80073AB8u)
#define MOVIE_VLC_TABLE ((u_short*)0x80073AF0u)
#define g_movieRing        M32(0x8004F1C0u)
#define g_movieFrameNo     M32(0x8004F1A4u)
#define g_movieReadMode    M32(0x8004F1A8u)
#define g_movieFirstSlice  MS32(0x8004F1ACu)
#define g_movieWidth       MS32(0x8004F0ECu)
#define g_movieHeight      MS32(0x8004F0F0u)
#define g_movieStIntrFlag  MS32(0x80085D04u)

static int movies_skipped(void)
{
    const char* e = getenv("TENCHU_NOMOVIES");
    return e && *e && *e != '0';
}

/* PS1 0x80017C98 (MENU 0x80017D80): player state for a frame at (x, y) */
u32 ending_80017C98(u32 *param_1, u16 x, u16 y, short rgb24)
{
    EndingMovie* m = (EndingMovie*)param_1;
    m->rgb24 = rgb24;
    m->vlcIdx = 0;
    m->sliceIdx = 0;
    m->done = 0;
    m->frame.x = x;
    m->frame.y = y;
    m->vlc[0] = M32(0x8004F1B8u);
    m->vlc[1] = M32(0x8004F1BCu);
    m->slice[0] = M32(0x8004F1B0u);
    m->slice[1] = M32(0x8004F1B4u);
    m->rect.w = rgb24 ? 0x18 : 0x10;           /* 16 pixels, 24 halfwords in 24-bit mode */
    m->rect.x = x;
    m->rect.y = y;
    return 0;
}

/* PS1 0x800181C0 (MENU 0x800182A8): seek to the file and start streaming (CdRead2 with the read mode) */
void ending_800181C0(u_char *loc)
{
    u_char mode[8];
    do {
        while (CdControl(CdlSetloc, loc, NULL) == 0) {}
        if (g_movieReadMode & 0x80) {
            mode[0] = 0x80;                    /* double speed */
            while (CdControl(CdlSetmode, mode, NULL) == 0) {}
            VSync(3);
        }
    } while (CdRead2(g_movieReadMode) == 0);
}

/* PS1 0x80017D08 (MENU 0x80017DF0): MDEC and CD stream start; outCallback: code address of the slice callback */
u32 ending_80017D08(u_char *loc, u32 outCallback)
{
    DecDCTReset(0);
    DecDCToutCallback(PSX_CB(outCallback));
    StSetRing((u_long*)P(g_movieRing), 0x20);
    StSetStream((u_long)MOVIE->rgb24, 0, 0xffffffff, NULL, NULL);
    ending_800181C0(loc);
    return 0;
}

/* PS1 0x80017D7C (MENU 0x80017E64): MDEC output callback: load the slice just decoded, ask for the next one */
void ending_80017D7C(void)
{
    EndingMovie* m = MOVIE;
    DRAWENV env;
    RECT r;
    int idx = m->sliceIdx;
    short step;

    if (m->rgb24 != 0 && g_movieStIntrFlag != 0) {
        StCdInterrupt();
        g_movieStIntrFlag = 0;
    }
    r = m->rect;
    m->sliceIdx = m->sliceIdx == 0;
    step = m->rect.w;
    if (g_movieFirstSlice != 0) {              /* the first slice of a frame: width modulo the slice width */
        int rest = m->frame.w % m->rect.w;
        if (rest != 0) { g_movieFirstSlice = 0; step = (short)rest; }
    }
    m->rect.x = (short)(m->rect.x + step);
    if (m->rect.x < m->frame.x + m->frame.w) {
        int h = (u16)m->rect.h - 1;
        if (h < 0) h = (u16)m->rect.h + 0xe;
        DecDCTout((u_long*)P(m->slice[m->sliceIdx]), m->rect.w * 0x10 * ((h >> 4) + 1) >> 1);
    } else {
        m->done = 1;
        g_movieFirstSlice = 1;
        m->rect.x = m->frame.x;
        m->rect.y = m->frame.y;
    }
    GetDrawEnv(&env);
    r.y += env.ofs[1];
    r.x += env.ofs[0];
    LoadImage(&r, (u_long*)P(m->slice[idx]));
}

/* PS1 0x80017FD4 (MENU 0x800180BC): the next frame of the ring (0 if none); a size change clears the frame area */
u32 ending_80017FD4(int param_1)
{
    EndingMovie* m = P(param_1);
    u32 addr, hdr;
    for (int tries = 0x800000; tries != 0; tries--) {
        if (psx_StGetNext(&addr, &hdr) != 0) continue;
        g_movieFrameNo = M32(hdr + 8);
        if (g_movieWidth != M16(hdr + 0x10) || g_movieHeight != M16(hdr + 0x12)) {
            RECT c;
            c.x = 0; c.y = 0;
            c.w = (short)(m->rgb24 == 0 ? g_movieWidth : g_movieWidth * 3 / 2);
            c.h = (short)(g_movieHeight << 1);
            u_char v = m->rgb24 == 0 ? 0x40 : 0;
            ClearImage(&c, v, v, v);
            g_movieWidth = M16(hdr + 0x10);
            g_movieHeight = M16(hdr + 0x12);
        }
        m->frame.w = (short)(m->rgb24 == 0 ? g_movieWidth : g_movieWidth * 3 / 2);
        m->frame.h = (short)g_movieHeight;
        m->rect.h = (short)g_movieHeight;
        return addr;
    }
    return 0;
}

/* PS1 0x80017F48 (MENU 0x80018030): decode the next frame's bitstream into the other run-level buffer */
u32 ending_80017F48(int param_1)
{
    EndingMovie* m = P(param_1);
    for (int tries = 0x800000; tries != 0; tries--) {
        u32 bs = ending_80017FD4(param_1);
        if (bs != 0) {
            m->vlcIdx = m->vlcIdx == 0;
            DecDCTvlc2((u_long*)P(bs), (u_long*)P(m->vlc[m->vlcIdx]), MOVIE_VLC_TABLE);
            StFreeRing((u_long*)P(bs));
            return 0;
        }
    }
    return 0xffffffff;
}

/* PS1 0x80018120 (MENU 0x80018208): wait until the callback has loaded the last slice */
void ending_80018120(int param_1)
{
    EndingMovie* m = P(param_1);
    int n = 0x800000;
    while (m->done == 0) {
        if (--n == 0) {
            printf("time out in decoding !\n");
            m->done = 1;
            m->rect.x = m->frame.x;
            m->rect.y = m->frame.y;
        }
    }
    m->done = 0;
}

/* PS1 0x80017A20 (MENU 0x80017B30): open a movie: path, frame position (x, y), CdRead2 mode, 24-bit output */
u32 ending_80017A20(char *path, u32 x, u32 y, u32 readMode, short rgb24)
{
    char name[128];
    CdlFILE f;

    if (movies_skipped()) {
        fprintf(stderr, "ENDING: movie %s skipped (TENCHU_NOMOVIES)\n", path);
        return 0;
    }
    g_movieFirstSlice = 1;
    M32(0x8004F1C0u) = A(ending_8001324C(0x10000));
    M32(0x8004F1B8u) = A(ending_8001324C(0x28000));
    M32(0x8004F1BCu) = A(ending_8001324C(0x28000));
    M32(0x8004F1B0u) = A(ending_8001324C(0x7800));
    M32(0x8004F1B4u) = A(ending_8001324C(0x7800));
    strcpy(name, path);
    strcat(name, (char*)0x8004F0E8u);          /* ";1" */
    while (CdSearchFile(&f, name) == NULL) {}
    g_movieReadMode = readMode;
    ending_80017C98((u32*)MOVIE, (u16)x, (u16)y, rgb24);
    ending_80017D08((u_char*)&f.pos, ADDR_ending_80017D7C);
    DecDCTvlcBuild(MOVIE_VLC_TABLE);
    SsSetSerialVol(0, M8(0x8001005Au), M8(0x8001005Au));   /* volume setting from the shared block */
    ending_80017F48(A(MOVIE));
    return 0;
}

/* PS1 0x80017B4C (MENU 0x80017C5C): show the decoded frame, decode the next; returns the frame number */
u32 ending_80017B4C(void)
{
    EndingMovie* m = MOVIE;
    if (movies_skipped()) return 0x7FFF;      /* past any movie's end */
    DecDCTin((u_long*)P(m->vlc[m->vlcIdx]), m->rgb24 != 0 ? 3 : 2);
    int h = (u16)m->rect.h - 1;
    if (h < 0) h = (u16)m->rect.h + 0xe;
    DecDCTout((u_long*)P(m->slice[m->sliceIdx]), m->rect.w * 0x10 * ((h >> 4) + 1) >> 1);
    ending_80017F48(A(m));
    ending_80018120(A(m));
    return g_movieFrameNo;
}

/* PS1 0x80017C1C (MENU 0x80017D04): close */
void ending_80017C1C(void)
{
    if (movies_skipped()) return;
    DecDCToutCallback(NULL);
    StUnSetRing();
    CdControlB(CdlPause, NULL, NULL);
    /* ChangeClearPAD(0): restores the pad driver's interrupt acknowledge, which the PS1 CD stream changes;
     * PsyCross's pad driver has no such setting */
    ending_80013678(MS32(0x8004F1C0u));
    ending_80013678(MS32(0x8004F1B8u));
    ending_80013678(MS32(0x8004F1BCu));
    ending_80013678(MS32(0x8004F1B0u));
    ending_80013678(MS32(0x8004F1B4u));
}
