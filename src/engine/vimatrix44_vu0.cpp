// VIMatrix44: the functions that use the vector unit VU0. Each block holds only its instructions, which C++ has no words for.
#define VIVECT4_PROJECT
#define VIVECT4_COPY
#include "vimath.h"

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
extern "C" void sceVu0ApplyMatrix(sceVu0FVECTOR out, const VIMatrix44 &m, sceVu0FVECTOR v);

// 0x010D07F8
void VIMatrix44::Zero()
{
    asm volatile(
        ".set noreorder\n\t"
        "vsub.xyzw $vf4, $vf0, $vf0\n\t"
        "sqc2 $vf4, 0x30(%0)\n\t"
        "sqc2 $vf4, 0x20(%0)\n\t"
        "sqc2 $vf4, 0x10(%0)\n\t"
        "sqc2 $vf4, 0x0(%0)\n\t"
        ".set reorder"
        : : "r"(this) : "memory");
}

// 0x010D0818
void VIMatrix44::Identity()
{
    asm volatile(
        ".set noreorder\n\t"
        "vsub.xyzw $vf4, $vf0, $vf0\n\t"
        "vadd.w $vf4, $vf4, $vf0\n\t"
        "vmr32.xyzw $vf5, $vf4\n\t"
        "vmr32.xyzw $vf6, $vf5\n\t"
        "vmr32.xyzw $vf7, $vf6\n\t"
        "sqc2 $vf4, 0x30(%0)\n\t"
        "sqc2 $vf5, 0x20(%0)\n\t"
        "sqc2 $vf6, 0x10(%0)\n\t"
        "sqc2 $vf7, 0x00(%0)\n\t"
        ".set reorder"
        : : "r"(this) : "memory");
}

// a, then b. 0x010D0848
void VIMatrix44::Mul(const VIMatrix44 &a, const VIMatrix44 &b)
{
    asm volatile(
        ".set noreorder\n\t"
        "lqc2 $vf8, 0x0(%1)\n\t"
        "lqc2 $vf4, 0x0(%2)\n\t"
        "lqc2 $vf5, 0x10(%2)\n\t"
        "lqc2 $vf6, 0x20(%2)\n\t"
        "lqc2 $vf7, 0x30(%2)\n\t"
        "lqc2 $vf9, 0x10(%1)\n\t"
        "vmulax.xyzw ACC, $vf4, $vf8x\n\t"
        "vmadday.xyzw ACC, $vf5, $vf8y\n\t"
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n\t"
        "vmaddw.xyzw $vf12, $vf7, $vf8w\n\t"
        "lqc2 $vf10, 0x20(%1)\n\t"
        "vmulax.xyzw ACC, $vf4, $vf9x\n\t"
        "vmadday.xyzw ACC, $vf5, $vf9y\n\t"
        "vmaddaz.xyzw ACC, $vf6, $vf9z\n\t"
        "vmaddw.xyzw $vf13, $vf7, $vf9w\n\t"
        "sqc2 $vf12, 0x0(%0)\n\t"
        "lqc2 $vf11, 0x30(%1)\n\t"
        "vmulax.xyzw ACC, $vf4, $vf10x\n\t"
        "vmadday.xyzw ACC, $vf5, $vf10y\n\t"
        "vmaddaz.xyzw ACC, $vf6, $vf10z\n\t"
        "vmaddw.xyzw $vf14, $vf7, $vf10w\n\t"
        "sqc2 $vf13, 0x10(%0)\n\t"
        "vmulax.xyzw ACC, $vf4, $vf11x\n\t"
        "vmadday.xyzw ACC, $vf5, $vf11y\n\t"
        "vmaddaz.xyzw ACC, $vf6, $vf11z\n\t"
        "vmaddw.xyzw $vf15, $vf7, $vf11w\n\t"
        "sqc2 $vf14, 0x20(%0)\n\t"
        "sqc2 $vf15, 0x30(%0)\n\t"
        ".set reorder"
        : : "r"(this), "r"(&a), "r"(&b) : "memory");
}

// 0x010D08C0; in place in the four below and in operator*
void VIMatrix44::Mul(const VIVect4 &v, VIVect4 &out) const
{
    asm volatile(
        ".set noreorder\n\t"
        "lqc2 $vf4, 0x0(%0)\n\t"
        "lqc2 $vf5, 0x10(%0)\n\t"
        "lqc2 $vf6, 0x20(%0)\n\t"
        "lqc2 $vf7, 0x30(%0)\n\t"
        "lqc2 $vf8, 0x0(%1)\n\t"
        "vmulax.xyzw ACC, $vf4, $vf8x\n\t"
        "vmadday.xyzw ACC, $vf5, $vf8y\n\t"
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n\t"
        "vmaddw.xyzw $vf9, $vf7, $vf8w\n\t"
        "sqc2 $vf9, 0x0(%2)\n\t"
        ".set reorder"
        : : "r"(this), "r"(&v), "r"(&out) : "memory");
}

