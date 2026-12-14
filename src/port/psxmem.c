/* PS1 memory on the PC.
 *   0x80000000  2 MB   PS1 RAM: shared block, the loaded EXE (code bytes, data, BSS), heap, PS1 stack area
 *   0x80400000  8 MB   PC-side buffers that hold PS1 primitives (PsyCross's font text), so that a 24-bit
 *                      primitive link (0x80xxxxxx) can reach them
 *   0x81000000  8 MB   stack of the game thread: game code stores addresses of locals in its structures,
 *                      so they must fit in 32 bits too
 * All three are mapped at these exact addresses, so a PS1 address stored by the game is a valid pointer. */
#define _GNU_SOURCE
#include "common.h"
#include <stdlib.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <sys/mman.h>
#endif
#include <pthread.h>
#ifdef TENCHU_ANDROID_APP
#include <android/log.h>
#endif

#define RAM_BASE    0x80000000u
#define RAM_SIZE    0x00200000u
#define LOW_BASE    0x80400000u
#define LOW_SIZE    0x00800000u   /* 8 MB: includes the draw distance option's OT and packet buffers */
#define STACK_BASE  0x81000000u
#define STACK_SIZE  0x00800000u
#define SCRATCH_BASE TENCHU_SCRATCHPAD_RELOC   /* PS1 scratchpad (1 KB) and the I/O pages after it: see SPAD() */
#define SCRATCH_SIZE 0x00004000u
#define ISTACK_BASE 0x81800000u    /* stack of PsyCross's interrupt thread (runs game callbacks) */
#define ISTACK_SIZE 0x00200000u

