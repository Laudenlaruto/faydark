/* main/Calculation_of_the_LTP_parameters: LG codec library. */

typedef struct {
    long long v[120];
} Hist;

typedef struct {
    unsigned char pad[0x9A8];
    long long lag;
} LtpState;

extern long long gsm_QLB[];
extern long long __muldi3(long long a, long long b);
extern void Calculation_of_the_LTP_parameters(int a, int b, long long *c, long long *d);
extern void Cut_Calculation_of_the_LTP_parameters(int a, int b, long long *c, long long *d);

/* Subtracts the long-term prediction (gain picked by `mode`) from the input, keeping the prediction. */
void Long_term_analysis_filtering(long long mode, long long offset, long long *base, long long *in, long long *out,
                                  long long *res)
{
    long long *src = base - (int)offset;
    int i;
    switch (mode) {
    case 0:
        for (i = 39; i != -1; i--) {
            long long y = (*src++ * 0xCCD) >> 15;
            *out++ = y;
            *res++ = *in++ - y;
        }
        break;
    case 1:
        for (i = 39; i != -1; i--) {
            long long y = (*src++ * 0x2CCD) >> 15;
            *out++ = y;
            *res++ = *in++ - y;
        }
        break;
    case 2:
        for (i = 39; i != -1; i--) {
            long long y = (*src++ * 0x5333) >> 15;
            *out++ = y;
            *res++ = *in++ - y;
        }
        break;
    case 3:
        for (i = 39; i != -1; i--) {
            long long y = (*src++ * 0x7FFF) >> 15;
            *out++ = y;
            *res++ = *in++ - y;
        }
        break;
    }
}

#ifdef NONMATCHING
/* NONMATCHING 98/137 aligned (same size 0x224): the second half (lag search, power, gain table) is identical; in the
   first loop retail keeps dmax in a0, the pointer in a1 and a separate 64-bit index in a2 beside the int counter s1,
   and the power loop swaps s0/s1 (pointer vs counter). */
extern long long gsm_norm(long long a);
extern long long gsm_DLB[];

/* Long-term parameters (lag and gain index) of one subframe; correlates only the loudest sample against the history. */
void Cut_Calculation_of_the_LTP_parameters(int dArg, int dpArg, long long *bc, long long *Nc)
{
    long long *d = (long long *)dArg;
    long long *dp = (long long *)dpArg;
    long long dmax, temp, k, scal, wt, lambda, nc, L_max, L_power, R, S, b;
    int i, sh;
    long long *p;

    dmax = 0;
    k = 0;
    for (i = 0; i < 40; i++) {
        temp = d[i];
        temp = temp < 0 ? -temp : temp;
        if (temp > dmax) {
            dmax = temp;
            k = i;
        }
    }
    temp = 0;
    if (dmax != 0)
        temp = gsm_norm(dmax << 16);
    scal = 0;
    if (temp < 7)
        scal = 6 - temp;
    wt = d[(int)k] >> scal;
    L_max = 0;
    nc = 40;
    for (lambda = 40; lambda <= 120; lambda++) {
        temp = __muldi3(wt, dp[(int)k - (int)lambda]);
        if (temp > L_max) {
            L_max = temp;
            nc = lambda;
        }
    }
    *Nc = nc;
    L_max = (L_max << 1) >> (int)(6 - scal);
    L_power = 0;
    p = dp - (int)nc;
    for (i = 39; i >= 0; i--) {
        temp = *p++ >> 3;
        L_power += __muldi3(temp, temp);
    }
    L_power <<= 1;
    if (L_max <= 0) {
        *bc = 0;
        return;
    }
    if (L_max >= L_power) {
        *bc = 3;
        return;
    }
    sh = gsm_norm(L_power);
    R = (L_max << sh) >> 16;
    S = (L_power << sh) >> 16;
    for (b = 0; b <= 2; b++) {
        if ((__muldi3(S, gsm_DLB[(int)b]) >> 15) >= R)
            break;
    }
    *bc = b;
}
#endif

void Gsm_Long_Term_Predictor(void *st, int a1, int a2, int a3, int a4, long long *a5, long long *a6)
{
    if (*(long long *)((char *)st + 0x9A0) != 0)
        Cut_Calculation_of_the_LTP_parameters(a1, a2, a6, a5);
    else
        Calculation_of_the_LTP_parameters(a1, a2, a6, a5);
    Long_term_analysis_filtering(*a6, *a5, (long long *)a2, (long long *)a1, (long long *)a4, (long long *)a3);
}

void Gsm_Long_Term_Synthesis_Filtering(LtpState *st, long long lag, long long idx, long long *in, long long *out)
{
    long long coef;
    long long *p;
    int i;
    if (lag < 40 || lag > 120)
        lag = st->lag;
    st->lag = lag;
    coef = gsm_QLB[(int)idx];
    p = out;
    i = 40;
    while (i--) {
        *p = *in++ + (__muldi3(coef, p[-(int)lag]) >> 15);
        p++;
    }
    *(Hist *)(out - 120) = *(Hist *)(out - 80);
}
