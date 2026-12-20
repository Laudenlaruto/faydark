/* main/RPE_grid_selection: LG codec library (GSM 06.10 RPE coding, 64-bit words). */

extern long long gsm_FAC[];
extern long long __muldi3(long long a, long long b);

#ifdef NONMATCHING
/* NONMATCHING 45/147 identical, 66 aligned (size equal 0x25c, frame 208 equal): exp and mant are passed by address to
   the inlined xmaxc_to_exp_mant helper (stack slots 0x70/0x78, as in retail) and the saturating clamps use the ternary
   form. Remaining diff is register allocation: retail keeps Mc/out in s7/s8, temp3 in s0, xMc in s2, p in s3, temp2 in
   s4, temp1 in s5. */
/* Splits the coded block maximum into exponent and mantissa. */
static inline void xmaxc_to_exp_mant(long long xmaxc, long long *expon, long long *mantis)
{
    long long m, e = 0;

    if (xmaxc > 15)
        e = (xmaxc >> 3) - 1;
    m = xmaxc - (e << 3);
    if (m == 0) {
        e = -4;
        m = 7;
    } else {
        while (m <= 7) {
            m = m << 1 | 1;
            e--;
        }
        m -= 8;
    }
    *expon = e;
    *mantis = m;
}

/* Inverse APCM quantization of the 13 pulses (inlined), then their placement on the grid selected by Mc. */
void Gsm_RPE_Decoding(long long xmaxc, long long Mc, long long *xMc, long long *out)
{
    long long xMp[13];
    long long exp, mant, temp, temp3, temp2, temp1;
    long long *p;
    int i;

    xmaxc_to_exp_mant(xmaxc, &exp, &mant);
    temp1 = gsm_FAC[(int)mant];
    temp2 = 6 - exp;
    temp2 = temp2 >= 0x7FFF ? 0x7FFF : (temp2 < -0x8000 ? -0x8000 : temp2);
    temp = temp2 - 1;
    if (temp < 0x7FFF) {
        if (temp < -0x8000)
            temp = -0x8000;
        temp3 = 1 << (int)temp;
    } else {
        temp3 = 0x80000000;
    }
    p = xMp;
    for (i = 12; i != -1; i--) {
        temp = (*xMc++ << 13) - 0x7000;
        temp = __muldi3(temp1, temp) >> 15;
        temp += temp3;
        temp = temp >= 0x7FFF ? 0x7FFF : (temp < -0x8000 ? -0x8000 : temp);
        *p++ = temp >> (int)temp2;
    }
    p = xMp;
    i = 13;
    switch ((int)Mc) {
    case 3:
        *out++ = 0;
    case 2:
        do {
            *out++ = 0;
        case 1:
            *out++ = 0;
        case 0:
            *out++ = *p++;
        } while (--i);
    }
    while (++Mc < 4)
        *out++ = 0;
}

extern long long gsm_NRFAC[];

/* NONMATCHING 53/127 identical, 85 aligned (size 0x1fc vs 0x204): same frame and structure as retail (exp/mant in stack
   slots via the shared helper, int itest); retail keeps exp in s5 and mant in a0/a1 where ours picks other registers,
   and spills a3/t0 to the stack in the prologue. */
/* Quantizes the 13 pulses of a sub-block: finds the block maximum, codes it, and scales the pulses to 3 bits. */
void APCM_quantization(long long *xM, long long *xMc, long long *mant_out, long long *expon_out, long long *xmaxc_out)
{
    long long exp, mant, temp, temp1, temp2, xmax, xmaxc;
    long long *p;
    int i, itest;

    xmax = 0;
    p = xM;
    for (i = 12; i >= 0; i--) {
        temp = *p++;
        temp = temp < 0 ? -temp : temp;
        if (xmax < temp)
            xmax = temp;
    }
    exp = 0;
    temp = xmax >> 9;
    itest = 0;
    for (i = 5; i >= 0; i--) {
        itest |= (temp <= 0);
        temp = temp >> 1;
        if (itest == 0)
            exp++;
    }
    temp = exp + 5;
    xmaxc = (xmax >> (int)temp) + (exp << 3);
    xmaxc = xmaxc >= 0x7FFF ? 0x7FFF : (xmaxc < -0x8000 ? -0x8000 : xmaxc);
    xmaxc_to_exp_mant(xmaxc, &exp, &mant);
    temp1 = 6 - exp;
    temp2 = gsm_NRFAC[(int)mant];
    for (i = 0; i < 13; i++) {
        temp = xM[i] << (int)temp1;
        temp = __muldi3(temp, temp2) >> 27;
        xMc[i] = temp + 4;
    }
    *mant_out = mant;
    *expon_out = exp;
    *xmaxc_out = xmaxc;
}

/* NONMATCHING 221/256 identical, 236 aligned (size 0x3f8 vs 0x400): retail keeps Mc in s3, the shared sum in s4 and
   xM in s5, and ends with slt/xori/movn; ours swaps those registers. libgsm weighting-grid selection; sums the squared (x >> 2) of each of the four decimation grids
   (grids 0 and 3 share terms 1..12), keeps the strongest and copies its 13 samples to xM. */
