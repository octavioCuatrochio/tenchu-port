/* Android app glue (only in the APK build: CMake -DTENCHU_ANDROID_APP=ON, see android/build-apk.sh).
 *
 * The game is libmain.so, loaded by SDL's Java activity (android/java/com/tenchu/port/TenchuActivity.java),
 * which calls SDL_main(argc, argv) with argv[1] = the disc image path. Here:
 *  - PS1 memory is mapped as soon as the library is loaded (before ART can put anything at 0x80000000);
 *  - stdout/stderr go to logcat (tag "tenchu") and to tenchu-stderr.log;
 *  - the working directory becomes the app's own folder on the shared storage
 *    (/sdcard/Android/data/com.tenchu.port/files, internal files dir if that is unavailable), so the
 *    relative files of the port and PsyCross (memory card 0.MCD, the PsyCross log, screenshots) land there;
 *  - backtrace() / backtrace_symbols_fd() for the crash report (bionic has them only from API 33).
 * PsyCross and the game are built with -U__ANDROID__ (PsyCross's desktop path), so SDL's Android functions
 * are declared here by hand. */
#ifdef TENCHU_ANDROID_APP
#include <android/log.h>
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <unwind.h>

extern const char* SDL_AndroidGetExternalStoragePath(void);
extern const char* SDL_AndroidGetInternalStoragePath(void);
extern int SDL_ShowSimpleMessageBox(unsigned flags, const char* title, const char* message, void* window);
extern void psx_mem_init(void);
extern int main(int argc, char** argv);

#define TAG "tenchu"

/* ---------------------------------------------------------------- touch sticks (TouchControls.java) */
#include <jni.h>
extern void PsyX_Pad_SetTouchStick(int which, int held, float x, float y);

/* which: 0 left (the d-pad's exact direction), 1 right (camera); x, y in -1..1, y down */
JNIEXPORT void JNICALL Java_com_tenchu_port_TouchControls_nativeStick(JNIEnv* env, jclass cls, jint which, jboolean held,
                                                                      jfloat x, jfloat y)
{
    (void)env; (void)cls;
    PsyX_Pad_SetTouchStick(which, held ? 1 : 0, x, y);
}

/* ---------------------------------------------------------------- PS1 memory, early */
__attribute__((constructor)) static void map_early(void)
{
    psx_mem_init();     /* fixed mappings at 0x80000000..0x81C04000 (the scratchpad at 0x81C00000: SPAD()); exits with a log on failure */
}

/* ---------------------------------------------------------------- stdout/stderr -> logcat + file */
static int s_logFile = -1;

static void* log_thread(void* arg)
{
    int fd = (int)(intptr_t)arg;
    char buf[2048];
    size_t len = 0;
    for (;;) {
        ssize_t n = read(fd, buf + len, sizeof buf - 1 - len);
        if (n <= 0) { if (n < 0 && errno == EINTR) continue; break; }
        if (s_logFile >= 0) write(s_logFile, buf + len, (size_t)n);
        len += (size_t)n;
        /* one logcat line per text line */
        char* start = buf;
        char* nl;
        while ((nl = memchr(start, '\n', (size_t)(buf + len - start))) != NULL) {
            *nl = 0;
            __android_log_write(ANDROID_LOG_INFO, TAG, start);
            start = nl + 1;
        }
        len = (size_t)(buf + len - start);
        memmove(buf, start, len);
        if (len == sizeof buf - 1) { buf[len] = 0; __android_log_write(ANDROID_LOG_INFO, TAG, buf); len = 0; }
    }
    return NULL;
}

static void redirect_output(void)
{
    int p[2];
    s_logFile = open("tenchu-stderr.log", O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0644);
    if (pipe(p) != 0) return;
    setvbuf(stdout, NULL, _IOLBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);
    dup2(p[1], 1);
    dup2(p[1], 2);
    close(p[1]);
    pthread_t t;
    pthread_create(&t, NULL, log_thread, (void*)(intptr_t)p[0]);
    pthread_detach(t);
}

/* ---------------------------------------------------------------- backtrace (execinfo replacement) */
struct bt_state { void** buf; int n, max; };

