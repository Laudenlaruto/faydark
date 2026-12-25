/* main/Autocorrelation: LG codec library (GSM 06.10 LPC analysis, 64-bit words). */

extern void Autocorrelation(long long *s, long long *L_ACF);

typedef struct {
    long long v[160];
} Frame;
extern void Reflection_coefficients(long long *L_ACF, long long *r);

extern int gsm_norm(long a);

/* Autocorrelation of one 160-sample frame, lags 0..8; the samples are scaled down first so the sums fit. */
void Autocorrelation(long long *s, long long *L_ACF)
{
    int k, i;
    long long temp, smax, scalauto;
    long long sf[160];
    long long *p;
    long long *sp = sf;

    smax = 0;
    p = s;
    for (k = 160; k--; p++) {
        temp = *p < 0 ? -*p : *p;
        if (temp > smax)
            smax = temp;
    }
    if (smax == 0)
        scalauto = 0;
    else
        scalauto = (long long)4 - gsm_norm(smax << 16);
    p = s;
    if (scalauto > 0) {
        for (k = 160; k--;)
            *sp++ = *p++ >> scalauto;
    } else {
        *(Frame *)sp = *(Frame *)s;
    }

    {
        long long sl;
        sp = sf;
        sl = *sp;
#define STEP(k) L_ACF[k] += sl * sp[-(k)]
#define NEXTI sl = *++sp

        for (k = 9; k--; L_ACF[k] = 0)
            ;
        STEP(0);
        NEXTI;
        STEP(0);
        STEP(1);
        NEXTI;
        STEP(0);
        STEP(1);
        STEP(2);
        NEXTI;
        STEP(0);
        STEP(1);
        STEP(2);
        STEP(3);
        NEXTI;
        STEP(0);
        STEP(1);
        STEP(2);
        STEP(3);
        STEP(4);
        NEXTI;
        STEP(0);
        STEP(1);
        STEP(2);
        STEP(3);
        STEP(4);
        STEP(5);
        NEXTI;
        STEP(0);
        STEP(1);
        STEP(2);
        STEP(3);
        STEP(4);
        STEP(5);
        STEP(6);
        NEXTI;
        STEP(0);
        STEP(1);
        STEP(2);
        STEP(3);
        STEP(4);
        STEP(5);
        STEP(6);
        STEP(7);
        for (i = 8; i <= 159; ++i) {
            NEXTI;
            STEP(0);
            STEP(1);
            STEP(2);
            STEP(3);
            STEP(4);
            STEP(5);
            STEP(6);
            STEP(7);
            STEP(8);
        }
        for (k = 9; k--; L_ACF[k] <<= 1)
            ;
    }
#undef STEP
#undef NEXTI
}

#ifdef NONMATCHING
/* NONMATCHING 123/147 aligned (same size): retail reloads P[1] from the stack after the __divdi3 call (the sign test
   reads memory again), ours keeps the loaded value in s4 across the call, so the registers of the whole Schur loop shift. */
/* Schur recursion: reflection coefficients from the autocorrelation (gsm_div inlined). */
void Reflection_coefficients(long long *L_ACF, long long *r)
{
    int i, m, n;
    long long temp;
    long long num;
    long long div;
    long long ACF[9];
    long long P[9];
    long long K[9];

    if (L_ACF[0] == 0) {
        for (i = 8; i--; *r++ = 0)
            ;
        return;
    }
    temp = gsm_norm(L_ACF[0]);
    for (i = 0; i <= 8; i++)
        ACF[i] = (L_ACF[i] << temp) >> 16;
    for (i = 1; i <= 7; i++)
        K[i] = ACF[i];
    for (i = 0; i <= 8; i++)
        P[i] = ACF[i];
    for (n = 1; n <= 8; n++, r++) {
        temp = P[1];
        temp = temp < 0 ? -temp : temp;
        if (P[0] < temp) {
            for (i = n; i <= 8; i++)
                *r++ = 0;
            return;
        }
        num = temp << 15;
        div = 0;
        if (num)
            div = num / P[0];
        *r = div;
        if (P[1] > 0)
            *r = -*r;
        if (n == 8)
            return;
        temp = (P[1] * *r) >> 15;
        P[0] = P[0] + temp;
        for (m = 1; m <= 8 - n; m++) {
            temp = (K[m] * *r) >> 15;
            P[m] = P[m + 1] + temp;
            temp = (P[m + 1] * *r) >> 15;
            K[m] = K[m] + temp;
        }
    }
}
#endif

#define QSTEP(A, B, MAC, MIC)                                   \
    {                                                           \
        long long temp = ((long long)(A) * *LAR) >> 15;         \
        temp += (B) + 256;                                      \
        temp >>= 9;                                             \
        temp = temp > (MAC) ? (MAC) - (MIC) : (temp < (MIC) ? 0 : temp - (MIC)); \
        *LAR++ = temp;                                          \
    }

/* Quantizes and codes the eight log area ratios in place. */
void Quantization_and_coding(long long *LAR)
{
    QSTEP(20480, 0, 31, -32);
    QSTEP(20480, 0, 31, -32);
    QSTEP(20480, 2048, 15, -16);
    QSTEP(20480, -2560, 15, -16);
    QSTEP(13964, 94, 7, -8);
    QSTEP(15360, -1792, 7, -8);
    QSTEP(8534, -341, 3, -4);
    QSTEP(9036, -1144, 3, -4);
}

/* Short-term analysis of one frame: autocorrelation, reflection coefficients, log area ratios (inlined), quantization. */
void Gsm_LPC_Analysis(long long *s, long long *LARc)
{
    long long L_ACF[9];
    long long *p;
    int i;

    Autocorrelation(s, L_ACF);
    Reflection_coefficients(L_ACF, LARc);
    p = LARc;
    for (i = 7; i >= 0; i--) {
        long long a = *p;
        a = a < 0 ? -a : a;
        if (a < 22118)
            a >>= 1;
        else if (a < 31130)
            a -= 11059;
        else {
            a -= 26112;
            a <<= 2;
        }
        *p = *p < 0 ? -a : a;
        p++;
    }
    Quantization_and_coding(LARc);
}
