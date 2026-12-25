/* main/gsm_decode: LG codec library. */

typedef struct {
    long long v[40];
} Sub;

extern void Gsm_RPE_Decoding(long long xmaxc, long long Mc, long long *xMc, long long *out);
extern void Gsm_Long_Term_Synthesis_Filtering(void *st, long long lag, long long idx, long long *in,
                                              long long *out);
extern void Gsm_Short_Term_Synthesis_Filter(void *st, long long *LARcr, long long *in, short *out);

/* De-emphasis of the output samples, with saturation, upscaling and the 3-bit mask. */
static __inline__ void Postprocessing(void *st, short *s)
{
    int k;
    long long msr = *(long long *)((char *)st + 0x9F8);
    long long t;

    for (k = 160; k--; s++) {
        msr = *s + ((msr * 28672) >> 15);
        t = msr << 1;
        *s = (t < 32767 ? (t < -32768 ? -32768 : t) : 32767) & 0xFFF8;
    }
    *(long long *)((char *)st + 0x9F8) = msr;
}

/* Decodes one frame of coded parameters into 160 output samples. */
__inline__ void Gsm_Decoder(void *st, long long *LARcr, long long *Ncr, long long *bcr, long long *Mcr,
                            long long *xmaxcr, long long *xMcr, short *s)
{
    int j;
    long long erp[40];
    long long wt[160];
    long long *drp = (long long *)((char *)st + 0x3C0);

    for (j = 0; j < 4; j++, xmaxcr++, bcr++, Ncr++, Mcr++, xMcr += 13) {
        Gsm_RPE_Decoding(*xmaxcr, *Mcr, xMcr, erp);
        Gsm_Long_Term_Synthesis_Filtering(st, *Ncr, *bcr, erp, drp);
        *(Sub *)(wt + j * 40) = *(Sub *)drp;
    }
    Gsm_Short_Term_Synthesis_Filter(st, LARcr, wt, s);
    Postprocessing(st, s);
}

