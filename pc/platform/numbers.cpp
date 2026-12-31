// Division of single precision: the one calculation (with the square root, ps2_sqrtf) that the PS2's processor rounds to nearest, as PCSX2 has it, while everything else is
// cut off. cc.py puts these calls into the game's code.
#include <cstdint>

#if defined(__aarch64__)
// Single precision knows no numbers near zero, and what is too large (a division by zero, too) becomes the largest number.
extern "C" float ps2_fdiv(float a, float b)
{
    uint64_t before;
    float r;
    __asm__ volatile("mrs %0, fpcr" : "=r"(before));
    if (!(before >> 22 & 3))
        return a / b;                           // nobody asked for the PS2's numbers
    __asm__ volatile("msr fpcr, %0" : : "r"((before & ~(3ull << 22)) | 1ull << 24));
    __asm__ volatile("fdiv %s0, %s1, %s2" : "=w"(r) : "w"(a), "w"(b));
    __asm__ volatile("msr fpcr, %0" : : "r"(before));
    uint32_t bits, x, y;
    __builtin_memcpy(&bits, &r, 4);
    if ((bits & 0x7F800000) == 0x7F800000) {
        __builtin_memcpy(&x, &a, 4);
        __builtin_memcpy(&y, &b, 4);
        bits = ((x ^ y) & 0x80000000) | 0x7F7FFFFF;
        __builtin_memcpy(&r, &bits, 4);
    }
    return r;
}

// The square root is rounded to nearest, too, and of a number below zero it is that of the number without its sign.
extern "C" float ps2_sqrtf(float x)
{
    uint64_t before;
    __asm__ volatile("mrs %0, fpcr" : "=r"(before));
    if (!(before >> 22 & 3))
        return __builtin_sqrtf(x);
    __asm__ volatile("msr fpcr, %0" : : "r"((before & ~(3ull << 22)) | 1ull << 24));
    __asm__ volatile("fabs %s0, %s0\n\tfsqrt %s0, %s0" : "+w"(x));
    __asm__ volatile("msr fpcr, %0" : : "r"(before));
    return x;
}
#else
#error "numbers.cpp: this processor's way of rounding is not written yet"
#endif
