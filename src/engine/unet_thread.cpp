// srs/unet: the thread that brings the network up.

struct sceInetAddress {
    int reserved;               // 0x00
    unsigned char data[12];     // 0x04
};

extern "C" {
int printf(const char *format, ...);
void *memset(void *to, int value, unsigned int size);
char *strcpy(char *to, const char *from);
void *__wrap_memalign(unsigned int alignment, unsigned int size);
void sceSifMInitRpc(int mode);
int sceLibnetInitialize(void *net, int bufferSize, int stackSize, int priority);
int sceLibnetRegisterHandler(void *net, void *buffer);
int sceLibnetWaitGetAddress(void *net, void *buffer, int *interfaces, int count, sceInetAddress *address, int flags);
int sceInetAddress2String(void *net, void *buffer, char *text, int size, sceInetAddress *address);
int sceInetAddress2Name(void *net, void *buffer, int flags, char *name, int size, sceInetAddress *address, int timeout, int retries);
void pf(const char *format, ...);
}
void VIInitUSocketExApi();

extern int sLibNetInitialized;
extern char cd_0118E740[];
extern void *net_buf;
extern char hostname[];

void unet_startup_thread(void *argument)
{
    sceInetAddress address;
    int interfaces[4];
    char text[128];
    sceSifMInitRpc(0);
    VIInitUSocketExApi();
    sceLibnetInitialize(cd_0118E740, 2048, 8192, 32);
    sLibNetInitialized = 1;
    void *&buffer = net_buf;
    buffer = __wrap_memalign(64, 0x10200);
    if (!buffer) {
        pf("malloc failed.\n");
        for (;;)
            ;
    }
    if (sceLibnetRegisterHandler(cd_0118E740, net_buf) < 0) {
        pf("reg_handler() failed.\n");
        for (;;)
            ;
    }
    memset(&address, 0, sizeof(address));
    if (sceLibnetWaitGetAddress(cd_0118E740, net_buf, interfaces, 1, &address, 2) < 0) {
        printf("wait_get_addr() failed.\n");
        for (;;)
            ;
    }
    if (sceInetAddress2String(cd_0118E740, net_buf, text, sizeof(text), &address) != 0) {
        printf("invalid addr\n");
        for (;;)
            ;
    }
    if (sceInetAddress2Name(cd_0118E740, net_buf, 0, hostname, 128, &address, 0, 0) != 0) {
        strcpy(hostname, text);
        printf("My address: %s\n", text);
    } else {
        printf("My address: %s (%s)\n", hostname, text);
    }
}
