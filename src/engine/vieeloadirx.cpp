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