/* Unpacks a 33-byte GSM 06.10 frame and decodes it into 160 samples. */
int gsm_decode(void *st, unsigned char *c, short *target)
{
    long long LARc[8], Nc[4], Mc[4], bc[4], xmaxc[4], xmc[13 * 4];

    if (((*c >> 4) & 0x0F) != 0xD)
        return 0;

    LARc[0] = (*c++ & 0xF) << 2;
    LARc[0] |= (*c >> 6);
    LARc[1] = *c++ & 0x3F;
    LARc[2] = (*c >> 3);
    LARc[3] = (*c++ & 0x7) << 2;
    LARc[3] |= (*c >> 6);
    LARc[4] = (*c >> 2) & 0xF;
    LARc[5] = (*c++ & 0x3) << 2;
    LARc[5] |= (*c >> 6);
    LARc[6] = (*c >> 3) & 0x7;
    LARc[7] = *c++ & 0x7;
    Nc[0] = (*c >> 1);
    bc[0] = (*c++ & 0x1) << 1;
    bc[0] |= (*c >> 7);
    Mc[0] = (*c >> 5) & 0x3;
    xmaxc[0] = (*c++ & 0x1F) << 1;
    xmaxc[0] |= (*c >> 7);
    xmc[0] = (*c >> 4) & 0x7;
    xmc[1] = (*c >> 1) & 0x7;
    xmc[2] = (*c++ & 0x1) << 2;
    xmc[2] |= (*c >> 6);
    xmc[3] = (*c >> 3) & 0x7;
    xmc[4] = *c++ & 0x7;
    xmc[5] = (*c >> 5);
    xmc[6] = (*c >> 2) & 0x7;
    xmc[7] = (*c++ & 0x3) << 1;
    xmc[7] |= (*c >> 7);
    xmc[8] = (*c >> 4) & 0x7;
    xmc[9] = (*c >> 1) & 0x7;
    xmc[10] = (*c++ & 0x1) << 2;
    xmc[10] |= (*c >> 6);
    xmc[11] = (*c >> 3) & 0x7;
    xmc[12] = *c++ & 0x7;
    Nc[1] = (*c >> 1);
    bc[1] = (*c++ & 0x1) << 1;
    bc[1] |= (*c >> 7);
    Mc[1] = (*c >> 5) & 0x3;
    xmaxc[1] = (*c++ & 0x1F) << 1;
    xmaxc[1] |= (*c >> 7);
    xmc[13] = (*c >> 4) & 0x7;
    xmc[14] = (*c >> 1) & 0x7;
    xmc[15] = (*c++ & 0x1) << 2;
    xmc[15] |= (*c >> 6);
    xmc[16] = (*c >> 3) & 0x7;
    xmc[17] = *c++ & 0x7;
    xmc[18] = (*c >> 5);
    xmc[19] = (*c >> 2) & 0x7;
    xmc[20] = (*c++ & 0x3) << 1;
    xmc[20] |= (*c >> 7);
    xmc[21] = (*c >> 4) & 0x7;
    xmc[22] = (*c >> 1) & 0x7;
    xmc[23] = (*c++ & 0x1) << 2;
    xmc[23] |= (*c >> 6);
    xmc[24] = (*c >> 3) & 0x7;
    xmc[25] = *c++ & 0x7;
    Nc[2] = (*c >> 1);
    bc[2] = (*c++ & 0x1) << 1;
    bc[2] |= (*c >> 7);
    Mc[2] = (*c >> 5) & 0x3;
    xmaxc[2] = (*c++ & 0x1F) << 1;
    xmaxc[2] |= (*c >> 7);
    xmc[26] = (*c >> 4) & 0x7;
    xmc[27] = (*c >> 1) & 0x7;
    xmc[28] = (*c++ & 0x1) << 2;
    xmc[28] |= (*c >> 6);
    xmc[29] = (*c >> 3) & 0x7;
    xmc[30] = *c++ & 0x7;
    xmc[31] = (*c >> 5);
    xmc[32] = (*c >> 2) & 0x7;
    xmc[33] = (*c++ & 0x3) << 1;
    xmc[33] |= (*c >> 7);
    xmc[34] = (*c >> 4) & 0x7;
    xmc[35] = (*c >> 1) & 0x7;
    xmc[36] = (*c++ & 0x1) << 2;
    xmc[36] |= (*c >> 6);
    xmc[37] = (*c >> 3) & 0x7;
    xmc[38] = *c++ & 0x7;
    Nc[3] = (*c >> 1);
    bc[3] = (*c++ & 0x1) << 1;
    bc[3] |= (*c >> 7);
    Mc[3] = (*c >> 5) & 0x3;
    xmaxc[3] = (*c++ & 0x1F) << 1;
    xmaxc[3] |= (*c >> 7);
    xmc[39] = (*c >> 4) & 0x7;
    xmc[40] = (*c >> 1) & 0x7;
    xmc[41] = (*c++ & 0x1) << 2;
    xmc[41] |= (*c >> 6);
    xmc[42] = (*c >> 3) & 0x7;
    xmc[43] = *c++ & 0x7;
    xmc[44] = (*c >> 5);
    xmc[45] = (*c >> 2) & 0x7;
    xmc[46] = (*c++ & 0x3) << 1;
    xmc[46] |= (*c >> 7);
    xmc[47] = (*c >> 4) & 0x7;
    xmc[48] = (*c >> 1) & 0x7;
    xmc[49] = (*c++ & 0x1) << 2;
    xmc[49] |= (*c >> 6);
    xmc[50] = (*c >> 3) & 0x7;
    xmc[51] = *c++ & 0x7;

    Gsm_Decoder(st, LARc, Nc, bc, Mc, xmaxc, xmc, target);
    return 160;
}
