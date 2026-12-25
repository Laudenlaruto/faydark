/* main/Decoding_of_the_coded_Log_Area_Ratios: LG codec library (GSM 06.10 short-term filter, 64-bit words). */

#ifdef NONMATCHING
/* NONMATCHING 147/197 aligned, same size: only the temporary registers of the multiply-by-constant shifts differ
   (retail keeps the operand in v1 and builds in a0/v0). */
/* libgsm's saturation to 16 bits. */
#define GSM_SAT(v) ((v) >= 32767 ? 32767 : (v) <= -32768 ? -32768 : (v))
/* One coefficient: GSM 06.10's inverse quantisation, (LARc + MIC) * INVA with offset B, doubled. */
#define STEP(B, MIC, INVA)                        \
    {                                             \
        long long temp1;                          \
        temp1 = (*LARc++ + (MIC)) << 10;          \
        temp1 -= (B) << 1;                        \
        temp1 = (temp1 * (INVA)) >> 15;           \
        *LARpp++ = GSM_SAT(temp1 << 1);           \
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

/* The filter state: the decoded LARpp of this frame and the previous one, and which of the two is current. */
typedef struct {
    unsigned char pad[0x8D8];
    long long u[8];        /* 0x8D8, analysis lattice state */
    long long LARpp[2][8]; /* 0x918 */
    long long j;           /* 0x998 */
} GsmState;

#define GSM_ABS(x) ((x) < 0 ? -(x) : (x))
/* libgsm's LARp to rp, for a non-negative value. */
#define GSM_RP(v) ((v) < 11059 ? (v) * 2 : (v) < 20070 ? (v) + 11059 : ((v) >> 2) + 26112)
/* The same, over the eight coefficients of a segment. */
#define LARP_TO_RP_ALL(buf)                 \
    {                                       \
        int i;                              \
        long long *p = buf;                 \
        for (i = 7; i >= 0; i--, p++) {     \
            long long x = *p;               \
            if (x < 0) {                    \
                x = GSM_ABS(x);             \
                *p = -GSM_RP(x);            \
            } else {                        \
                *p = GSM_RP(x);             \
            }                               \
        }                                   \
    }

extern void Short_term_analysis_filtering(GsmState *st, long long *rp, long long n, long long *s);

/* Short-term analysis filter of one 160-sample frame with interpolated LARs. */
void Gsm_Short_Term_Analysis_Filter(GsmState *st, long long *LARc, long long *s)
{
    long long rp[8];
    long long *prev, *cur;
    long long j;

    cur = st->LARpp[(int)st->j];
    j = st->j ^ 1;
    st->j = j;
    prev = st->LARpp[(int)j];
    Decoding_of_the_coded_Log_Area_Ratios(LARc, cur);
    {
        int i;
        long long *p = prev, *q = cur, *d = rp;
        for (i = 7; i >= 0; i--) {
            long long a = *p++;
            long long b = *q++;
            *d++ = (a >> 2) + (b >> 2) + (a >> 1);
        }
    }
    LARP_TO_RP_ALL(rp)
    Short_term_analysis_filtering(st, rp, 13, s);
    {
        int i;
        long long *p = prev, *q = cur, *d = rp;
        for (i = 7; i >= 0; i--) {
            long long a = *p++;
            long long b = *q++;
            *d++ = (a >> 1) + (b >> 1);
        }
    }
    LARP_TO_RP_ALL(rp)
    Short_term_analysis_filtering(st, rp, 14, s + 13);
    {
        int i;
        long long *q = prev, *p = cur, *d = rp;
        for (i = 7; i >= 0; i--) {
            long long a = *p++;
            long long b = *q++;
            *d++ = (b >> 2) + (a >> 2) + (a >> 1);
        }
    }
    LARP_TO_RP_ALL(rp)
    Short_term_analysis_filtering(st, rp, 13, s + 27);
    {
        int i;
        long long *p = cur, *d = rp;
        for (i = 7; i >= 0; i--)
            *d++ = *p++;
    }
    LARP_TO_RP_ALL(rp)
    Short_term_analysis_filtering(st, rp, 120, s + 40);
}

extern void Short_term_synthesis_filtering(GsmState *st, long long *rp, long long n, long long *in, short *out);

/* Short-term synthesis filter of one 160-sample frame with interpolated LARs. */
void Gsm_Short_Term_Synthesis_Filter(GsmState *st, long long *LARcr, long long *in, short *out)
{
    long long rp[8];
    long long *prev, *cur;
    long long j;

    cur = st->LARpp[(int)st->j];
    j = st->j ^ 1;
    st->j = j;
    prev = st->LARpp[(int)j];
    Decoding_of_the_coded_Log_Area_Ratios(LARcr, cur);
    {
        int i;
        long long *p = prev, *q = cur, *d = rp;
        for (i = 7; i >= 0; i--) {
            long long a = *p++;
            long long b = *q++;
            *d++ = (a >> 2) + (b >> 2) + (a >> 1);
        }
    }
    LARP_TO_RP_ALL(rp)
    Short_term_synthesis_filtering(st, rp, 13, in, out);
    {
        int i;
        long long *p = prev, *q = cur, *d = rp;
        for (i = 7; i >= 0; i--) {
            long long a = *p++;
            long long b = *q++;
            *d++ = (a >> 1) + (b >> 1);
        }
    }
    LARP_TO_RP_ALL(rp)
    Short_term_synthesis_filtering(st, rp, 14, in + 13, out + 13);
    {
        int i;
        long long *q = prev, *p = cur, *d = rp;
        for (i = 7; i >= 0; i--) {
            long long a = *p++;
            long long b = *q++;
            *d++ = (b >> 2) + (a >> 2) + (a >> 1);
        }
    }
    LARP_TO_RP_ALL(rp)
    Short_term_synthesis_filtering(st, rp, 13, in + 27, out + 27);
    {
        int i;
        long long *p = cur, *d = rp;
        for (i = 7; i >= 0; i--)
            *d++ = *p++;
    }
    LARP_TO_RP_ALL(rp)
    Short_term_synthesis_filtering(st, rp, 120, in + 40, out + 40);
}

#ifdef NONMATCHING
/* NONMATCHING 72/256 aligned (size 0x294 vs 0x400): retail unrolls the eight lattice stages with the state and
   reflection coefficients copied into locals, keeps u[0] in a register (s4) and saturates the stored state with
   longer branch sequences; the frame size (192) already agrees. */
extern long long __muldi3(long long a, long long b);

/* Lattice analysis filter over n samples, state at st+0x8D8. */
void Short_term_analysis_filtering(GsmState *st, long long *rp, long long n, long long *s)
{
    long long *ust = st->u;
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
void Short_term_synthesis_filtering(GsmState *st, long long *rp, long long n, long long *in, short *out)
{
    long long *vst = (long long *)((char *)st + 0x9B0);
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
