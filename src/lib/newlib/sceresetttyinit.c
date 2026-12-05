/* main/sceResetttyinit: Sony's newlib syscall stubs (console only, no files). */

extern int ttyinit;

/* newlib's struct stat (mips); only the fields the stub writes */
struct stat {
    char pad00[4];
    unsigned int st_mode;       /* 0x04 */
    char pad08[0x48 - 8];
    long long st_pad48;         /* 0x48 */
};

#ifdef NONMATCHING
/* retail addresses ttyinit with lui/addiu (not gp-relative): this file was built without small data (-G0) */
void sceResetttyinit(void) { ttyinit = 0; }
#endif

int close(int fd) { return -1; }

int ioctl(int fd, int cmd, int arg) { return -1; }

int lseek(int fd, int offset, int whence) { return -1; }

int isatty(int fd) { return 1; }

int fstat(int fd, struct stat *st)
{
    st->st_mode = 0x2000;       /* S_IFCHR */
    st->st_pad48 = 0;
    return 0;
}

int getpid(void) { return 1; }

extern void Exit(int code);

int kill(int sig, int code)
{
    if (sig == 1)
        Exit(code);
    return 0;
}
