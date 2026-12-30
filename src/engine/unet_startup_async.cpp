// srs/unet: starting the network library in a thread; and this machine's address.

struct ThreadParam {
    int status;                 // 0x00
    void (*entry)(void *);      // 0x04
    void *stack;                // 0x08
    int stackSize;              // 0x0C
    void *gpReg;                // 0x10
    int initPriority;           // 0x14
    int currentPriority;
    unsigned int attr;
    unsigned int option;
};

struct ipaddress_t {
    unsigned char address[4];   // 0x00
    unsigned short port;        // 0x04
};

struct sceInetAddress {
    int reserved;               // 0x00
    unsigned char data[12];     // 0x04
};

extern "C" {
int CreateThread(ThreadParam *parameters);
int StartThread(int thread, void *argument);
int ChangeThreadPriority(int thread, int priority);
unsigned int strlen(const char *s);
char *strcpy(char *to, const char *from);
int sceInetName2Address(void *client, void *buffer, int flags, sceInetAddress *address, const char *name, int retries, int timeout);
}
void unet_startup_thread(void *);

extern int net_ready;
extern int unet_startup_thread_id;
extern char unet_startup_thread_stack[];
extern char _gp[];
extern char hostname[];
extern char cd_0118E740[];
extern void *net_buf;

// Gives -1 when there is no thread. Without a fault it returns nothing: retail leaves $v0 as it is (0x0101C904).
int unet_startup_async()
{
    if (!net_ready) {
        ThreadParam parameters;
        unsigned int stack = (unsigned int)unet_startup_thread_stack;
        parameters.stackSize = 8192;
        parameters.gpReg = _gp;
        parameters.entry = unet_startup_thread;
        parameters.initPriority = 10;
        parameters.stack = (void *)(((stack + 15) >> 4) << 4);
        unet_startup_thread_id = CreateThread(&parameters);
        if (unet_startup_thread_id == -1)
            return -1;
        StartThread(unet_startup_thread_id, 0);
        ChangeThreadPriority(unet_startup_thread_id, 1);
    }
}
