    int isEnd;                               /* 0x000 */
    int refCount;                            /* 0x004 */
    int started;                             /* 0x008 */
    mpeg_cb cb[7];                           /* 0x00C */
    void *strCb;                             /* 0x060: the wanted streams of a program stream */
    int strCount;                            /* 0x064 */
    u_int dmaEnv[9];                         /* 0x068: what sceIpuStopDMA saved */
    int ptsGapSet;                           /* 0x08C */
    long ptsGap;                             /* 0x090 */
    int u098;                                /* 0x098 */
    char pad09C[0x4];
    long u0A0;                               /* 0x0A0 */
    int u0A8;                                /* 0x0A8 */
    int modeI;                               /* 0x0AC */
    int modeP;                               /* 0x0B0 */
    int modeB;                               /* 0x0B4 */
    int cntI;                                /* 0x0B8 */
    int cntP;                                /* 0x0BC */
    int cntB;                                /* 0x0C0 */
    int frameBase;                           /* 0x0C4 */
    int rgb;                                 /* 0x0C8 */
    int centerOff[6];                        /* 0x0CC */
    int dispWidth;                           /* 0x0E4 */
    int dispHeight;                          /* 0x0E8 */
    int picStruct;                           /* 0x0EC */
    void *outbuf;                            /* 0x0F0 */
    int outx;                                /* 0x0F4 */
    int outy;                                /* 0x0F8 */
    int mbcount;                             /* 0x0FC */
    int brokenLink;                          /* 0x100 */
    char pad104[0x4];
    long ptm;                                /* 0x108 */
    int ptmSet;                              /* 0x110 */
    int u114;                                /* 0x114 */
    int u118;                                /* 0x118 */
    int u11C;                                /* 0x11C */
    mpeg_alalc heap;                         /* 0x120 */
    int frameNo;                             /* 0x130 */
    int mbError;                             /* 0x134 */
    int field;                               /* 0x138 */
    int hsize;                               /* 0x13C */
    int vsize;                               /* 0x140 */
    int mbWidth;                             /* 0x144 */
    int mbHeight;                            /* 0x148 */
    int bitRate;                             /* 0x14C */
    int vbvSize;                             /* 0x150 */
    int progSeq;                             /* 0x154 */
    int chromaFormat;                        /* 0x158 */
    int matrixCoeff;                         /* 0x15C */
    int dispHsize;                           /* 0x160 */
    int dispVsize;                           /* 0x164 */
    int picType;                             /* 0x168 */
    int fullPelF;                            /* 0x16C */
    int fcodeF;                              /* 0x170 */
    int fullPelB;                            /* 0x174 */
    int fcodeB;                              /* 0x178 */
    int fcode[2][2];                         /* 0x17C */
    int picCode;                             /* 0x18C */
    int topFirst;                            /* 0x190 */
    int framePredDct;                        /* 0x194 */
    int concealMv;                           /* 0x198 */
    int repeatFirst;                         /* 0x19C */
    int progFrame;                           /* 0x1A0 */
    int centerH[3];                          /* 0x1A4 */
    int centerV[3];                          /* 0x1B0 */
    int closedGop;                           /* 0x1BC */
    int brokenGop;                           /* 0x1C0 */
    int tempRef;                             /* 0x1C4 */
    int u1C8;                                /* 0x1C8 */
    int quantScale;                          /* 0x1CC */
    mpeg_img *ref[3][4];                     /* 0x1D0 */
    mpeg_img img[9];                         /* 0x200 */
    struct {
        u_char *spr;                         /* where the reference pictures' blocks go */
        u_char *sprOut;
        u_char *src[4];                      /* 0x008: the block column of a reference, and the one beside it */
        u_char *src2[4];                     /* 0x018 */
        void (*lumaFunc[4])(mpeg_block *);       /* 0x028 */
        void (*chromaFunc[4])(mpeg_block *);     /* 0x038 */
        mpeg_block luma[4];                  /* 0x048 */
        mpeg_block chroma[4];                /* 0x0B8 */
        u_char *dest;                        /* 0x128 */
        int count;                           /* 0x12C */
        int intra;                           /* 0x130 */
        int coded;                           /* 0x134 */
        int predicted;                       /* 0x138 */
        int skipped;                         /* 0x13C */
    } mc[2];                                 /* 0x5A8 */
    int mcNo;                                /* 0x828 */
    int u82C;                                /* 0x82C */
    int dirty;                               /* 0x830 */
    u_char *sprPred;                         /* 0x834 */
    int gotPic;                              /* 0x838 */
    int pad83C;                              /* 0x83C */
    long nextPts;                            /* 0x840 */
    long nextDts;                            /* 0x848 */
    u_int bitBuf;                            /* 0x850 */
    int bitLeft;                             /* 0x854 */
    int loadIntraQM;                         /* 0x858 */
    int loadInterQM;                         /* 0x85C */
    int u860;                                /* 0x860 */
    int u864;                                /* 0x864 */
    int u868;                                /* 0x868 */
    int u86C;                                /* 0x86C */
    struct sceMpeg *mp;                      /* 0x870 */
    char pad874[0xC];
    u_char sendTag[0x820];                   /* 0x880 */
    int abort;                               /* 0x10A0 */
