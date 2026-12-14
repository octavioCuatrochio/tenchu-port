/* Standalone test of movie (STR) playback through PsyCross: libcd streaming (CdRead2 / St ring) + libpress (MDEC).
 * It follows the movie player of MENU.EXE / ENDING.EXE (FUN_80017b30 .. FUN_80018208 in MENU):
 *   ring of 32 sectors, StSetStream(24bit, 0, -1), CdlSetloc + CdlSetmode(speed) + CdRead2(0x1C0),
 *   StGetNext -> DecDCTvlc2 into one of two buffers -> StFreeRing, DecDCTin(mode 2|24bit), DecDCTout of
 *   16-pixel-wide slices, whose callback LoadImages the slice and asks for the next one; the frame ends when the
 *   callback has done the last slice; then VSync(0) and the display buffers swap.
 *
 * usage: str_test <disc.bin> [\\TENCHU\\MOVIE\\OPEN06.STR] [frames] [24bit 0|1]
 * Run with SDL_VIDEODRIVER=offscreen and TENCHU_SHOT=n,... to save frames as tenchu_shot_<n>.ppm.
 * Also writes str_frame_<n>.ppm straight from VRAM (StoreImage) for the frames in STR_DUMP=n,... */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <assert.h>
#include <signal.h>
#include <execinfo.h>
#include <unistd.h>
#include <sys/mman.h>
#include <SDL.h>
#include <types.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>
#include <libcd.h>
#include <libspu.h>
#include "psyq/libpress.h"
#include <PsyX/PsyX_public.h>

extern void PsyX_CDFS_Init(const char* imageFileName, int track, int sectorSize);

/* PsyCross (as patched for the port) starts its interrupt thread through these (src/port/psxmem.c) */
struct low_thread { pthread_t th; int (*fn)(void*); void* data; };
static void* low_main(void* a) { struct low_thread* t = a; t->fn(t->data); return NULL; }
void* psx_start_low_thread(int (*fn)(void*), void* data)
{
    static struct low_thread t;
    t.fn = fn; t.data = data;
    return pthread_create(&t.th, NULL, low_main, &t) == 0 ? &t : NULL;
}
void psx_join_low_thread(void* t) { if (t) pthread_join(((struct low_thread*)t)->th, NULL); }
/* PS1 RAM at its own address, as in the port (src/port/psxmem.c): the game's buffers, and OT links of 24 bits */
static unsigned char* s_ramNext;
static void* ram_alloc(size_t n)
{
    if (!s_ramNext) {
        s_ramNext = mmap((void*)0x80000000u, 0x200000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | 0x100000 /* MAP_FIXED_NOREPLACE */, -1, 0);
        if (s_ramNext != (void*)0x80000000u) { fprintf(stderr, "cannot map PS1 RAM\n"); exit(1); }
        s_ramNext += 0x10000;
    }
    void* p = s_ramNext;
    s_ramNext += (n + 15) & ~(size_t)15;
    return p;
}
void* psx_lowmem_alloc(size_t n) { return ram_alloc(n); }

/* the player's state (MENU 0x8007E298) */
static struct {
    u_long* vlc[2];        /* run-level buffers, 0x28000 bytes */
    int vlcIdx;
    u_long* slice[2];      /* image slices, 0x7800 bytes */
    int sliceIdx;
    RECT16 frame;          /* where the frame goes */
    RECT16 rect;           /* the slice being decoded */
    int done;              /* the last slice is loaded */
    int rgb24;
} s_dec;

static u_long* s_ring;
static int s_width, s_height, s_frameNo;
static int s_first = 1;

static void out_callback(void)
{
    int idx = s_dec.sliceIdx;
    RECT16 r = s_dec.rect;
    DRAWENV env;

    s_dec.sliceIdx ^= 1;
    /* the first slice of a frame: width modulo the slice width (FUN_80017e64) */
    short step = s_dec.rect.w;
    if (s_first) {
        int rest = s_dec.frame.w % s_dec.rect.w;
        if (rest) { s_first = 0; step = rest; }
    }
    s_dec.rect.x += step;
    if (s_dec.rect.x < s_dec.frame.x + s_dec.frame.w)
        DecDCTout(s_dec.slice[s_dec.sliceIdx], s_dec.rect.w * 16 * ((s_dec.rect.h - 1) / 16 + 1) / 2);
    else {
        s_dec.done = 1;
        s_first = 1;
        s_dec.rect.x = s_dec.frame.x;
        s_dec.rect.y = s_dec.frame.y;
    }
    GetDrawEnv(&env);
    r.x += env.ofs[0];
    r.y += env.ofs[1];
    if (getenv("STR_DEBUG")) printf("slice %d %d %d %d\n", r.x, r.y, r.w, r.h);
    LoadImage(&r, s_dec.slice[idx]);
}