static void map_fixed(uintptr_t addr, size_t size)
{
    void* p;
#ifdef _WIN32
    p = VirtualAlloc((void*)addr, size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
#else
#ifndef MAP_FIXED_NOREPLACE
#define MAP_FIXED_NOREPLACE 0x100000
#endif
    p = mmap((void*)addr, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (p == MAP_FAILED) p = NULL;
#endif
    if (p != (void*)addr) {
        fprintf(stderr, "FATAL: cannot map PS1 memory at %08lX (got %p)\n", (unsigned long)addr, p);
#ifdef TENCHU_ANDROID_APP
        /* in the app this runs while the library loads, before stderr goes anywhere */
        __android_log_print(ANDROID_LOG_FATAL, "tenchu", "cannot map PS1 memory at %08lX (got %p): the address range is in use",
                            (unsigned long)addr, p);
#endif
        exit(1);
    }
}

void psx_mem_init(void)
{
    static int done;
    if (done) return;
    done = 1;
    map_fixed(RAM_BASE, RAM_SIZE);
    map_fixed(SCRATCH_BASE, SCRATCH_SIZE);
    map_fixed(LOW_BASE, LOW_SIZE);
    map_fixed(STACK_BASE, STACK_SIZE);
    map_fixed(ISTACK_BASE, ISTACK_SIZE);
}

void* psx_lowmem_alloc(size_t n)
{
    static uintptr_t next = LOW_BASE;
    psx_mem_init();
    n = (n + 15) & ~(size_t)15;
    if (next + n > LOW_BASE + LOW_SIZE) { fprintf(stderr, "FATAL: low PC buffer area full\n"); exit(1); }
    void* p = (void*)next;
    next += n;
    return p;
}

/* ------------------------------------------------------------------ loading an EXE from the disc */

static void read_sectors(u8* dst, int lba, int count)
{
    CdlLOC loc;
    CdIntToPos(lba, &loc);
    CdControlB(CdlSetloc, (u8*)&loc, NULL);
    CdRead(count, (u_long*)dst, CdlModeSpeed);
    while (CdReadSync(1, NULL) > 0) {}
}

/* PS-X EXE: 0x800-byte header (t_addr at +0x18, t_size at +0x1C), then the image. Like the PS1 loader,
 * this copies the image to its address; the caller clears the program's BSS. */
int psx_load_exe(const char* discPath)
{
    static u8 hdr[2048];
    CdlFILE f;
    if (CdSearchFile(&f, (char*)discPath) == NULL) {
        fprintf(stderr, "FATAL: %s not found on the disc\n", discPath);
        return -1;
    }
    int lba = CdPosToInt(&f.pos);
    read_sectors(hdr, lba, 1);
    if (memcmp(hdr, "PS-X EXE", 8) != 0) { fprintf(stderr, "FATAL: %s is not a PS-X EXE\n", discPath); return -1; }
    u32 addr, size;
    memcpy(&addr, hdr + 0x18, 4);
    memcpy(&size, hdr + 0x1C, 4);
    if (addr < RAM_BASE || addr + size > RAM_BASE + RAM_SIZE) { fprintf(stderr, "FATAL: %s: bad load range\n", discPath); return -1; }
    read_sectors((u8*)P(addr), lba + 1, (int)((size + 2047) / 2048));
    return 0;
}

/* ------------------------------------------------------------------ code addresses -> functions */

static const PsxFunc* s_tab; static int s_count;

void psx_set_functab(const PsxFunc* tab, int count) { s_tab = tab; s_count = count; }

PsxFn psx_func(u32 addr)
{
    int lo = 0, hi = s_count - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (s_tab[mid].addr == addr) return s_tab[mid].fn;
        if (s_tab[mid].addr < addr) lo = mid + 1; else hi = mid - 1;
    }
    fprintf(stderr, "FATAL: call through code address %08X, which is not a known game function\n", addr);
    abort();
}

void* psx_cb(u32 addr) { return addr ? (void*)psx_func(addr) : NULL; }

/* ------------------------------------------------------------------ the game thread */

static void* thread_main(void* arg)
{
    ((void (*)(void))arg)();
    return NULL;
}

/* debugging: TENCHU_TRACE=<seconds> prints the game thread's backtrace that often */
#if !defined(_WIN32)
#include <signal.h>
#include <execinfo.h>
#include <unistd.h>
static pthread_t s_game;
#include <dlfcn.h>
#include <ucontext.h>
static void print_pc(uintptr_t pc)
{
    Dl_info di;
    char line[256];
    int n;
    if (dladdr((void*)pc, &di) && di.dli_sname)
        n = snprintf(line, sizeof line, "  %s+0x%lx\n", di.dli_sname, (unsigned long)(pc - (uintptr_t)di.dli_saddr));
    else
        n = snprintf(line, sizeof line, "  %p\n", (void*)pc);
    write(2, line, n);
}
/* stack scan from the interrupted context: every word on the game stack that points into this program's
 * code, i.e. the return addresses of the call chain (plus a little noise) */
static void on_trace(int sig, siginfo_t* si, void* uc_)
{
    (void)sig; (void)si;
    static uintptr_t self_lo, self_hi;
    if (!self_lo) {
        Dl_info di;
        dladdr((void*)psx_run, &di);
        self_lo = (uintptr_t)di.dli_fbase; self_hi = self_lo + 0x2000000;
    }
    write(2, "---- game thread ----\n", 22);
#if defined(__aarch64__)
    ucontext_t* uc = uc_;
    uintptr_t sp = uc->uc_mcontext.sp;
    print_pc(uc->uc_mcontext.pc);
    if (sp < STACK_BASE || sp >= STACK_BASE + STACK_SIZE) return;
    int shown = 0;
    for (uintptr_t* w = (uintptr_t*)sp; (uintptr_t)w < STACK_BASE + STACK_SIZE && shown < 24; w++) {
        if (*w >= self_lo && *w < self_hi) { print_pc(*w); shown++; }
    }
#else
    (void)uc_;
#endif
}

static void* watchdog(void* arg)
{
    int secs = (int)(intptr_t)arg;
    for (;;) { sleep(secs); pthread_kill(s_game, SIGUSR1); }
    return NULL;
}
#endif

/* Runs fn on a thread whose stack is in the low mapped area (see the top of this file). */
void psx_run(void (*fn)(void))
{
    pthread_attr_t attr;
    pthread_t th;
    psx_mem_init();
    pthread_attr_init(&attr);
    pthread_attr_setstack(&attr, (void*)(uintptr_t)STACK_BASE, STACK_SIZE);
    if (pthread_create(&th, &attr, thread_main, (void*)fn) != 0) { fprintf(stderr, "FATAL: cannot start the game thread\n"); exit(1); }
#if !defined(_WIN32)
    const char* tr = getenv("TENCHU_TRACE");
    if (tr && atoi(tr) > 0) {
        pthread_t w;
        s_game = th;
        struct sigaction sa;
        memset(&sa, 0, sizeof sa);
        sa.sa_sigaction = on_trace;
        sa.sa_flags = SA_SIGINFO;
        sigaction(SIGUSR1, &sa, NULL);
        pthread_create(&w, NULL, watchdog, (void*)(intptr_t)atoi(tr));
    }
#endif
    pthread_join(th, NULL);
}

/* PsyCross's interrupt thread, on a stack in the low area (game callbacks run there) */
struct low_thread { pthread_t th; int (*fn)(void*); void* data; };
static void* low_thread_main(void* arg) { struct low_thread* t = arg; t->fn(t->data); return NULL; }
void* psx_start_low_thread(int (*fn)(void*), void* data)
{
    static struct low_thread t;
    pthread_attr_t attr;
    psx_mem_init();
    t.fn = fn; t.data = data;
    pthread_attr_init(&attr);
    pthread_attr_setstack(&attr, (void*)(uintptr_t)ISTACK_BASE, ISTACK_SIZE);
    if (pthread_create(&t.th, &attr, low_thread_main, &t) != 0) return NULL;
    return &t;
}
void psx_join_low_thread(void* t) { if (t) pthread_join(((struct low_thread*)t)->th, NULL); }

/* switching programs (psx_exec_program): src/port/pc_main.c */

/* ---- debugging: TENCHU_WATCH=<hex address> logs every write to that word with a backtrace.
 * The page is write-protected; each store into it faults, is decoded (aarch64 integer stores),
 * performed here, and execution continues after it. Anything else unprotects the page (logged). */
#include <ucontext.h>
static u32 s_watchAddr;
static uintptr_t s_watchPage;
static void watch_unprotect(void) { mprotect((void*)s_watchPage, 4096, PROT_READ | PROT_WRITE); }
static void watch_protect(void) { mprotect((void*)s_watchPage, 4096, PROT_READ); }
static const unsigned char* watch_vreg(mcontext_t* mc, int n)
{
    unsigned char* r = (unsigned char*)mc->__reserved;
    for (;;) {
        u32 magic = ((u32*)r)[0], sz = ((u32*)r)[1];
        if (!magic || !sz) return NULL;
        if (magic == 0x46508001u) return r + 16 + 16 * n;      /* fpsimd_context: header, fpsr, fpcr, vregs */
        r += sz;
    }
}
/* The PS1 has RAM at address 0 (KUSEG mirrors KSEG0), and games read and write through null pointers plus
 * small offsets there without harm (MAIN's func_8002703C passes a null "angle out" pointer that
 * func_800290C8 writes through). On the PC page 0 cannot be mapped (mmap_min_addr), so such an access faults:
 * the load or store is done on the RAM it mirrors, 0x80000000 + address, and the program goes on.
 * Integer loads and stores of any size, pairs, with or without writeback. */
#define LOWMEM_LIMIT 0x10000u
int psx_lowmem_fault(siginfo_t* si, void* ucv)
{
    uintptr_t a = (uintptr_t)si->si_addr;
    if (a >= LOWMEM_LIMIT) return 0;
    ucontext_t* uc = (ucontext_t*)ucv;
    mcontext_t* mc = &uc->uc_mcontext;
    u32 ins = *(u32*)(uintptr_t)mc->pc;
    int rt = ins & 31, rt2 = (ins >> 10) & 31, rn = (ins >> 5) & 31;
    int size = 0, pair = 0, load = 0, sign = 0, to32 = 0, wbmode = 0;
    long wb = 0;
    if ((ins >> 26) & 1) return 0;                                              /* SIMD: not handled */
    if ((ins & 0x3A000000u) == 0x28000000u) {                                   /* LDP / STP (32/64-bit) */
        int opc = ins >> 30, idx = (ins >> 23) & 3;
        if (opc == 1 || opc == 3) return 0;                                      /* LDPSW / reserved */
        size = opc ? 8 : 4; pair = 1; load = (ins >> 22) & 1;
        long imm7 = ((long)((ins >> 15) & 0x7F) ^ 0x40) - 0x40;
        if (idx == 1) { wbmode = 1; wb = imm7 * size; }
        else if (idx == 3) { wbmode = 2; wb = imm7 * size; }
    }
    else if ((ins & 0x3A000000u) == 0x38000000u) {                              /* LDR / STR (single) */
        int opc = (ins >> 22) & 3, sz = ins >> 30;
        size = 1 << sz;
        if (opc == 1) load = 1;
        else if (opc >= 2) {
            if (sz == 3 || (sz == 2 && opc == 3)) return 0;                     /* PRFM / reserved */
            load = 1; sign = 1; to32 = opc == 3;
        }
        if (!((ins >> 24) & 1)) {                                               /* not the imm12 form */
            if ((ins >> 21) & 1) { if (((ins >> 10) & 3) != 2) return 0; }      /* register offset */
            else {
                long imm9 = ((long)((ins >> 12) & 0x1FF) ^ 0x100) - 0x100;
                int k = (ins >> 10) & 3;
                if (k == 1) { wbmode = 1; wb = imm9; }
                else if (k == 3) { wbmode = 2; wb = imm9; }
                else if (k == 2) return 0;                                       /* unprivileged */
            }
        }
    }
    else return 0;
    unsigned char* m = (unsigned char*)(uintptr_t)(0x80000000u + (u32)a);
    for (int k = 0; k < 1 + pair; k++) {
        int r = k ? rt2 : rt;
        unsigned char* q = m + k * size;
        if (load) {
            u64 x = 0; memcpy(&x, q, size);
            if (sign && size < 8) { int sh = 64 - size * 8; x = (u64)((int64_t)(x << sh) >> sh); }
            if (to32 || (!sign && size <= 4)) x &= 0xFFFFFFFFu;
            if (r != 31) mc->regs[r] = x;
        } else {
            u64 x = r == 31 ? 0 : mc->regs[r];
            memcpy(q, &x, size);
        }
    }
    if (wbmode) mc->regs[rn] += wb;
    static int s_reported;
    if (!s_reported++) fprintf(stderr, "note: %s through a null pointer (+0x%X) done on PS1 RAM, as on the console\n",
                               load ? "read" : "write", (unsigned)a);
    mc->pc += 4;
    return 1;
}

int psx_watch_fault(siginfo_t* si, void* ucv)
{
    uintptr_t a = (uintptr_t)si->si_addr;
    if (!s_watchPage || (a & ~(uintptr_t)4095) != s_watchPage) return 0;
    ucontext_t* uc = (ucontext_t*)ucv;
    mcontext_t* mc = &uc->uc_mcontext;
    u32 ins = *(u32*)(uintptr_t)mc->pc;
    int simd = (ins >> 26) & 1, rt = ins & 31, rt2 = (ins >> 10) & 31, rn = (ins >> 5) & 31;
    int size = 0, pair = 0;
    long wb = 0; int wbmode = 0;          /* writeback of rn: 1 post-index, 2 pre-index */
    if ((ins & 0x3A000000u) == 0x28000000u && !((ins >> 22) & 1)) {           /* STP / STNP (store) */
        int opc = ins >> 30, idx = (ins >> 23) & 3;
        size = simd ? 4 << opc : (opc ? 8 : 4);
        pair = 1;
        long imm7 = ((long)((ins >> 15) & 0x7F) ^ 0x40) - 0x40;
        if (idx == 1) { wbmode = 1; wb = imm7 * size; }
        else if (idx == 3) { wbmode = 2; wb = imm7 * size; }
    }
    else if ((ins & 0x3A000000u) == 0x38000000u) {                           /* STR / STUR families */
        int opc = (ins >> 22) & 3, sz = ins >> 30;
        if (opc == 0) size = 1 << sz;
        else if (simd && opc == 2 && sz == 0) size = 16;
        if (size && !((ins >> 24) & 1)) {                                       /* not the imm12 form */
            if ((ins >> 21) & 1) { if (((ins >> 10) & 3) != 2) size = 0; }      /* register offset */
            else {
                long imm9 = ((long)((ins >> 12) & 0x1FF) ^ 0x100) - 0x100;
                int k = (ins >> 10) & 3;
                if (k == 1) { wbmode = 1; wb = imm9; }
                else if (k == 3) { wbmode = 2; wb = imm9; }
                else if (k == 2) size = 0;                                       /* unprivileged */
            }
        }
    }
    if (!size) {
        fprintf(stderr, "WATCH: unhandled store %08X at %p to %p; page unprotected\n", ins, (void*)mc->pc, (void*)a);
        void* bt[8]; int n = backtrace(bt, 8); backtrace_symbols_fd(bt, n, 2);
        watch_unprotect(); s_watchPage = 0; return 1;
    }
    unsigned char v[32];
    for (int k = 0; k < 1 + pair; k++) {
        int r = k ? rt2 : rt;
        if (simd) { const unsigned char* q = watch_vreg(mc, r); if (!q) { watch_unprotect(); s_watchPage = 0; return 1; } memcpy(v + k * size, q, size); }
        else { u64 x = r == 31 ? 0 : mc->regs[r]; memcpy(v + k * size, &x, size); }
    }
    int bytes = size * (1 + pair);
    watch_unprotect();
    memcpy((void*)a, v, bytes);
    watch_protect();
    if (wbmode) mc->regs[rn] += wb;           /* (rn == 31 would be sp: not used for PS1 RAM) */
    if (a < (uintptr_t)s_watchAddr + 4 && (uintptr_t)s_watchAddr < a + bytes) {
        extern int g_tenchuFrame;
        fprintf(stderr, "WATCH %08X = %08X (frame %d, pc %p)\n", s_watchAddr, *(volatile u32*)(uintptr_t)s_watchAddr, g_tenchuFrame, (void*)mc->pc);
        void* bt[10]; int n = backtrace(bt, 10); backtrace_symbols_fd(bt, n, 2);
    }
    mc->pc += 4;
    return 1;
}
void psx_watch_init(void)
{
    const char* e = getenv("TENCHU_WATCH");
    if (!e) return;
    s_watchAddr = (u32)strtoul(e, NULL, 16);
    s_watchPage = s_watchAddr & ~4095u;
    watch_protect();
    fprintf(stderr, "TENCHU_WATCH: watching writes to %08X\n", s_watchAddr);
}
