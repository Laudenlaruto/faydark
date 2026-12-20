/* main/Autocorrelation: LG codec library (GSM 06.10 LPC analysis, 64-bit words). */

extern void Autocorrelation(short *s, long long *L_ACF);
extern void Reflection_coefficients(long long *L_ACF, long long *r);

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
