/* MENU.EXE: the menu's STR movie player (opening OPEN06.STR, attract demos DEMO1-3.STR, TRAINING.STR).
 *
 * Game code on PsyQ libcd streaming (St*) and libpress (MDEC), both implemented in PsyCross for the port
 * (see src/psyq/libpress.h for how the game's 32-bit memory view maps onto them).
 *   menu_80017B30  open: buffers from the menu heap, find the file, start the CD stream, decode frame 1
 *   menu_80017C5C  show the decoded frame (MDEC in/out by 16-pixel slices), decode the next; frame number
 *   menu_80017D04  close
 * Callers (menu_80018C60: opening / demos, menu_80022910: training movie with subtitles) loop until the
 * frame count or a button press.
 *
 * Player state at 0x8007E298 (MenuMovie). Set TENCHU_NOMOVIES=1 to skip every movie (as if Start was
 * pressed at once). */
#include "common.h"
#include "gen/menu_globals.h"
#include "psyq/libpress.h"

typedef struct MenuMovie {     /* PS1 0x8007E298 */
    u32 vlc[2];                /* +00 run-level buffers (0x28000 bytes) */
    s32 vlcIdx;                /* +08 */
    u32 slice[2];              /* +0C decoded slices (0x7800 bytes) */
    s32 sliceIdx;              /* +14 */
    RECT frame;                /* +18 where the frame goes (x, y, w, h) */
    u32 pad20;                 /* +20 */
    RECT rect;                 /* +24 the slice being decoded */
    s32 done;                  /* +2C the last slice of the frame is loaded */
    s32 rgb24;                 /* +30 24-bit output */
} MenuMovie;
#define MOVIE ((MenuMovie*)0x8007E298u)
#define MOVIE_VLC_TABLE ((u_short*)0x8007E2D0u)
#define g_movieRing        M32(0x80059838u)
#define g_movieFrameNo     M32(0x8005981Cu)
#define g_movieReadMode    M32(0x80059820u)
#define g_movieFirstSlice  MS32(0x80059824u)
#define g_movieWidth       MS32(0x8005973Cu)
#define g_movieHeight      MS32(0x80059740u)
#define g_movieStIntrFlag  MS32(0x800939CCu)

static int movies_skipped(void)
{
    const char* e = getenv("TENCHU_NOMOVIES");
    return e && *e && *e != '0';
}

/* PS1 0x80017D80: player state for a frame at (x, y) */
u32 menu_80017D80(u32 *param_1, u16 x, u16 y, short rgb24)
{
    MenuMovie* m = (MenuMovie*)param_1;
    m->rgb24 = rgb24;
    m->vlcIdx = 0;
    m->sliceIdx = 0;
    m->done = 0;
    m->frame.x = x;
    m->frame.y = y;
    m->vlc[0] = M32(0x80059830u);
    m->vlc[1] = M32(0x80059834u);
    m->slice[0] = M32(0x80059828u);
    m->slice[1] = M32(0x8005982Cu);
    m->rect.w = rgb24 ? 0x18 : 0x10;           /* 16 pixels, 24 halfwords in 24-bit mode */
    m->rect.x = x;
    m->rect.y = y;
    return 0;
}

/* PS1 0x800182A8: seek to the file and start streaming (CdRead2 with the read mode) */
void menu_800182A8(u_char *loc)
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

/* PS1 0x80017DF0: MDEC and CD stream start; outCallback: code address of the slice callback */
u32 menu_80017DF0(u_char *loc, u32 outCallback)
{
    DecDCTReset(0);
    DecDCToutCallback(PSX_CB(outCallback));
    StSetRing((u_long*)P(g_movieRing), 0x20);
    StSetStream((u_long)MOVIE->rgb24, 0, 0xffffffff, NULL, NULL);
    menu_800182A8(loc);
    return 0;
}

