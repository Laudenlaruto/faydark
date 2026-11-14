    int isEnd;                               /* 0x000 */
    int refCount;                            /* 0x004 */
    int started;                             /* 0x008 */
    mpeg_cb cb[7];                           /* 0x00C */
    void *iobuf;                             /* 0x060 */
    int u064;                                /* 0x064 */
    char pad068[0x24];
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
    char pad134[0x4];
    int field;                               /* 0x138 */
    char pad13C[0x50];
    int picCode;                             /* 0x18C */
    char pad190[0x40];
    mpeg_img *ref[3][4];                     /* 0x1D0 */
    mpeg_img img[9];                         /* 0x200 */
    char pad5A8[0x28C];
    u_int iqCmd;                             /* 0x834 */
    int gotPic;                              /* 0x838 */
    char pad83C[0x24];
    int u860;                                /* 0x860 */
    int u864;                                /* 0x864 */
    int u868;                                /* 0x868 */
    int u86C;                                /* 0x86C */
    struct sceMpeg *mp;                      /* 0x870 */
    char pad874[0x82C];
    int abort;                               /* 0x10A0 */
