/* The PS2 has an instruction for sqrtf, which rounds to nearest whatever the rest does (as PCSX2 has it). */
float sqrtf_of_the_ps2(float x) __asm__("_ps2_sqrtf");
float sqrtf_of_the_ps2(float x)
{
    unsigned long m, n;
    __asm__ volatile("mrs %0, fpcr" : "=r"(m));
    n = m & ~(3ul << 22);
    __asm__ volatile("msr fpcr, %1\n\tisb\n\tfsqrt %s0, %s0\n\tmsr fpcr, %2\n\tisb" : "+w"(x) : "r"(n), "r"(m));
    return x;
}
