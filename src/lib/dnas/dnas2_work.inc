/* What the files of the DNAS2 interface share. */
typedef struct {
    int code;                   /* 0x00 */
    int sub_code;               /* 0x04 */
    int progress;               /* 0x08 */
    int f0C;                    /* 0x0C: GetStatus leaves the caller's */
} sceDNAS2Status;

typedef struct {                /* 0x10740 bytes: all that the library knows */
    char pad00000[0x204];
    char proxy_host[0x200];     /* 0x204 */
    int proxy;                  /* 0x404: 1 = there is one */
    unsigned short proxy_port;  /* 0x408 */
    char pad0040A[0x418 - 0x40A];
    int thread;                 /* 0x418 */
    char pad0041C[0x10684 - 0x41C];
    unsigned char f10684[3];    /* 0x10684: they go into sub_code */
    char pad10687[0x106B4 - 0x10687];
    int step;                   /* 0x106B4: the last event (_sce_dnas2_symbol15) */
    char pad106B8[0x106C0 - 0x106B8];
    int f106C0;                 /* 0x106C0: two semaphores that the calls of the interface signal */
    int f106C4;
    int lock;                   /* 0x106C8: held while the flags below change */
    int pad106CC;
    int f106D0;                 /* 0x106D0: a semaphore: `cancel` is only called by who gets it */
    int pad106D4;
    int abort_sema;             /* 0x106D8: wakes the thread that aborts */
    char pad106DC[0x106E4 - 0x106DC];
    int f106E4;                 /* 0x106E4: two counts or flags: something is under way */
    int f106E8;
    char pad106EC[0x106F4 - 0x106EC];
    int aborting;               /* 0x106F4 */
    int f106F8;                 /* 0x106F8: set by the thread that aborts */
    int pad106FC;
    sceDNAS2Status status;      /* 0x10700 */
    char pad10710[0x10728 - 0x10710];
    int (*cancel)(void);        /* 0x10728 */
} dnas2_work;

struct ThreadStatus {
    int status;
    int rest[11];
};

extern dnas2_work _sce_dnas2_symbol110;
extern int D_0122B46C;          /* the library is initialised */
#define work _sce_dnas2_symbol110
#define initialised D_0122B46C

extern int SignalSema(int id);
extern int WaitSema(int id);
extern int PollSema(int id);
extern int GetThreadId(void);
extern int ReferThreadStatus(int id, struct ThreadStatus *status);
extern int sceNetGlueThreadInit(int id);
extern char *strncpy(char *to, const char *from, unsigned int n);
extern int _sce_dnas2_symbol20(void);
extern int _sce_dnas2_symbol19(void);
extern int sceDNAS2Abort(void);
