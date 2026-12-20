/* main/Decoding_of_the_coded_Log_Area_Ratios: LG codec library (GSM 06.10 short-term filter, 64-bit words). */

#ifdef NONMATCHING
/* NONMATCHING 107/197 identical (size 0x324 vs 0x314): structure and clamp shape follow retail, but the operand order
   of the multiply-by-constant shifts and the temp registers (a0/v0/v1) differ, and the first two steps in retail
   fold the MIC constant differently. */
#define STEP(B, MIC, INVA)                                                  \
    {                                                                       \
        long long temp = ((*LARc++ + (MIC)) << 10) - ((B) << 1);            \
        temp = (temp * (INVA)) >> 15;                                       \
        temp = temp + temp;                                                 \
        *LARpp++ = temp >= 32767 ? 32767 : (temp < -32768 ? -32768 : temp); \
    }

/* Decodes the eight coded log area ratios into interpolation-ready LARpp values. */
void Decoding_of_the_coded_Log_Area_Ratios(long long *LARc, long long *LARpp)
{
    STEP(0, -32, 13107);
    STEP(0, -32, 13107);
    STEP(2048, -16, 13107);
    STEP(-2560, -16, 13107);
    STEP(94, -8, 19223);
    STEP(-1792, -8, 17476);
    STEP(-341, -4, 31454);
    STEP(-1144, -4, 29708);
}
#endif
