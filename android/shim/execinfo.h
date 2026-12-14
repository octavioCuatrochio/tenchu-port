/* Android app build: bionic has backtrace() only from API 33 (and Termux's libandroid-execinfo is not part
 * of the APK). The port's crash/watch reports use these two; src/port/android_app.c implements them with
 * the unwinder (_Unwind_Backtrace) and dladdr. */
#ifndef TENCHU_ANDROID_EXECINFO_H
#define TENCHU_ANDROID_EXECINFO_H
#ifdef __cplusplus
extern "C" {
#endif
int backtrace(void** buffer, int size);
void backtrace_symbols_fd(void* const* buffer, int size, int fd);
#ifdef __cplusplus
}
#endif
#endif
