/* main/gsm_decode: LG codec library. */

#ifdef NONMATCHING
typedef struct {
    long long v[40];
} Sub;

extern void Gsm_RPE_Decoding(long long xmaxc, long long Mc, long long *xMc, long long *out);
extern void Gsm_Long_Term_Synthesis_Filtering(void *st, long long lag, long long idx, long long *in,
                                              long long *out);
extern void Gsm_Short_Term_Synthesis_Filter(void *st, long long *LARcr, long long *in, short *out);

/* NONMATCHING 35/101 identical, 91 aligned (size 0x1a4 vs 0x19c, frame equal): libgsm Gsm_Decoder (four RPE decode +
   long-term synthesis sub-frames, short-term synthesis, then the de-emphasis postprocess with saturation and the 3-bit
   mask). Retail walks the sub-frame buffer with a pointer in s6 (ours indexes by j) and applies the mask as andi
   0xFFF8 where ours hoists it into a register. */
/* Decodes one frame of coded parameters into 160 output samples. */
void Gsm_Decoder(void *st, long long *LARcr, long long *Ncr, long long *bcr, long long *Mcr, long long *xmaxcr,
                 long long *xMcr, short *s)
{
    int j, k;
    long long buf[200];
    long long *erp = buf;
    long long *wt = buf + 40;
    long long *drp = (long long *)(st + 0x3C0);
    short *q;
    long long msr, t;

    for (j = 0; j < 4; j++) {
        Gsm_RPE_Decoding(*xmaxcr, *Mcr, xMcr, erp);
        Gsm_Long_Term_Synthesis_Filtering(st, *Ncr, *bcr, erp, drp);
        *(Sub *)(wt + j * 40) = *(Sub *)drp;
        xmaxcr++;
        bcr++;
        Ncr++;
        Mcr++;
        xMcr += 13;
    }
    Gsm_Short_Term_Synthesis_Filter(st, LARcr, wt, s);
    q = s;
    msr = *(long long *)(st + 0x9F8);
    for (k = 159; k != -1; k--) {
        msr = *q + ((msr * 28672) >> 15);
        t = msr << 1;
        if (t < 32767)
            *q = (unsigned short)((int)(t < -32768 ? -32768 : t) & 0xFFF8);
        else
            *q = 0x7FF8;
        q++;
    }
    *(long long *)(st + 0x9F8) = msr;
}
#endif
