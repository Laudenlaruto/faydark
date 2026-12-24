/* main/Copy: Sony SDK (libkernel) program loading and exit wrappers. */

extern char *_kExecArg;                     /* argument area in kernel memory */
extern unsigned int SysEntry_004451F8[2];
extern char D_0047B920[];

extern int strlen(const char *s);
extern void setup_002DDB00(unsigned int num, unsigned int handler);
extern int Copy_002DDAC0(void *dst, const void *src, int size);
extern void InitTLB(void);
extern void _Exit(int code);
extern void _LoadExecPS2(const char *name, int argc, char *argv);
extern int _ExecPS2(void *entry, void *gp, int argc, char *argv);
extern void _ExecOSD(int argc, char *argv);

void TerminateLibrary(void) { InitTLB(); }

int kCopy_002DDAD0(char *dst, const char *src, unsigned int size)
{
    unsigned int i;

    for (i = 0; i < size; i++)
        *dst++ = *src++;
    return 0;
}

/* Copies the program name and arguments into the kernel argument area: the pointer
   table first, the strings from offset 0x40. */
char *SetArg(const char *name, int argc, char **argv)
{
    char *table = _kExecArg;
    char *strings = table + 0x40;
    char *top = strings;
    int len;
    int i;

    setup_002DDB00(SysEntry_004451F8[0], SysEntry_004451F8[1]);
    if (argc > 15)
        argc = 15;
    Copy_002DDAC0(table, &strings, 4);
    table += 4;
    len = strlen(name) + 1;
    Copy_002DDAC0(strings, name, len);
    strings += len;
    for (i = 0; i < argc; i++) {
        Copy_002DDAC0(table, &strings, 4);
        table += 4;
        len = strlen(argv[i]) + 1;
        Copy_002DDAC0(strings, argv[i], len);
        strings += len;
    }
    return top;
}

int ExecPS2(void *entry, void *gp, int argc, char **argv)
{
    SetArg(D_0047B920, argc, argv);
    TerminateLibrary();
    return _ExecPS2(entry, gp, argc, _kExecArg + 4);
}

void LoadExecPS2(const char *name, int argc, char **argv)
{
    char *args = SetArg(name, argc, argv);

    TerminateLibrary();
    _LoadExecPS2(args, argc, _kExecArg + 4);
}

void Exit(int code)
{
    TerminateLibrary();
    _Exit(code);
}

void ExecOSD(int argc, char **argv)
{
    SetArg(D_0047B920, argc, argv);
    TerminateLibrary();
    _ExecOSD(argc, _kExecArg + 4);
}
