// The base of the port: the game's memory, and the PS2's small library functions.
#include "platform.h"

#include <execinfo.h>
#include <signal.h>
#include <unistd.h>

#include <cctype>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>

// The game's 4-byte pointers (FILE_POINTER in src/ptrint.h) count from here. Everything the game points to is part of the program: its variables, the data from
// the executable, its heap. So the start of the program serves: nothing points to the header there, and 0 means "no pointer". (Not a place before it: Apple's
// linker cannot write that down, and says nothing.)
#ifdef __APPLE__
#include <mach-o/ldsyms.h>
char *gameMemory = (char *)&_mh_execute_header;
#define PREFIX "_"
#else
extern "C" char __executable_start[];
char *gameMemory = __executable_start;
#define PREFIX ""
#endif

extern "C" void missingFunction(const char *name)
{
    fflush(stdout);
    fprintf(stderr, "the game called %s, which is not there yet\n", name);
    exit(70);
}

// The PS2 has memory at address 0, and nothing but zeros there. The original reads from it now and then, through a pointer that is 0 because something was not found, and goes on. Here such a
// read is an error; this finishes it as the PS2 does, with zeros, and says once where it was, so that the place can be put right. Writes there are lost.
#if defined(__APPLE__) && defined(__arm64__)
static bool readZero(siginfo_t *info, ucontext_t *context)
{
    if ((uintptr_t)info->si_addr >= 0x10000 || ((uintptr_t)context->uc_mcontext->__ss.__pc & 3))
        return false;
    auto &s = context->uc_mcontext->__ss;
    const uint32_t op = *(const uint32_t *)s.__pc;
    auto whole = [&](uint32_t n, uint64_t v) {
        if (n < 29) s.__x[n] = v;
        else if (n == 29) s.__fp = v;
        else if (n == 30) s.__lr = v;
    };
    auto base = [&](int64_t by) {
        const uint32_t n = op >> 5 & 31;
        if (n < 29) s.__x[n] += uint64_t(by);
        else if (n == 31) s.__sp += uint64_t(by);
    };
    auto vector = [&](uint32_t n) { memset(&context->uc_mcontext->__ns.__v[n], 0, 16); };
    const bool floats = op >> 26 & 1;
    if ((op >> 27 & 7) == 7) {                          // one register
        const uint32_t kind = op >> 22 & 3;
        if (kind) {
            if (floats) {
                if (kind & 1) vector(op & 31);
            } else
                whole(op & 31, 0);
        }
        if (!(op >> 24 & 1) && !(op >> 21 & 1) && (op >> 10 & 1))       // the address moves on
            base(int64_t(int32_t(op << 11) >> 23));
    } else if ((op >> 27 & 7) == 5) {                   // two
        if (op >> 22 & 1) {
            if (floats) vector(op & 31), vector(op >> 10 & 31);
            else whole(op & 31, 0), whole(op >> 10 & 31, 0);
        }
        if (op >> 23 & 1)
            base(int64_t(int32_t(op << 10) >> 25) * (floats ? 4 << (op >> 30) : op >> 31 ? 8 : 4));
    } else
        return false;
    static uint64_t told[64];
    static int n = 0;
    bool known = n == 64;
    for (int i = 0; i < n; i++)
        known |= told[i] == s.__pc;
    if (!known) {
        told[n++] = s.__pc;
        void *place[2] = {(void *)s.__pc, (void *)s.__lr};
        dprintf(2, "through a null pointer (address %p):\n", info->si_addr);
        backtrace_symbols_fd(place, 2, 2);
    }
    s.__pc += 4;
    return true;
}
#endif