#define GRID_TERM(i)                       \
    {                                      \
        temp = x[i] >> 2;                  \
        L_result += __muldi3(temp, temp);  \
    }

/* Picks the RPE grid (0..3) with the most energy and extracts its samples. */
void RPE_grid_selection(long long *x, long long *xM, long long *Mc_out)
{
    long long Mc, L_common_0_3, temp, EM, L_result;
    long long *p;
    int i;

    Mc = 0;
    L_result = 0;
    GRID_TERM(3);
    GRID_TERM(6);
    GRID_TERM(9);
    GRID_TERM(12);
    GRID_TERM(15);
    GRID_TERM(18);
    GRID_TERM(21);
    GRID_TERM(24);
    GRID_TERM(27);
    GRID_TERM(30);
    GRID_TERM(33);
    GRID_TERM(36);
    L_common_0_3 = L_result;
    GRID_TERM(0);
    EM = L_result << 1;

    L_result = 0;
    GRID_TERM(1);
    GRID_TERM(4);
    GRID_TERM(7);
    GRID_TERM(10);
    GRID_TERM(13);
    GRID_TERM(16);
    GRID_TERM(19);
    GRID_TERM(22);
    GRID_TERM(25);
    GRID_TERM(28);
    GRID_TERM(31);
    GRID_TERM(34);
    GRID_TERM(37);
    L_result <<= 1;
    if (L_result > EM) {
        Mc = 1;
        EM = L_result;
    }

    L_result = 0;
    GRID_TERM(2);
    GRID_TERM(5);
    GRID_TERM(8);
    GRID_TERM(11);
    GRID_TERM(14);
    GRID_TERM(17);
    GRID_TERM(20);
    GRID_TERM(23);
    GRID_TERM(26);
    GRID_TERM(29);
    GRID_TERM(32);
    GRID_TERM(35);
    GRID_TERM(38);
    L_result <<= 1;
    if (L_result > EM) {
        Mc = 2;
        EM = L_result;
    }

    L_result = L_common_0_3;
    GRID_TERM(39);
    L_result <<= 1;
    Mc = L_result > EM ? 3 : Mc;

    p = x + (int)Mc;
    for (i = 12; i >= 0; i--) {
        *xM++ = *p;
        p += 3;
    }
    *Mc_out = Mc;
}

/* NONMATCHING 35/189 identical, 66 aligned (size equal 0x2fc): weighting filter, grid selection, APCM quantization,
   then the local decode written back over e. Register allocation and the frame layout (retail 0x290) still differ. */
/* RPE encoding of one sub-frame: weights the residual, picks the grid, quantizes and reconstructs the excitation. */
void Gsm_RPE_Encoding(long long *e, long long *xmaxc, long long *Mc, long long *xMc)
{
    long long x[40], xM[13], xMp[13];
    long long mant, expon, temp, temp1, temp2, temp3;
    long long *src, *dst, *p, *q;
    int k;

    src = e - 5;
    dst = x;
    for (k = 39; k != -1; k--) {
        temp = -(src[0] << 7) - (src[1] << 8) + (src[3] << 11) + 4096 + (src[4] << 10) + (src[4] << 12) +
               (src[5] << 13) + (src[6] << 10) + (src[6] << 12) + (src[7] << 11) - (src[9] << 8) - (src[10] << 7);
        temp = temp >> 13;
        *dst++ = temp >= 0x7FFF ? 0x7FFF : (temp < -0x8000 ? -0x8000 : temp);
        src++;
    }
    RPE_grid_selection(x, xM, Mc);
    APCM_quantization(xM, xMc, &mant, &expon, xmaxc);
    temp1 = gsm_FAC[(int)mant];
    temp2 = 6 - expon;
    temp2 = temp2 >= 0x7FFF ? 0x7FFF : (temp2 < -0x8000 ? -0x8000 : temp2);
    temp = temp2 - 1;
    if (temp < 0x7FFF) {
        if (temp < -0x8000)
            temp = -0x8000;
        temp3 = 1 << (int)temp;
    } else {
        temp3 = 0x80000000;
    }
    p = xMp;
    q = xMc;
    for (k = 12; k != -1; k--) {
        temp = (*q++ << 13) - 0x7000;
        temp = __muldi3(temp1, temp) >> 15;
        temp += temp3;
        temp = temp >= 0x7FFF ? 0x7FFF : (temp < -0x8000 ? -0x8000 : temp);
        *p++ = temp >> (int)temp2;
    }
    p = xMp;
    k = 13;
    switch ((int)*Mc) {
    case 3:
        *e++ = 0;
    case 2:
        do {
            *e++ = 0;
        case 1:
            *e++ = 0;
        case 0:
            *e++ = *p++;
        } while (--k);
    }
    {
        long long m = *Mc;
        while (++m < 4)
            *e++ = 0;
    }
}
#endif
