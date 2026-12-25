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

extern void Short_term_analysis_filtering(GsmState *st, long long *rp, int n, long long *s);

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

extern void Short_term_synthesis_filtering(GsmState *st, long long *rp, int n, long long *in, short *out);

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
/* NONMATCHING: Short_term_analysis_filtering 165/256 aligned (size equal 0x400): retail keeps rp[6] in fp and walks a
   second sample pointer, ours keeps u[1] in a register. Short_term_synthesis_filtering 174/250 aligned (size 0x3e8
   vs 0x3e0): the sample loop matches; in the final state saturation the two temporaries are swapped (a1/v1) and the
   last two stores take one extra move. The eight lattice stages are eight scalar locals each, as in retail. */
extern long long __muldi3(long long a, long long b);

static inline long long gsm_saturate(long long x)
{
    x = x >= 0x7FFF ? 0x7FFF : (x < -0x8000 ? -0x8000 : x);
    return x;
}

#define STAGE(u, r)                          \
    ui = u;                                  \
    u = sav;                                 \
    sav = ui + (__muldi3(r, di) >> 15);      \
    di += __muldi3(r, ui) >> 15

/* Lattice analysis filter over n samples, state at st+0x8D8. */
void Short_term_analysis_filtering(GsmState *st, long long *rp, int n, long long *s)
{
    long long *ust = st->u;
    long long u0 = ust[0];
    long long u1 = ust[1];
    long long u2 = ust[2];
    long long u3 = ust[3];
    long long u4 = ust[4];
    long long u5 = ust[5];
    long long u6 = ust[6];
    long long u7 = ust[7];
    long long r0 = rp[0];
    long long r1 = rp[1];
    long long r2 = rp[2];
    long long r3 = rp[3];
    long long r4 = rp[4];
    long long r5 = rp[5];
    long long r6 = rp[6];
    long long r7 = rp[7];
    long long di, sav, ui;

    while (n--) {
        di = sav = *s;
        STAGE(u0, r0);
        STAGE(u1, r1);
        STAGE(u2, r2);
        STAGE(u3, r3);
        STAGE(u4, r4);
        STAGE(u5, r5);
        STAGE(u6, r6);
        STAGE(u7, r7);
        *s++ = gsm_saturate(di);
    }
    ust[0] = gsm_saturate(u0);
    ust[1] = gsm_saturate(u1);
    ust[2] = gsm_saturate(u2);
    ust[3] = gsm_saturate(u3);
    ust[4] = gsm_saturate(u4);
    ust[5] = gsm_saturate(u5);
    ust[6] = gsm_saturate(u6);
    ust[7] = gsm_saturate(u7);
}

/* Lattice synthesis filter over n samples, state at st+0x9B0; one saturated 16-bit output per input sample. */
void Short_term_synthesis_filtering(GsmState *st, long long *rp, int n, long long *in, short *out)
{
    long long *vst = (long long *)((char *)st + 0x9B0);
    long long v0 = vst[0];
    long long v1 = vst[1];
    long long v2 = vst[2];
    long long v3 = vst[3];
    long long v4 = vst[4];
    long long v5 = vst[5];
    long long v6 = vst[6];
    long long v7 = vst[7];
    long long r0 = rp[0];
    long long r1 = rp[1];
    long long r2 = rp[2];
    long long r3 = rp[3];
    long long r4 = rp[4];
    long long r5 = rp[5];
    long long r6 = rp[6];
    long long r7 = rp[7];
    long long sri;

    while (n--) {
        sri = *in++;
        sri -= __muldi3(r7, v7) >> 15;
        sri -= __muldi3(r6, v6) >> 15;
        v7 = v6 + (__muldi3(r6, sri) >> 15);
        sri -= __muldi3(r5, v5) >> 15;
        v6 = v5 + (__muldi3(r5, sri) >> 15);
        sri -= __muldi3(r4, v4) >> 15;
        v5 = v4 + (__muldi3(r4, sri) >> 15);
        sri -= __muldi3(r3, v3) >> 15;
        v4 = v3 + (__muldi3(r3, sri) >> 15);
        sri -= __muldi3(r2, v2) >> 15;
        v3 = v2 + (__muldi3(r2, sri) >> 15);
        sri -= __muldi3(r1, v1) >> 15;
        v2 = v1 + (__muldi3(r1, sri) >> 15);
        sri = gsm_saturate(sri - (__muldi3(r0, v0) >> 15));
        v1 = v0 + (__muldi3(r0, sri) >> 15);
        *out++ = v0 = sri;
    }
    vst[0] = gsm_saturate(v0);
    vst[1] = gsm_saturate(v1);
    vst[2] = gsm_saturate(v2);
    vst[3] = gsm_saturate(v3);
    vst[4] = gsm_saturate(v4);
    vst[5] = gsm_saturate(v5);
    vst[6] = gsm_saturate(v6);
    vst[7] = gsm_saturate(v7);
}
#endif