void VIMatrix44::Mul(const VIVect4 &v, VIVect3 &out) const
{
    VIVect4 result;
    Mul(v, result);
    out.Set(result.x, result.y, result.z);
}

void VIMatrix44::Mul(const VIVect3 &v, VIVect4 &out) const
{
    VIVect4 point(v.x, v.y, v.z, 1.0f);
    Mul(point, out);
}

void VIMatrix44::Mul(const VIVect3 &v, VIVect3 &out) const
{
    VIVect4 point(v.x, v.y, v.z, 1.0f);
    VIVect4 result;
    Mul(point, result);
    out.Set(result.x, result.y, result.z);
}

void VIMatrix44::SubMatrixMul(const VIVect3 &v, VIVect3 &out) const
{
    VIVect4 way(v.x, v.y, v.z, 0.0f);
    VIVect4 result;
    Mul(way, result);
    out.Set(result.x, result.y, result.z);
}

// m has no projection. 0x010D0AB0
void VIMatrix44::InvertAffine(const VIMatrix44 &m)
{
    asm volatile(
        ".set noreorder\n\t"
        "lqc2 $vf4, 0x0(%1)\n\t"
        "lqc2 $vf5, 0x10(%1)\n\t"
        "lqc2 $vf6, 0x20(%1)\n\t"
        "lqc2 $vf7, 0x30(%1)\n\t"
        "vopmula.xyz ACC, $vf5, $vf6\n\t"
        "vopmsub.xyz $vf8, $vf6, $vf5\n\t"
        "vopmula.xyz ACC, $vf4, $vf6\n\t"
        "vopmsub.xyz $vf9, $vf6, $vf4\n\t"
        "vopmula.xyz ACC, $vf4, $vf5\n\t"
        "vopmsub.xyz $vf10, $vf5, $vf4\n\t"
        "vmul.xyz $vf11, $vf4, $vf8\n\t"
        "vaddx.x $vf14, $vf0, $vf8x\n\t"
        "vsubx.y $vf14, $vf0, $vf9x\n\t"
        "vaddx.z $vf14, $vf0, $vf10x\n\t"
        "vmulax.w ACC, $vf0, $vf11x\n\t"
        "vmadday.w ACC, $vf0, $vf11y\n\t"
        "vmaddz.w $vf12, $vf0, $vf11z\n\t"
        "vaddy.x $vf15, $vf0, $vf8y\n\t"
        "vsuby.y $vf15, $vf0, $vf9y\n\t"
        "vaddy.z $vf15, $vf0, $vf10y\n\t"
        "vdiv Q, $vf0w, $vf12w\n\t"
        "vaddz.x $vf16, $vf0, $vf8z\n\t"
        "vsubz.y $vf16, $vf0, $vf9z\n\t"
        "vaddz.z $vf16, $vf0, $vf10z\n\t"
        "vmulx.w $vf14, $vf0, $vf0x\n\t"
        "vmulx.w $vf15, $vf0, $vf0x\n\t"
        "vmulx.w $vf16, $vf0, $vf0x\n\t"
        "vmulw.w $vf17, $vf0, $vf0w\n\t"
        "vmulq.xyz $vf14, $vf14, Q\n\t"
        "vmulq.xyz $vf15, $vf15, Q\n\t"
        "vmulq.xyz $vf16, $vf16, Q\n\t"
        "vmulax.xyz ACC, $vf0, $vf0x\n\t"
        "vmsubax.xyz ACC, $vf14, $vf7x\n\t"
        "vmsubay.xyz ACC, $vf15, $vf7y\n\t"
        "vmsubz.xyz $vf17, $vf16, $vf7z\n\t"
        "sqc2 $vf14, 0x0(%0)\n\t"
        "sqc2 $vf15, 0x10(%0)\n\t"
        "sqc2 $vf16, 0x20(%0)\n\t"
        "sqc2 $vf17, 0x30(%0)\n\t"
        ".set reorder"
        : : "r"(this), "r"(&m) : "memory");
}

VIVect4 operator*(const VIVect4 &v, const VIMatrix44 &m)
{
    VIVect4 result;
    m.Mul(v, result);
    return result;
}

VIVect4 operator*(const VIVect3 &v, const VIMatrix44 &m)
{
    sceVu0FVECTOR point = { v.x, v.y, v.z, 1.0f };
    sceVu0FVECTOR result;
    sceVu0ApplyMatrix(result, m, point);
    return VIVect4(result[0], result[1], result[2], result[3]);
}
