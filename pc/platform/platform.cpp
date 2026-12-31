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

// When the program crashes it says where: signal, address, and the functions on the way there.
static void crashed(int signal, siginfo_t *info, void *context)
{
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

// The PS2 has an instruction for sqrtf; it rounds to nearest whatever the rest does (as PCSX2 has it).
extern "C" float ps2_sqrtf(float x)
{
#if defined(__aarch64__)
    unsigned long long before;
    __asm__ volatile("mrs %0, fpcr" : "=r"(before));
    unsigned long long nearest = before & ~(3ull << 22);
    __asm__ volatile("msr fpcr, %1\n\tisb\n\tfsqrt %s0, %s0\n\tmsr fpcr, %2\n\tisb" : "+w"(x) : "r"(nearest), "r"(before));
    return x;
#else
    return __builtin_sqrtf(x);
#endif
}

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
