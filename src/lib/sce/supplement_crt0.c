/* main/supplement_crt0: Sony SDK startup support. */

typedef unsigned int u_int;

struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    u_int attr;
    u_int option;
};

extern int CreateSema(struct SemaParam *param);
extern int __sce_sema_id[];
extern int __sce_eh_sema_id[];  /* not gp-relative in retail */

extern void setup_002DD8D8(int number, int handler);
extern void Copy_002DD708(void *dst, void *src, int size);
extern u_int FindAddress(u_int start, u_int end, int (*what)());
extern int SysEntry_00444A20[];
extern u_int _SyscallEntry[];

int __sceKernlGetEhSemaId(void) { return __sce_eh_sema_id[0]; }

void supplement_crt0(void)
{
    struct SemaParam sema;
    struct SemaParam ehSema;

    sema.maxCount = 1;
    sema.initCount = 1;
    ehSema.maxCount = 1;
    ehSema.initCount = 1;
    __sce_sema_id[0] = CreateSema(&sema);
    __sce_eh_sema_id[0] = CreateSema(&ehSema);
}

int kCopy_002DD718(u_int *dst, u_int *src, u_int size)
{
    u_int i;

    size >>= 2;
    for (i = 0; i < size; i++)
        *dst++ = *src++;
    return 0;
}

u_int *kFindAddress(u_int *start, u_int *end, u_int target)
{
    while (*start != target && start < end)
        start++;
    return start < end ? start : 0;
}

u_int GetSystemCallEntry(int number)
{
    u_int entry;

    Copy_002DD708(&entry, *(u_int **)_SyscallEntry + number, 4);
    return entry;
}

void InitSystemCallTableAddress(void)
{
    u_int find;
    u_int copy;

    setup_002DD8D8(SysEntry_00444A20[0], SysEntry_00444A20[1]);
    setup_002DD8D8(SysEntry_00444A20[2], SysEntry_00444A20[3]);
    find = FindAddress(0x80000000, 0x80080000, (int (*)())kFindAddress);
    copy = FindAddress(0x80000000, 0x80080000, (int (*)())kCopy_002DD718);
    while (find - 0x20C != copy - 0x168) {
        if (find - 0x20C < copy - 0x168)
            find = FindAddress(find + 4, 0x80080000, (int (*)())kFindAddress);
        else
            copy = FindAddress(copy + 4, 0x80080000, (int (*)())kCopy_002DD718);
    }
    _SyscallEntry[0] = find - 0x20C;
}

#ifdef NONMATCHING
/* NONMATCHING: hand-written syscall stub (syscall 0x5A); no C form. */
void Copy(void *dst, void *src, int size)
{
}
#endif

#ifdef NONMATCHING
/* NONMATCHING: hand-written syscall stub (syscall 0x83); no C form. */
u_int FindAddress(u_int start, u_int end, int (*what)()) {
    return 0;
}
#endif

#ifdef NONMATCHING
/* NONMATCHING: hand-written syscall stub (syscall 0x74); no C form. */
void setup(int number, int handler)
{
}
#endif