// When the program crashes it says where: signal, address, and the functions on the way there.
static void crashed(int signal, siginfo_t *info, void *context)
{
#if defined(__APPLE__) && defined(__arm64__)
    if ((signal == SIGSEGV || signal == SIGBUS) && readZero(info, (ucontext_t *)context))
        return;
#endif
    void *frames[41];
    int n = 1 + backtrace(frames + 1, 40);
    frames[0] = nullptr;
#if defined(__APPLE__) && defined(__arm64__)
    frames[0] = (void *)((ucontext_t *)context)->uc_mcontext->__ss.__pc;            // the very instruction; the list below it starts with where it returns to
#endif
    dprintf(2, "crashed: signal %d (%s) at address %p\n", signal, strsignal(signal), info->si_addr);
    backtrace_symbols_fd(frames, n, 2);
    _exit(128 + signal);
}

__attribute__((constructor)) static void watch()
{
    struct sigaction a {};
    a.sa_sigaction = crashed;
    a.sa_flags = SA_SIGINFO;
    for (int s : {SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGABRT})
        sigaction(s, &a, nullptr);
}

extern "C" int scePrintf(const char *format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    int n = vprintf(format, arguments);
    va_end(arguments);
    return n;
}

// The kinds of the characters, for the PS2's isupper() and the like: 1 capital, 2 small letter, 4 digit, 8 space, 16 punctuation, 32 control, 64 hexadecimal, 128 blank.
// The entry for a character stands one behind its number (the first is for -1).
#define EIGHT(x) x, x, x, x, x, x, x, x
extern "C" const char _ctype_[257] = {
    0,
    EIGHT(32), 32, 40, 40, 40, 40, 40, 32, 32, EIGHT(32), EIGHT(32),
    char(136), 16, 16, 16, 16, 16, 16, 16, EIGHT(16), EIGHT(4), 4, 4, 16, 16, 16, 16, 16, 16,
    16, 65, 65, 65, 65, 65, 65, 1, EIGHT(1), EIGHT(1), 1, 1, 1, 16, 16, 16, 16, 16,
    16, 66, 66, 66, 66, 66, 66, 2, EIGHT(2), EIGHT(2), 2, 2, 2, 16, 16, 16, 16, 32,
};
#undef EIGHT

extern "C" char *strlwr(char *text)
{
    for (char *c = text; *c; c++)
        *c = char(tolower((unsigned char)*c));
    return text;
}

extern "C" char *strupr(char *text)
{
    for (char *c = text; *c; c++)
        *c = char(toupper((unsigned char)*c));
    return text;
}

// A few files declare these without extern "C": the old compiler took them for its own all the same.
#define PLAIN(result, name, mangled, parameters, call) \
    result plain_##name parameters __asm__(PREFIX mangled); \
    result plain_##name parameters { return call; }
PLAIN(int, memcmp, "_Z6memcmpPKvS0_m", (const void *a, const void *b, unsigned long n), memcmp(a, b, n))
PLAIN(void *, memcpy, "_Z6memcpyPvPKvm", (void *a, const void *b, unsigned long n), memcpy(a, b, n))
PLAIN(void *, memset, "_Z6memsetPvim", (void *a, int b, unsigned long n), memset(a, b, n))
PLAIN(int, strcmp, "_Z6strcmpPKcS0_", (const char *a, const char *b), strcmp(a, b))
PLAIN(char *, strcpy, "_Z6strcpyPcPKc", (char *a, const char *b), strcpy(a, b))

#if defined(__aarch64__)
PS2Numbers::PS2Numbers()
{
    __asm__ volatile("mrs %0, fpcr" : "=r"(before));
    unsigned long long now = before | 3ull << 22 | 1ull << 24;      // towards zero, flush to zero
    __asm__ volatile("msr fpcr, %0" : : "r"(now));
}
PS2Numbers::~PS2Numbers() { __asm__ volatile("msr fpcr, %0" : : "r"(before)); }
#elif defined(__SSE__)
#include <xmmintrin.h>
PS2Numbers::PS2Numbers() : before(_mm_getcsr()) { _mm_setcsr((unsigned(before) & ~0x6000u) | 0x6000u | 0x8040u); }
PS2Numbers::~PS2Numbers() { _mm_setcsr(unsigned(before)); }
#endif