/* FUN_800180bc: the next frame of the ring */
static u_long* next_frame(void)
{
    uint32_t addr32, hdr32;     /* as the game keeps them */
    for (int tries = 0; tries < 20000; tries++) {
        if (psx_StGetNext(&addr32, &hdr32) == 0) {
            u_long* addr = (u_long*)(uintptr_t)addr32;
            StHEADER* h = (StHEADER*)(uintptr_t)hdr32;
            s_frameNo = h->frameCount;
            if (s_width != h->width || s_height != h->height) {
                RECT16 c = { 0, 0, (short)(s_dec.rgb24 ? s_width * 3 / 2 : s_width), (short)(s_height * 2) };
                ClearImage(&c, 0, 0, 0);
                s_width = h->width;
                s_height = h->height;
            }
            s_dec.frame.w = s_dec.rgb24 ? s_width * 3 / 2 : s_width;
            s_dec.frame.h = s_height;
            s_dec.rect.h = s_height;
            return addr;
        }
    }
    return NULL;
}

/* FUN_80018030 */
static int vlc_next(void)
{
    u_long* bs = next_frame();
    if (!bs) return -1;
    s_dec.vlcIdx ^= 1;
    DecDCTvlc2(bs, s_dec.vlc[s_dec.vlcIdx], NULL);
    if (getenv("STR_CHROMA")) {     /* how much colour the frame has: chroma blocks that are not flat grey */
        u_short* h = (u_short*)s_dec.vlc[s_dec.vlcIdx] + 2;
        u_short* end = h + *(u_short*)s_dec.vlc[s_dec.vlcIdx] * 2;
        int block = 0, coloured = 0, blocks = 0;
        while (h < end) {
            while (h < end && *h == 0xFE00) h++;
            if (h >= end) break;
            int dc = *h & 0x3FF, ac = 0;
            for (h++; h < end && *h != 0xFE00; h++) ac++;
            if (block < 2) { blocks++; if (dc != 0 || ac) coloured++; }
            block = (block + 1) % 6;
        }
        printf("frame %d: %d of %d chroma blocks coloured\n", s_frameNo, coloured, blocks);
    }
    StFreeRing(bs);
    return 0;
}

static void dump_vram(int n, int y0)
{
    int w = s_dec.rgb24 ? s_width * 3 / 2 : s_width, h = s_height;
    u_short* buf = malloc(w * h * 2);
    RECT16 r = { 0, (short)y0, (short)w, (short)h };
    StoreImage(&r, (u_long*)buf);
    DrawSync(0);
    char name[64];
    snprintf(name, sizeof name, "str_frame_%d.ppm", n);
    FILE* f = fopen(name, "wb");
    fprintf(f, "P6\n%d %d\n255\n", s_width, h);
    for (int y = 0; y < h; y++)
        for (int x = 0; x < s_width; x++) {
            u_char rgb[3];
            if (s_dec.rgb24) memcpy(rgb, (u_char*)buf + y * w * 2 + x * 3, 3);
            else {
                u_short c = buf[y * w + x];
                rgb[0] = (c & 31) << 3; rgb[1] = ((c >> 5) & 31) << 3; rgb[2] = ((c >> 10) & 31) << 3;
            }
            fwrite(rgb, 1, 3, f);
        }
    fclose(f);
    free(buf);
    printf("wrote %s\n", name);
}

#include <ucontext.h>
#include <dlfcn.h>
static void on_crash(int sig, siginfo_t* si, void* uc)
{
    void* bt[64];
    int n = backtrace(bt, 64);
    void* pc = (void*)((ucontext_t*)uc)->uc_mcontext.pc;
    void* lr = (void*)((ucontext_t*)uc)->uc_mcontext.regs[30];
    Dl_info a = { 0 }, b = { 0 };
    dladdr(pc, &a); dladdr(lr, &b);
    fprintf(stderr, "signal %d at %p (%s %s), from %p (%s %s), address %p\n", sig, pc, a.dli_fname, a.dli_sname, lr, b.dli_fname, b.dli_sname, si->si_addr);
    backtrace_symbols_fd(bt, n, 2);
    _exit(1);
}