/* PS1 0x80017E64: MDEC output callback: load the slice just decoded, ask for the next one */
void menu_80017E64(void)
{
    MenuMovie* m = MOVIE;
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

/* PS1 0x800180BC: the next frame of the ring (0 if none); a size change clears the frame area */
u32 menu_800180BC(int param_1)
{
    MenuMovie* m = P(param_1);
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

/* PS1 0x80018030: decode the next frame's bitstream into the other run-level buffer */
u32 menu_80018030(int param_1)
{
    MenuMovie* m = P(param_1);
    for (int tries = 0x800000; tries != 0; tries--) {
        u32 bs = menu_800180BC(param_1);
        if (bs != 0) {
            m->vlcIdx = m->vlcIdx == 0;
            DecDCTvlc2((u_long*)P(bs), (u_long*)P(m->vlc[m->vlcIdx]), MOVIE_VLC_TABLE);
            StFreeRing((u_long*)P(bs));
            return 0;
        }
    }
    return 0xffffffff;
}

/* PS1 0x80018208: wait until the callback has loaded the last slice */
void menu_80018208(int param_1)
{
    MenuMovie* m = P(param_1);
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

/* PS1 0x80017B30: open a movie: path, frame position (x, y), CdRead2 mode, 24-bit output */
u32 menu_80017B30(char *path, u32 x, u32 y, u32 readMode, short rgb24)
{
    char name[128];
    CdlFILE f;

    if (movies_skipped()) {
        fprintf(stderr, "MENU: movie %s skipped (TENCHU_NOMOVIES)\n", path);
        return 0;
    }
    g_movieFirstSlice = 1;
    M32(0x80059838u) = A(menu_80013390(0x10000));
    M32(0x80059830u) = A(menu_80013390(0x28000));
    M32(0x80059834u) = A(menu_80013390(0x28000));
    M32(0x80059828u) = A(menu_80013390(0x7800));
    M32(0x8005982Cu) = A(menu_80013390(0x7800));
    strcpy(name, path);
    strcat(name, (char*)0x80059738u);          /* ";1" */
    while (CdSearchFile(&f, name) == NULL) {}
    g_movieReadMode = readMode;
    menu_80017D80((u32*)MOVIE, (u16)x, (u16)y, rgb24);
    menu_80017DF0((u_char*)&f.pos, ADDR_menu_80017E64);
    DecDCTvlcBuild(MOVIE_VLC_TABLE);
    SsSetSerialVol(0, M8(0x8001005Au), M8(0x8001005Au));   /* volume setting from the shared block */
    menu_80018030(A(MOVIE));
    return 0;
}

/* PS1 0x80017C5C: show the decoded frame, decode the next; returns the frame number */
u32 menu_80017C5C(void)
{
    MenuMovie* m = MOVIE;
    if (movies_skipped()) return 0x7FFF;      /* past any movie's end */
    DecDCTin((u_long*)P(m->vlc[m->vlcIdx]), m->rgb24 != 0 ? 3 : 2);
    int h = (u16)m->rect.h - 1;
    if (h < 0) h = (u16)m->rect.h + 0xe;
    DecDCTout((u_long*)P(m->slice[m->sliceIdx]), m->rect.w * 0x10 * ((h >> 4) + 1) >> 1);
    menu_80018030(A(m));
    menu_80018208(A(m));
    return g_movieFrameNo;
}

/* PS1 0x80017D04: close */
void menu_80017D04(void)
{
    if (movies_skipped()) return;
    DecDCToutCallback(NULL);
    StUnSetRing();
    CdControlB(CdlPause, NULL, NULL);
    /* ChangeClearPAD(0): restores the pad driver's interrupt acknowledge, which the PS1 CD stream changes;
     * PsyCross's pad driver has no such setting */
    menu_800137BC(MS32(0x80059838u));
    menu_800137BC(MS32(0x80059830u));
    menu_800137BC(MS32(0x80059834u));
    menu_800137BC(MS32(0x80059828u));
    menu_800137BC(MS32(0x8005982Cu));
}
