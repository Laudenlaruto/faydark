/* main/sceResetttyinit: Sony's newlib syscall stubs (console only, no files); Sony's compiler, see config/cflags.txt. */

extern int ttyinit[];

/* newlib's struct stat (mips); only the fields the stub writes */
struct stat {
    char pad00[4];
    unsigned int st_mode;       /* 0x04 */
    char pad08[0x48 - 8];
    long long st_pad48;         /* 0x48 */
};

/* ttyinit is an array of unknown size, so it is not small data (lui/sw, not gp-relative) */
void sceResetttyinit(void) { ttyinit[0] = 0; }

extern int sceTtyInit(void);
extern int sceTtyWrite(const char *buf, int len);
extern int sceTtyRead(char *buf, int len);
extern int *__errno(void);

int write(int fd, const char *buf, int len)
{
    if (fd == 1 || fd == 2) {
        if (ttyinit[0] == 0) {
            if (sceTtyInit() == 0)
                return -1;
            ttyinit[0] = 1;
        }
        return sceTtyWrite(buf, len);
    }
    return -1;
}

int read(int fd, char *buf, int len)
{
    if (fd == 0) {
        if (ttyinit[0] == 0) {
            if (sceTtyInit() == 0)
                return -1;
            ttyinit[0] = 1;
        }
        return sceTtyRead(buf, len);
    }
    return -1;
}

int open(const char *name, int flags)
{
    *__errno() = 5;         /* EIO */
    return -1;
}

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

int stat(const char *name, struct stat *st)
{
    *__errno() = 5;
    return -1;
}

int unlink(const char *name)
{
    *__errno() = 5;
    return -1;
}
