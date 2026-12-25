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
__inline__ void Gsm_Preprocess(GsmPre *s, unsigned short *in, long long *out)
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

extern void Gsm_LPC_Analysis(long long *s, long long *LARc);
extern void Gsm_Short_Term_Analysis_Filter(void *st, long long *LARc, long long *s);
extern void Gsm_Long_Term_Predictor(void *st, long long *d, long long *dp, long long *res, long long *out,
                                    long long *Nc, long long *bc);
extern void Gsm_RPE_Encoding(long long *e, long long *xmaxc, long long *Mc, long long *xMc);
extern void *memset(void *p, int c, unsigned long n);

/* Gsm_Coder (100/139 aligned) and gsm_encode (285/577, 4 bytes short): ours hoists the address e + 5 out of the
 * sub-frame loop where retail recomputes it for each use, which shifts the registers that follow. */
#ifdef NONMATCHING
/* Encodes one 160-sample frame: preprocess, LPC analysis, then four 40-sample long-term and RPE sub-frames. */
__inline__ void Gsm_Coder(GsmPre *st, unsigned short *in, long long *LARc, long long *Nc, long long *bc,
                          long long *Mc, long long *xmaxc, long long *xMc)
{
    long long e[50];
    long long so[160];
    long long *dp = (long long *)((char *)st + 0x3C0);
    int i, k;

    memset(e, 0, sizeof(e));
    Gsm_Preprocess(st, in, so);
    Gsm_LPC_Analysis(so, LARc);
    Gsm_Short_Term_Analysis_Filter(st, LARc, so);
    for (k = 0; k < 4; k++, xMc += 13) {
        Gsm_Long_Term_Predictor(st, so + k * 40, dp, e + 5, dp, Nc++, bc++);
        Gsm_RPE_Encoding(e + 5, xmaxc++, Mc++, xMc);
        {
            long long *ep = e + 5;
            for (i = 0; i <= 39; i++)
                *dp++ += *ep++;
        }
    }
    *(Hist *)st = *(Hist *)((long long *)st + 160);
}

/* Encodes one frame of 160 samples into 33 bytes, after the 0xD magic nibble. */
void gsm_encode(GsmPre *st, unsigned short *source, unsigned char *c)
{
    long long LARc[8], Nc[4], Mc[4], bc[4], xmaxc[4], xmc[13 * 4];

    Gsm_Coder(st, source, LARc, Nc, bc, Mc, xmaxc, xmc);
    *c++ = ((0xD & 0xF) << 4) | ((LARc[0] >> 2) & 0xF);
    *c++ = ((LARc[0] & 0x3) << 6) | (LARc[1] & 0x3F);
    *c++ = ((LARc[2] & 0x1F) << 3) | ((LARc[3] >> 2) & 0x7);
    *c++ = ((LARc[3] & 0x3) << 6) | ((LARc[4] & 0xF) << 2) | ((LARc[5] >> 2) & 0x3);
    *c++ = ((LARc[5] & 0x3) << 6) | ((LARc[6] & 0x7) << 3) | (LARc[7] & 0x7);
    *c++ = ((Nc[0] & 0x7F) << 1) | ((bc[0] >> 1) & 0x1);
    *c++ = ((bc[0] & 0x1) << 7) | ((Mc[0] & 0x3) << 5) | ((xmaxc[0] >> 1) & 0x1F);
    *c++ = ((xmaxc[0] & 0x1) << 7) | ((xmc[0] & 0x7) << 4) | ((xmc[1] & 0x7) << 1) | ((xmc[2] >> 2) & 0x1);
    *c++ = ((xmc[2] & 0x3) << 6) | ((xmc[3] & 0x7) << 3) | (xmc[4] & 0x7);
    *c++ = ((xmc[5] & 0x7) << 5) | ((xmc[6] & 0x7) << 2) | ((xmc[7] >> 1) & 0x3);
    *c++ = ((xmc[7] & 0x1) << 7) | ((xmc[8] & 0x7) << 4) | ((xmc[9] & 0x7) << 1) | ((xmc[10] >> 2) & 0x1);
    *c++ = ((xmc[10] & 0x3) << 6) | ((xmc[11] & 0x7) << 3) | (xmc[12] & 0x7);
    *c++ = ((Nc[1] & 0x7F) << 1) | ((bc[1] >> 1) & 0x1);
    *c++ = ((bc[1] & 0x1) << 7) | ((Mc[1] & 0x3) << 5) | ((xmaxc[1] >> 1) & 0x1F);
    *c++ = ((xmaxc[1] & 0x1) << 7) | ((xmc[13] & 0x7) << 4) | ((xmc[14] & 0x7) << 1) | ((xmc[15] >> 2) & 0x1);
    *c++ = ((xmc[15] & 0x3) << 6) | ((xmc[16] & 0x7) << 3) | (xmc[17] & 0x7);
    *c++ = ((xmc[18] & 0x7) << 5) | ((xmc[19] & 0x7) << 2) | ((xmc[20] >> 1) & 0x3);
    *c++ = ((xmc[20] & 0x1) << 7) | ((xmc[21] & 0x7) << 4) | ((xmc[22] & 0x7) << 1) | ((xmc[23] >> 2) & 0x1);
    *c++ = ((xmc[23] & 0x3) << 6) | ((xmc[24] & 0x7) << 3) | (xmc[25] & 0x7);
    *c++ = ((Nc[2] & 0x7F) << 1) | ((bc[2] >> 1) & 0x1);
    *c++ = ((bc[2] & 0x1) << 7) | ((Mc[2] & 0x3) << 5) | ((xmaxc[2] >> 1) & 0x1F);
    *c++ = ((xmaxc[2] & 0x1) << 7) | ((xmc[26] & 0x7) << 4) | ((xmc[27] & 0x7) << 1) | ((xmc[28] >> 2) & 0x1);
    *c++ = ((xmc[28] & 0x3) << 6) | ((xmc[29] & 0x7) << 3) | (xmc[30] & 0x7);
    *c++ = ((xmc[31] & 0x7) << 5) | ((xmc[32] & 0x7) << 2) | ((xmc[33] >> 1) & 0x3);
    *c++ = ((xmc[33] & 0x1) << 7) | ((xmc[34] & 0x7) << 4) | ((xmc[35] & 0x7) << 1) | ((xmc[36] >> 2) & 0x1);
    *c++ = ((xmc[36] & 0x3) << 6) | ((xmc[37] & 0x7) << 3) | (xmc[38] & 0x7);
    *c++ = ((Nc[3] & 0x7F) << 1) | ((bc[3] >> 1) & 0x1);
    *c++ = ((bc[3] & 0x1) << 7) | ((Mc[3] & 0x3) << 5) | ((xmaxc[3] >> 1) & 0x1F);
    *c++ = ((xmaxc[3] & 0x1) << 7) | ((xmc[39] & 0x7) << 4) | ((xmc[40] & 0x7) << 1) | ((xmc[41] >> 2) & 0x1);
    *c++ = ((xmc[41] & 0x3) << 6) | ((xmc[42] & 0x7) << 3) | (xmc[43] & 0x7);
    *c++ = ((xmc[44] & 0x7) << 5) | ((xmc[45] & 0x7) << 2) | ((xmc[46] >> 1) & 0x3);
    *c++ = ((xmc[46] & 0x1) << 7) | ((xmc[47] & 0x7) << 4) | ((xmc[48] & 0x7) << 1) | ((xmc[49] >> 2) & 0x1);
    *c++ = ((xmc[49] & 0x3) << 6) | ((xmc[50] & 0x7) << 3) | (xmc[51] & 0x7);
}
#endif
