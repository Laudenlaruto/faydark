// Functions of the C library that are not the same everywhere, as the PS2's library (newlib) has them. The game's code calls them by these names (see link.py).
#include <cfenv>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>

// newlib's random numbers: a level's big edge pieces are chosen with them. The state is a variable of the game's, so that a save or a test can set it.
uint64_t libraryRandom = 1;

extern "C" void ps2_srand(unsigned seed) { libraryRandom = seed; }
extern "C" int ps2_rand()
{
    libraryRandom = libraryRandom * 6364136223846793005ull + 1;
    return int(libraryRandom >> 32 & 0x7FFFFFFF);
}

namespace {
// The library calculates numbers in texts itself and rounds them, whatever the processor does meanwhile.
struct Rounded {
    int before = fegetround();
    Rounded() { fesetround(FE_TONEAREST); }
    ~Rounded() { fesetround(before); }
};
}

extern "C" double ps2_strtod(const char *text, char **end)
{
    Rounded r;
    return strtod(text, end);
}
extern "C" double ps2_atof(const char *text) { return ps2_strtod(text, nullptr); }

#define PASS(call) \
    va_list arguments; \
    va_start(arguments, format); \
    Rounded r; \
    int n = call; \
    va_end(arguments); \
    return n;
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
extern "C" int ps2_sscanf(const char *text, const char *format, ...) { PASS(vsscanf(text, format, arguments)) }
extern "C" int ps2_sprintf(char *to, const char *format, ...) { PASS(vsprintf(to, format, arguments)) }
extern "C" int ps2_snprintf(char *to, size_t size, const char *format, ...) { PASS(vsnprintf(to, size, format, arguments)) }
extern "C" int ps2_vsprintf(char *to, const char *format, va_list arguments)
{
    Rounded r;
    return vsprintf(to, format, arguments);
}

// The old C library's state (src/engine/impure.h): the engine takes the standard files from it.
struct Reent {
    int error;
    FILE *in, *out, *err;
};
static Reent state = {0, stdin, stdout, stderr};
extern "C" Reent *_impure_ptr;
Reent *_impure_ptr = &state;
