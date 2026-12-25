/* main/RPE_grid_selection: LG codec library (GSM 06.10 RPE coding, 64-bit words). */

extern long long gsm_FAC[];
extern long long gsm_NRFAC[];
extern long long __muldi3(long long a, long long b);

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

#ifdef NONMATCHING
/* NONMATCHING: Gsm_RPE_Decoding 144/147 and Gsm_RPE_Encoding 186/189 (sizes equal). The only difference in
   both is the sum `temp + temp3` in the inverse quantization loop: retail holds it in a0 before the clamp, ours in
   a1. Helper, statement-order and clamp forms tried, plus a permuter run. */
static inline long long gsm_saturate(long long x)
{
    return x >= 0x7FFF ? 0x7FFF : (x < -0x8000 ? -0x8000 : x);
}

static inline long long gsm_asl(long long n)
{
    return n >= 0x7FFF ? (int)0x80000000 : 1 << (int)(n < -0x8000 ? -0x8000 : n);
}

static inline void APCM_inverse_quantization(long long *xMc, long long mant, long long expon, long long *xMp)
{
    long long temp, temp1, temp2, temp3;
    int i;

    temp1 = gsm_FAC[(int)mant];
    temp2 = gsm_saturate(6 - expon);
    temp3 = gsm_asl(temp2 - 1);
    for (i = 13; i--;) {
        temp = *xMc++ << 13;
        temp -= 0x7000;
        temp = __muldi3(temp1, temp) >> 15;
        temp = gsm_saturate(temp + temp3);
        *xMp++ = temp >> (int)temp2;
    }
}

static inline void RPE_grid_positioning(long long Mc, long long *xMp, long long *ep)
{
    int i = 13;

    switch (Mc) {
    case 3:
        *ep++ = 0;
    case 2:
        do {
            *ep++ = 0;
        case 1:
            *ep++ = 0;
        case 0:
            *ep++ = *xMp++;
        } while (--i);
    }
    while (++Mc < 4)
        *ep++ = 0;
}

/* Inverse APCM quantization of the 13 pulses, then their placement on the grid selected by Mc. */
void Gsm_RPE_Decoding(long long xmaxc, long long Mc, long long *xMc, long long *out)
{
    long long xMp[13];
    long long expon, mant;

    xmaxc_to_exp_mant(xmaxc, &expon, &mant);
    APCM_inverse_quantization(xMc, mant, expon, xMp);
    RPE_grid_positioning(Mc, xMp, out);
}
#endif

/* Quantizes the 13 pulses of a sub-block: finds the block maximum, codes it, and scales the pulses to 3 bits. */
void APCM_quantization(long long *xM, long long *xMc, long long *mant_out, long long *expon_out, long long *xmaxc_out)
{
    long long exp, mant, temp, temp1, temp2, xmax, xmaxc;
    long long *p;
    long long exponent;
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
    for (i = 0; i <= 5; i++) {
        itest |= (temp <= 0);
        temp = temp >> 1;
        if (itest == 0)
            exp++;
    }
    temp = exp + 5;
    xmaxc = (xmax >> (int)temp) + (exp << 3);
    xmaxc = xmaxc >= 0x7FFF ? 0x7FFF : (xmaxc < -0x8000 ? -0x8000 : xmaxc);
    xmaxc_to_exp_mant(xmaxc, &exp, &mant);
    exponent = exp;
    temp1 = 6 - exponent;
    temp2 = gsm_NRFAC[(int)mant];
    for (i = 0; i < 13; i++) {
        temp = xM[i] << (int)temp1;
        temp = __muldi3(temp, temp2) >> 27;
        xMc[i] = temp + 4;
    }
    *mant_out = mant;
    *expon_out = exponent;
    *xmaxc_out = xmaxc;
}

#define GRID_TERM(i)                       \
    {                                      \
        temp = x[i] >> 2;                  \
        L_result += __muldi3(temp, temp);  \
    }

/* Picks the RPE grid (0..3) with the most energy and extracts its samples. */
void RPE_grid_selection(long long *x, long long *xM, long long *Mc_out)
{
    long long Mc, L_common_0_3, temp, EM, L_result;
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
    if (L_result > EM) {
        Mc = 3;
        EM = L_result;
    }

    for (i = 0; i <= 12; i++)
        xM[i] = x[Mc + 3 * i];
    *Mc_out = Mc;
}

#ifdef NONMATCHING
static inline void Weighting_filter(long long *e, long long *x)
{
    long long temp;
    int k;

    e -= 5;
    for (k = 40; k--; e++) {
        temp = -(e[0] << 7) - (e[1] << 8) + (e[3] << 11) + 4096 + (e[4] << 12) + (e[4] << 10) + (e[5] << 13) +
               (e[6] << 12) + (e[6] << 10) + (e[7] << 11) - (e[9] << 8) - (e[10] << 7);
        temp >>= 13;
        *x++ = temp >= 0x7FFF ? 0x7FFF : (temp < -0x8000 ? -0x8000 : temp);
    }
}

/* RPE encoding of one sub-frame: weights the residual, picks the grid, quantizes and reconstructs the excitation. */
void Gsm_RPE_Encoding(long long *e, long long *xmaxc, long long *Mc, long long *xMc)
{
    long long x[40], xM[13], xMp[13];
    long long mant, expon;

    Weighting_filter(e, x);
    RPE_grid_selection(x, xM, Mc);
    APCM_quantization(xM, xMc, &mant, &expon, xmaxc);
    APCM_inverse_quantization(xMc, mant, expon, xMp);
    RPE_grid_positioning(*Mc, xMp, e);
}
#endif
