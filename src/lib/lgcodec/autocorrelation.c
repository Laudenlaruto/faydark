/* main/Autocorrelation: LG codec library (GSM 06.10 LPC analysis, 64-bit words). */

extern void Autocorrelation(short *s, long long *L_ACF);
extern void Reflection_coefficients(long long *L_ACF, long long *r);

extern int gsm_norm(long a);

#ifdef NONMATCHING
/* NONMATCHING 0/362 identical, 16 aligned (size 0x1bc vs 0x5bc): libgsm Autocorrelation, 64-bit words: finds the peak, scales the 160 samples down so the sums fit,
   then accumulates the nine lags and doubles them. Retail unrolls the first nine samples and copies the unscaled case
   with a 32-byte loop; this draft keeps the plain loops. */
/* Autocorrelation of one 160-sample frame, lags 0..8. */
void Autocorrelation(short *s, long long *L_ACF)
{
    int k, i;
    long long smax = 0, t, scal;
    long long sf[160];

    for (k = 0; k < 160; k++) {
        t = s[k];
        t = t < 0 ? -t : t;
        if (t > smax)
            smax = t;
    }
    scal = 0;
    if (smax != 0)
        scal = 4 - gsm_norm(smax << 16);
    if (scal > 0) {
        for (k = 0; k < 160; k++)
            sf[k] = s[k] >> scal;
    } else {
        for (k = 0; k < 160; k++)
            sf[k] = s[k];
    }
    for (k = 0; k <= 8; k++)
        L_ACF[k] = 0;
    for (i = 0; i < 160; i++) {
        for (k = 0; k <= 8 && k <= i; k++)
            L_ACF[k] += sf[i] * sf[i - k];
    }
    for (k = 8; k >= 0; k--)
        L_ACF[k] <<= 1;
}
#endif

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
void Gsm_LPC_Analysis(short *s, long long *LARc)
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
