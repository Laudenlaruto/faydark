/* main/gsm_encode: LG codec library. */

typedef struct {
    unsigned char pad[0x8C0];
    long long a;
    long long b;
    int c;
} GsmPre;

typedef struct {
    long long v[120];
} Hist;

extern long long __muldi3(long long a, long long b);

/* High-pass filters 160 input samples (offset removal), writing the 64-bit results. */
void Gsm_Preprocess(GsmPre *s, unsigned short *in, long long *out)
{
    long long prev = s->a;
    long long acc = s->b;
    long long phase = s->c;
    long long cur;
    int i;
    for (i = 0x9F; i != -1; i--) {
        long long d;
        long long r;
        cur = ((int)(*in++ << 16) >> 19) * 4;
        d = cur - prev;
        prev = cur;
        acc += d << 15;
        r = __muldi3(phase, -0x7000) >> 15;
        phase = (acc + 0x4000) >> 15;
        *out++ = phase + r;
    }
    s->a = cur;
    s->b = acc;
    s->c = (int)phase;
}

#ifdef NONMATCHING
/* NONMATCHING 7/139 identical, 57 aligned (size 0x21c vs 0x234, frame equal): libgsm Gsm_Coder with Gsm_Preprocess
   inlined and the 120-word history shift as a Hist struct copy (4-way unrolled, as in retail). Retail keeps xMc in fp
   and only Nc/bc/Mc/xmaxc in the frame (0x694..0x6A0), recomputes sp+0x28 for e+5 and holds st/dp/d/k in s4/s1/s2/s0;
   ours spills xMc too and allocates the saved registers in a different order. */
extern void Gsm_LPC_Analysis(long long *s, long long *LARc);
extern void Gsm_Short_Term_Analysis_Filter(void *st, long long *LARc, long long *s);
extern void Gsm_Long_Term_Predictor(void *st, long long *d, long long *dp, long long *res, long long *out,
                                    long long *Nc, long long *bc);
extern void Gsm_RPE_Encoding(long long *e, long long *xmaxc, long long *Mc, long long *xMc);
extern void *memset(void *p, int c, unsigned long n);

/* Encodes one 160-sample frame: preprocess, LPC analysis, then four 40-sample long-term and RPE sub-frames. */
void Gsm_Coder(GsmPre *st, unsigned short *in, long long *LARc, long long *Nc, long long *bc, long long *Mc,
               long long *xmaxc, long long *xMc)
{
    long long e[50];
    long long so[160];
    long long *dp = (long long *)((char *)st + 0x3C0);
    long long *d = so;
    long long *dst = so;
    long long *src, *dpp;
    long long prev, acc, phase, cur, dd, r;
    int i, k;

    memset(e, 0, sizeof(e));
    prev = st->a;
    acc = st->b;
    phase = st->c;
    for (i = 0x9F; i != -1; i--) {
        cur = ((int)(*in++ << 16) >> 19) * 4;
        dd = cur - prev;
        prev = cur;
        acc += dd << 15;
        r = __muldi3(phase, -0x7000) >> 15;
        phase = (acc + 0x4000) >> 15;
        *dst++ = phase + r;
    }
    st->a = cur;
    st->b = acc;
    st->c = (int)phase;
    Gsm_LPC_Analysis(so, LARc);
    Gsm_Short_Term_Analysis_Filter(st, LARc, so);
    for (k = 0; k < 4; k++) {
        Gsm_Long_Term_Predictor(st, d, dp, e + 5, dp, Nc, bc);
        Nc += 1;
        bc += 1;
        Gsm_RPE_Encoding(e + 5, xmaxc, Mc, xMc);
        Mc += 1;
        xmaxc += 1;
        src = e + 5;
        dpp = dp;
        for (i = 39; i >= 0; i--)
            *dpp++ += *src++;
        d += 40;
        xMc += 13;
    }
    *(Hist *)st = *(Hist *)((long long *)st + 160);
}
#endif
