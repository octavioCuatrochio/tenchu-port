/* Support code of the port itself (not from the game). */
#include "common.h"
#include <stdlib.h>

#define MAX_SEEN 4096
static const char* s_seen[MAX_SEEN]; static int s_nseen;

void port_unimplemented(const char* name, unsigned psx_addr)
{
    for (int i = 0; i < s_nseen; i++) if (strcmp(s_seen[i], name) == 0) return;   /* report each one once */
    if (s_nseen < MAX_SEEN) s_seen[s_nseen++] = name;
    fprintf(stderr, "UNIMPLEMENTED %s (PS1 %08X)\n", name, psx_addr);
}

void* psx_fixed_address(unsigned psx_addr)
{
    fprintf(stderr, "FATAL: game touched fixed PS1 address %08X, which has no PC equivalent yet\n", psx_addr);
    abort();
}

/* ---- crash report: fault address and a backtrace (no debugger on the dev phone) ---- */
#if !defined(_WIN32)
#include <signal.h>
#include <execinfo.h>
#include <unistd.h>
int psx_watch_fault(siginfo_t* si, void* ctx);
int psx_lowmem_fault(siginfo_t* si, void* ctx);
static void on_crash(int sig, siginfo_t* si, void* ctx)
{
    if (sig == SIGSEGV && psx_watch_fault(si, ctx)) return;   /* TENCHU_WATCH */
    if (sig == SIGSEGV && psx_lowmem_fault(si, ctx)) return;  /* null pointer + offset: PS1 low RAM */
    void* bt[64];
    char msg[128];
    int n = snprintf(msg, sizeof msg, "\nCRASH: signal %d at address %p\n", sig, si->si_addr);
    write(2, msg, n);
    n = backtrace(bt, 64);
    backtrace_symbols_fd(bt, n, 2);
#ifdef TENCHU_ANDROID_APP
    usleep(300000);     /* stderr is a pipe to logcat / tenchu-stderr.log (android_app.c): let it drain */
#endif
    _exit(128 + sig);
}
__attribute__((constructor)) static void install_crash_handler(void)
{
    static char altstack[65536];
    stack_t ss = { .ss_sp = altstack, .ss_size = sizeof altstack };
    struct sigaction sa;
    sigaltstack(&ss, NULL);
    memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = on_crash;
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
    sigaction(SIGSEGV, &sa, NULL);
    sigaction(SIGBUS, &sa, NULL);
    sigaction(SIGABRT, &sa, NULL);
}
#endif
