/* main/Decoding_of_the_coded_Log_Area_Ratios: LG codec library (GSM 06.10 short-term filter, 64-bit words). */

#ifdef NONMATCHING
/* NONMATCHING 107/197 identical (size 0x324 vs 0x314): structure and clamp shape follow retail, but the operand order
   of the multiply-by-constant shifts and the temp registers (a0/v0/v1) differ, and the first two steps in retail
   fold the MIC constant differently. */
#define STEP(B, MIC, INVA)                                                  \
    {                                                                       \
        long long temp = ((*LARc++ + (MIC)) << 10) - ((B) << 1);            \
        temp = (temp * (INVA)) >> 15;                                       \
        temp = temp << 1;                                                   \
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

#ifdef NONMATCHING
/* NONMATCHING draft: LAR interpolation per libgsm (3/4,1/2,1/4 blends over 13/14/13 samples, then copy for the rest) followed by
   the LAR to reflection-coefficient transform, filtered by Short_term_analysis_filtering.
   48/239 aligned (size 0x32c vs 0x3bc): retail's transform loops keep the value in v1 with the abs/sign branches
   laid out differently, and the interpolation loops use a separate pointer per table. */
extern void Short_term_analysis_filtering(char *st, long long *rp, long long n, long long *s);

#define LARP_TO_RP(rp)                                  \
    {                                                   \
        long long t = *(rp);                            \
        long long a = t < 0 ? -t : t;                   \
        if (a < 11059)                                  \
            a = a << 1;                                 \
        else if (a < 20070)                             \
            a = a + 11059;                              \
        else                                            \
            a = (a >> 2) + 26112;                       \
        *(rp) = t < 0 ? -a : a;                         \
    }

/* Short-term analysis filter of one 160-sample frame with interpolated LARs. */
void Gsm_Short_Term_Analysis_Filter(char *st, long long *LARc, long long *s)
{
    long long *cur, *prev, *tmp;
    long long rp[8];
    long long idx;
    int i;

    cur = (long long *)(st + 0x918 + (*(int *)(st + 0x998)) * 64);
    idx = *(long long *)(st + 0x998) ^ 1;
    prev = (long long *)(st + 0x918 + (int)idx * 64);
    *(long long *)(st + 0x998) = idx;
    Decoding_of_the_coded_Log_Area_Ratios(LARc, cur);
    for (i = 0; i < 8; i++)
        rp[i] = (prev[i] >> 2) + (cur[i] >> 2) + (prev[i] >> 1);
    for (i = 0; i < 8; i++)
        LARP_TO_RP(&rp[i]);
    Short_term_analysis_filtering(st, rp, 13, s);
    for (i = 0; i < 8; i++)
        rp[i] = (prev[i] >> 1) + (cur[i] >> 1);
    for (i = 0; i < 8; i++)
        LARP_TO_RP(&rp[i]);
    Short_term_analysis_filtering(st, rp, 14, s + 13);
    for (i = 0; i < 8; i++)
        rp[i] = (prev[i] >> 2) + (cur[i] >> 2) + (cur[i] >> 1);
    for (i = 0; i < 8; i++)
        LARP_TO_RP(&rp[i]);
    Short_term_analysis_filtering(st, rp, 13, s + 27);
    for (i = 0; i < 8; i++)
        rp[i] = cur[i];
    for (i = 0; i < 8; i++)
        LARP_TO_RP(&rp[i]);
    Short_term_analysis_filtering(st, rp, 120, s + 40);
}
#endif

#ifdef NONMATCHING
/* NONMATCHING draft: same interpolation and transform as the analysis filter, then Short_term_synthesis_filtering into 16-bit output.
   41/247 aligned (size 0x33c vs 0x3dc): same layout differences as the analysis filter (transform branches, pointer use). */
extern void Short_term_synthesis_filtering(char *st, long long *rp, long long n, long long *in, short *out);

/* Short-term synthesis filter of one 160-sample frame with interpolated LARs. */
void Gsm_Short_Term_Synthesis_Filter(char *st, long long *LARcr, long long *in, short *out)
{
    long long *cur, *prev;
    long long rp[8];
    long long idx;
    int i;

    cur = (long long *)(st + 0x918 + (*(int *)(st + 0x998)) * 64);
    idx = *(long long *)(st + 0x998) ^ 1;
    prev = (long long *)(st + 0x918 + (int)idx * 64);
    *(long long *)(st + 0x998) = idx;
    Decoding_of_the_coded_Log_Area_Ratios(LARcr, cur);
    for (i = 0; i < 8; i++)
        rp[i] = (prev[i] >> 2) + (cur[i] >> 2) + (prev[i] >> 1);
    for (i = 0; i < 8; i++)
        LARP_TO_RP(&rp[i]);
    Short_term_synthesis_filtering(st, rp, 13, in, out);
    for (i = 0; i < 8; i++)
        rp[i] = (prev[i] >> 1) + (cur[i] >> 1);
    for (i = 0; i < 8; i++)
        LARP_TO_RP(&rp[i]);
    Short_term_synthesis_filtering(st, rp, 14, in + 13, out + 13);
    for (i = 0; i < 8; i++)
        rp[i] = (prev[i] >> 2) + (cur[i] >> 2) + (cur[i] >> 1);
    for (i = 0; i < 8; i++)
        LARP_TO_RP(&rp[i]);
    Short_term_synthesis_filtering(st, rp, 13, in + 27, out + 27);
    for (i = 0; i < 8; i++)
        rp[i] = cur[i];
    for (i = 0; i < 8; i++)
        LARP_TO_RP(&rp[i]);
    Short_term_synthesis_filtering(st, rp, 120, in + 40, out + 40);
}
#endif

#ifdef NONMATCHING
/* NONMATCHING 72/256 aligned (size 0x294 vs 0x400): retail unrolls the eight lattice stages with the state and
   reflection coefficients copied into locals, keeps u[0] in a register (s4) and saturates the stored state with
   longer branch sequences; the frame size (192) already agrees. */
extern long long __muldi3(long long a, long long b);

/* Lattice analysis filter over n samples, state at st+0x8D8. */
void Short_term_analysis_filtering(char *st, long long *rp, long long n, long long *s)
{
    long long *ust = (long long *)(st + 0x8D8);
    long long u[8], r[8];
    long long di, sav, ui;
    int i;

    for (i = 0; i < 8; i++) {
        u[i] = ust[i];
        r[i] = rp[i];
    }
    while (n--) {
        di = *s;
        sav = di;
#define LATTICE(i)                                \
    {                                             \
        ui = u[i];                                \
        u[i] = sav;                               \
        sav = ui + (__muldi3(r[i], di) >> 15);    \
        di = di + (__muldi3(r[i], ui) >> 15);     \
    }
        LATTICE(0);
        LATTICE(1);
        LATTICE(2);
        LATTICE(3);
        LATTICE(4);
        LATTICE(5);
        LATTICE(6);
        LATTICE(7);
        if (di > 0x7FFF)
            di = 0x7FFF;
        else if (di < -0x8000)
            di = -0x8000;
        *s++ = di;
    }
    for (i = 0; i < 8; i++) {
        long long v = u[i];
        if (v > 0x7FFF)
            v = 0x7FFF;
        else if (v < -0x8000)
            v = -0x8000;
        ust[i] = v;
    }
}
#endif

#ifdef NONMATCHING
/* NONMATCHING 41/248 aligned (size 0x2a0 vs 0x3e0, frame 192 vs 176): lattice synthesis filter with the eight stages
   unrolled, state at st+0x9B0, one saturated 16-bit output per input sample. Retail keeps v[0..6] in s2-fp and
   spills the pointers and counter to the stack. */
#define SYNTH(i)                                       \
    {                                                  \
        sri = sri - (__muldi3(r[i], v[i]) >> 15);      \
        v[(i) + 1] = v[i] + (__muldi3(r[i], sri) >> 15); \
    }

/* Lattice synthesis filter over n samples. */
void Short_term_synthesis_filtering(char *st, long long *rp, long long n, long long *in, short *out)
{
    long long *vst = (long long *)(st + 0x9B0);
    long long v[9], r[8];
    long long sri;
    int i;

    for (i = 0; i < 8; i++) {
        v[i] = vst[i];
        r[i] = rp[i];
    }
    while (n--) {
        sri = *in++;
        SYNTH(7);
        SYNTH(6);
        SYNTH(5);
        SYNTH(4);
        SYNTH(3);
        SYNTH(2);
        SYNTH(1);
        SYNTH(0);
        if (sri > 0x7FFF)
            sri = 0x7FFF;
        else if (sri < -0x8000)
            sri = -0x8000;
        *out++ = sri;
        v[0] = sri;
    }
    for (i = 0; i < 8; i++) {
        long long x = v[i];
        if (x > 0x7FFF)
            x = 0x7FFF;
        else if (x < -0x8000)
            x = -0x8000;
        vst[i] = x;
    }
}
#endif
