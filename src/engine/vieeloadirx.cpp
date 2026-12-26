// IOP module loading and movie playback helpers.

extern "C" {
int printf(const char *, ...);
int sprintf(char *, const char *, ...);
int sceSifLoadModule(const char *, int, const char *);
void *sceDmaGetChan(int);
void sceDmaSend(void *, void *);
}

class VIString {
public:
    static int snprintf(char *, int, const char *, ...);
};

#ifdef NONMATCHING
// retail loop has no short-loop nop
void VIEELoadIrx(const char *name, int arglen, const char *args)
{
    char path[0x100];
    printf("Loading module %s\n", name);
    VIString::snprintf(path, 0x100, "cdrom0:\\MODULES\\%s;1", name);
    int result;
    do {
        result = sceSifLoadModule(path, arglen, args);
    } while (result < 0);
}
#endif

#ifdef NONMATCHING
// retail loop has no short-loop nop
void VIEELoadIrx2(const char *name, int arglen, const char *args)
{
    char path[0x100];
    printf("Loading module %s\n", name);
    VIString::snprintf(path, 0x100, "cdrom0:\\MODULES2\\%s;1", name);
    int result;
    do {
        result = sceSifLoadModule(path, arglen, args);
    } while (result < 0);
}
#endif

void VIEEDMASend(int channel, void *data)
{
    void *chan = sceDmaGetChan(channel);
    if (channel == 1) {
        *(volatile int *)0x1000E010 = 2;
        sceDmaSend(chan, data);
    } else {
        sceDmaSend(chan, data);
    }
}