static _Unwind_Reason_Code bt_step(struct _Unwind_Context* ctx, void* arg)
{
    struct bt_state* s = arg;
    uintptr_t pc = _Unwind_GetIP(ctx);
    if (pc) {
        if (s->n >= s->max) return _URC_END_OF_STACK;
        s->buf[s->n++] = (void*)pc;
    }
    return _URC_NO_REASON;
}

int backtrace(void** buffer, int size)
{
    struct bt_state s = { buffer, 0, size };
    if (size > 0) _Unwind_Backtrace(bt_step, &s);
    return s.n;
}

void backtrace_symbols_fd(void* const* buffer, int size, int fd)
{
    for (int i = 0; i < size; i++) {
        Dl_info di;
        char line[512];
        int n;
        if (dladdr(buffer[i], &di) && di.dli_fname) {
            const char* lib = strrchr(di.dli_fname, '/');
            lib = lib ? lib + 1 : di.dli_fname;
            if (di.dli_sname)
                n = snprintf(line, sizeof line, "%s(%s+0x%lx) [%p]\n", lib, di.dli_sname,
                             (unsigned long)((uintptr_t)buffer[i] - (uintptr_t)di.dli_saddr), buffer[i]);
            else
                n = snprintf(line, sizeof line, "%s(+0x%lx) [%p]\n", lib,
                             (unsigned long)((uintptr_t)buffer[i] - (uintptr_t)di.dli_fbase), buffer[i]);
        } else {
            n = snprintf(line, sizeof line, "[%p]\n", buffer[i]);
        }
        if (n > 0) write(fd, line, (size_t)(n < (int)sizeof line ? n : (int)sizeof line - 1));
    }
}

/* ---------------------------------------------------------------- entry point, called by SDLActivity */
int SDL_main(int argc, char** argv)
{
    const char* dir = SDL_AndroidGetExternalStoragePath();
    if (!dir || chdir(dir) != 0) {
        dir = SDL_AndroidGetInternalStoragePath();
        if (dir) chdir(dir);
    }
    /* Testing on a device without adb: a "tenchu_env.txt" next to the disc image sets environment variables,
     * one KEY=VALUE per line ('#' comments), the same TENCHU_* test switches as on PC (TENCHU_BOOT, TENCHU_PAD,
     * TENCHU_SHOT, ...). TENCHU_WORKDIR=<dir> also moves the working directory, so the log, screenshots and
     * the memory card go there (e.g. the disc's folder, which Termux can read). Absent: nothing changes. */
    static char envdir[1024];
    if (argc >= 2 && argv[1]) {
        snprintf(envdir, sizeof envdir, "%s", argv[1]);
        char* slash = strrchr(envdir, '/');
        if (slash) {
            char path[1100];
            *slash = 0;
            snprintf(path, sizeof path, "%s/tenchu_env.txt", envdir);
            FILE* f = fopen(path, "r");
            if (f) {
                char line[1024];
                while (fgets(line, sizeof line, f)) {
                    line[strcspn(line, "\r\n")] = 0;
                    char* eq = strchr(line, '=');
                    if (line[0] == '#' || !eq) continue;
                    *eq = 0;
                    setenv(line, eq + 1, 1);
                }
                fclose(f);
                const char* wd = getenv("TENCHU_WORKDIR");
                if (wd && *wd && chdir(wd) == 0) dir = wd;
            }
        }
    }
    redirect_output();
    printf("Tenchu (Android): working directory %s\n", dir ? dir : "(none)");

    if (argc < 2 || access(argv[1], R_OK) != 0) {
        char msg[1024];
        snprintf(msg, sizeof msg,
                 "The disc image could not be opened:\n%s\n\nPut \"Tenchu - Stealth Assassins (USA).bin\" in\n%s\nand start the app again.",
                 argc >= 2 ? argv[1] : "(no path given)", dir ? dir : "the app folder");
        fprintf(stderr, "%s\n", msg);
        SDL_ShowSimpleMessageBox(0x10 /* SDL_MESSAGEBOX_ERROR */, "Tenchu", msg, NULL);
        return 1;
    }
    char* args[3] = { argv[0] ? argv[0] : "tenchu", argv[1], NULL };
    int r = main(2, args);
    fflush(NULL);
    /* the game's threads and PsyCross's global state cannot be restarted inside this process:
     * end it, so the next launch starts fresh (SDLActivity would otherwise reuse the loaded library) */
    _exit(r);
}
#endif