int main(int argc, char** argv)
{
    struct sigaction sa = { 0 };
    sa.sa_sigaction = on_crash;
    sa.sa_flags = SA_SIGINFO;
    sigaction(SIGSEGV, &sa, NULL);
    const char* path = argc > 2 ? argv[2] : "\\TENCHU\\MOVIE\\OPEN06.STR;1";
    int maxFrames = argc > 3 ? atoi(argv[3]) : 150;
    s_dec.rgb24 = argc > 4 ? atoi(argv[4]) : 1;
    const char* dump = getenv("STR_DUMP");
    DISPENV disp[2];
    DRAWENV draw[2];
    CdlFILE file;

    setvbuf(stdout, NULL, _IONBF, 0);
    if (argc < 2) { fprintf(stderr, "usage: %s <disc.bin> [file] [frames] [24bit]\n", argv[0]); return 1; }

    PsyX_Initialise("str_test", 640, 480, 0);
    PsyX_CDFS_Init(argv[1], 0, 0);
    CdInit();
    SpuInit();
    SpuSetCommonCDVolume(0x7FFF, 0x7FFF);
    ResetGraph(0);
    SetDispMask(1);
    for (int i = 0; i < 2; i++) {
        SetDefDispEnv(&disp[i], 0, i ? 240 : 0, 320, 240);
        SetDefDrawEnv(&draw[i], 0, i ? 240 : 0, 320, 240);
        disp[i].isrgb24 = s_dec.rgb24;
        if (s_dec.rgb24) disp[i].disp.w = 320;
    }

    s_ring = ram_alloc(0x10000);
    s_dec.vlc[0] = ram_alloc(0x28000); s_dec.vlc[1] = ram_alloc(0x28000);
    s_dec.slice[0] = ram_alloc(0x7800); s_dec.slice[1] = ram_alloc(0x7800);
    s_dec.rect.w = s_dec.rgb24 ? 24 : 16;

    char name[128];
    snprintf(name, sizeof name, "%s", path);
    if (!strchr(name, ';')) strcat(name, ";1");
    if (!CdSearchFile(&file, name)) { fprintf(stderr, "%s not found\n", name); return 1; }
    printf("%s at sector %d, %d bytes\n", name, CdPosToInt(&file.pos), file.size);

    /* FUN_80017df0 */
    DecDCTReset(0);
    DecDCToutCallback(out_callback);
    StSetRing(s_ring, 32);
    StSetStream(s_dec.rgb24, 0, 0xFFFFFFFF, NULL, NULL);
    /* FUN_800182a8 */
    while (!CdControl(CdlSetloc, (u_char*)&file.pos, NULL)) {}
    u_char mode = CdlModeSpeed;
    while (!CdControl(CdlSetmode, &mode, NULL)) {}
    VSync(3);
    while (!CdRead2(0x1C0)) {}
    DecDCTvlcBuild(NULL);
    vlc_next();

    int buf = 0, frames = 0, lastNo = -1, skipped = 0;
    Uint32 t0 = SDL_GetTicks();
    while (frames < maxFrames) {
        /* FUN_80017c5c */
        PutDrawEnv(&draw[buf]);
        DecDCTin(s_dec.vlc[s_dec.vlcIdx], s_dec.rgb24 ? 3 : 2);
        DecDCTout(s_dec.slice[s_dec.sliceIdx], s_dec.rect.w * 16 * ((s_dec.rect.h - 1) / 16 + 1) / 2);
        int shown = s_frameNo;
        if (vlc_next() != 0) { printf("no more frames\n"); break; }
        /* FUN_80018208 */
        int spin = 0x800000;
        while (!s_dec.done && --spin) {}
        if (!spin) printf("time out in decoding !\n");
        s_dec.done = 0;
        frames++;
        if (lastNo >= 0 && shown != lastNo + 1) skipped += shown - lastNo - 1;
        lastNo = shown;
        if (dump) {
            char key[16], list[256];
            snprintf(key, sizeof key, ",%d,", frames);
            snprintf(list, sizeof list, ",%s,", dump);
            if (strstr(list, key)) dump_vram(shown, draw[buf].clip.y);
        }
        if (!s_dec.rgb24) {     /* a 16 bit screen is shown when a scene is drawn (TRAINING draws its subtitles) */
            static u_int* ot;   /* PS1 tags: 4 bytes */
            if (!ot) ot = ram_alloc(2 * sizeof(u_int));
            ClearOTagR((u_long*)ot, 2);
            DrawOTag((u_long*)(ot + 1));
            DrawSync(0);
        }
        VSync(0);
        PutDispEnv(&disp[buf]);
        buf ^= 1;
    }
    Uint32 t1 = SDL_GetTicks();
    printf("%d frames (last STR frame %d, %d skipped) in %.2f s: %.2f fps\n", frames, lastNo, skipped,
           (t1 - t0) / 1000.0, frames * 1000.0 / (t1 - t0));

    DecDCToutCallback(NULL);
    StUnSetRing();
    CdControlB(CdlPause, NULL, NULL);
    /* not PsyX_Shutdown / exit: GR_Shutdown crashes offscreen (a GL call after the context), unrelated to movies */
    _exit(0);
}
