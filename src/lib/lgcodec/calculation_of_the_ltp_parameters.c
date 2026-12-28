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
extern void Calculation_of_the_LTP_parameters(long long *d, long long *dp, long long *bc, long long *Nc);
extern long long gsm_norm(long long a);
extern long long gsm_DLB[];
extern void Cut_Calculation_of_the_LTP_parameters(long long *a, long long *b, long long *c, long long *d);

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
/* NONMATCHING 116/137 aligned (same size 0x224): only register assignment in the first half (retail keeps temp in v1,
   dmax in a0, the loop pointer in a1; ours a0, a2, v1).
   FAKEMATCH: if (dmax) scal = 0; else scal = 0; (permuter output, not used) */

/* Long-term parameters (lag and gain index) of one subframe; correlates only the loudest sample against the history. */
void Cut_Calculation_of_the_LTP_parameters(long long *d, long long *dp, long long *bc, long long *Nc)
{
    long long dmax, temp, k, scal, wt, nc, L_max, L_power, R, S, b;
    int i, sh, lambda;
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
    p = dp - (int)nc;
    *Nc = nc;
    L_max <<= 1;
    L_max >>= (int)(6 - scal);
    L_power = 0;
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


/* Long-term parameters (lag and gain index) of one subframe: libgsm's long_term.c, with 64-bit words. */
void Calculation_of_the_LTP_parameters(long long *d, long long *dp, long long *bc_out, long long *Nc_out)
{
    int k, lambda;
    long long Nc, bc;
    long long wt[40];
    long long *p, *w;
    long long L_max, L_power;
    long long R, S, dmax, scal, temp;

#define STEP(i)                 \
    {                                \
        long long t = *p++;          \
        temp = t < 0 ? -t : t;       \
    }                                \
    if (temp > dmax)                 \
        dmax = temp
    w = wt;
    dmax = 0;
    p = d;
    for (k = 0; k <= 39; k += 8) {
        STEP(0);
        STEP(1);
        STEP(2);
        STEP(3);
        STEP(4);
        STEP(5);
        STEP(6);
        STEP(7);
    }

#undef STEP
    temp = 0;
    if (dmax != 0)
        temp = gsm_norm(dmax << 16);
    if (temp > 6)
        scal = 0;
    else
        scal = 6 - temp;

    p = d;
    for (k = 0; k <= 39; k += 8) {
        *w++ = *p++ >> scal;
        *w++ = *p++ >> scal;
        *w++ = *p++ >> scal;
        *w++ = *p++ >> scal;
        *w++ = *p++ >> scal;
        *w++ = *p++ >> scal;
        *w++ = *p++ >> scal;
        *w++ = *p++ >> scal;
    }

    L_max = 0;
    Nc = 40;
    for (lambda = 40; lambda <= 120; lambda++) {
#define STEP(k) (wt[k] * dp[(k) - lambda])
        long long L_result;

        L_result = STEP(0);
        L_result += STEP(1);
        L_result += STEP(2);
        L_result += STEP(3);
        L_result += STEP(4);
        L_result += STEP(5);
        L_result += STEP(6);
        L_result += STEP(7);
        L_result += STEP(8);
        L_result += STEP(9);
        L_result += STEP(10);
        L_result += STEP(11);
        L_result += STEP(12);
        L_result += STEP(13);
        L_result += STEP(14);
        L_result += STEP(15);
        L_result += STEP(16);
        L_result += STEP(17);
        L_result += STEP(18);
        L_result += STEP(19);
        L_result += STEP(20);
        L_result += STEP(21);
        L_result += STEP(22);
        L_result += STEP(23);
        L_result += STEP(24);
        L_result += STEP(25);
        L_result += STEP(26);
        L_result += STEP(27);
        L_result += STEP(28);
        L_result += STEP(29);
        L_result += STEP(30);
        L_result += STEP(31);
        L_result += STEP(32);
        L_result += STEP(33);
        L_result += STEP(34);
        L_result += STEP(35);
        L_result += STEP(36);
        L_result += STEP(37);
        L_result += STEP(38);
        L_result += STEP(39);
#undef STEP
        if (L_result > L_max) {
            Nc = lambda;
            L_max = L_result;
        }
    }
    *Nc_out = Nc;

    L_max <<= 1;
    L_max >>= (6 - scal);

    L_power = 0;
    for (k = 0; k <= 39; k += 4) {
        long long L_temp;

        L_temp = dp[k + 0 - Nc] >> 3;
        L_power += L_temp * L_temp;
        L_temp = dp[k + 1 - Nc] >> 3;
        L_power += L_temp * L_temp;
        L_temp = dp[k + 2 - Nc] >> 3;
        L_power += L_temp * L_temp;
        L_temp = dp[k + 3 - Nc] >> 3;
        L_power += L_temp * L_temp;
    }
    L_power <<= 1;

    if (L_max <= 0) {
        *bc_out = 0;
        return;
    }
    if (L_max >= L_power) {
        *bc_out = 3;
        return;
    }

    temp = gsm_norm(L_power);
    R = (L_max << temp) >> 16;
    S = (L_power << temp) >> 16;

    for (bc = 0; bc <= 2; bc++)
        if (R <= ((S * gsm_DLB[bc]) >> 15))
            break;
    *bc_out = bc;
}

void Gsm_Long_Term_Predictor(void *st, int a1, int a2, int a3, int a4, long long *a5, long long *a6)
{
    if (*(long long *)((char *)st + 0x9A0) != 0)
        Cut_Calculation_of_the_LTP_parameters((long long *)a1, (long long *)a2, a6, a5);
    else
        Calculation_of_the_LTP_parameters((long long *)a1, (long long *)a2, a6, a5);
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
