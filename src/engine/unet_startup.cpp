// srs/unet: bringing the network library up and down.

struct ipaddress_t {
    unsigned char address[4];   // 0x00
    unsigned short port;        // 0x04
};

struct sceInetAddress {
    int reserved;               // 0x00
    unsigned char data[12];     // 0x04
};

extern "C" {
int sceInetName2Address(void *client, void *buffer, int flags, sceInetAddress *address, const char *name, int retries, int timeout);
int sceLibnetTerminate(void *net);
int ReferThreadStatus(int thread, void *status);
int TerminateThread(int thread);
int DeleteThread(int thread);
unsigned int strlen(const char *s);
char *strcpy(char *to, const char *from);
void free(void *p);
}
void VIFreeUSocketExApi();
void unet_startup_thread(void *);

extern int sLibNetInitialized;
extern char cd_0118E740[];
extern void *net_buf;
extern int unet_startup_thread_id;
extern int net_ready;
extern char hostname[];

void unet_shutdown()
{
    if (sLibNetInitialized) {
        sceLibnetTerminate(cd_0118E740);
        sLibNetInitialized = 0;
        VIFreeUSocketExApi();
        free(net_buf);
    }
}

// Whether the thread that starts the network is still at it; the thread goes away with the last call.
int unet_startup_async_status()
{
    if (unet_startup_thread_id != -1) {
        if (ReferThreadStatus(unet_startup_thread_id, 0) != 16)
            return 1;
        net_ready = 1;
        TerminateThread(unet_startup_thread_id);
        DeleteThread(unet_startup_thread_id);
        unet_startup_thread_id = -1;
    }
    return 0;
}

void unet_startup()
{
    if (!net_ready) {
        unet_startup_thread(0);
        net_ready = 1;
    }
}

int unet_namelookup(const char *name, ipaddress_t *address)
{
    sceInetAddress found;
    unet_startup();
    int result;
    if (sceInetName2Address(cd_0118E740, net_buf, 0, &found, name, 0, 0) < 0) {
        result = -5;
    } else {
        address->address[0] = found.data[3];
        address->address[1] = found.data[2];
        address->address[2] = found.data[1];
        address->address[3] = found.data[0];
        address->port = 0;
        result = 0;
    }
    return result;
}

int unet_gethostname(char *name, int size)
{
    if (!net_ready) {
        unet_startup_thread(0);
        net_ready = 1;
    }
    int result;
    if ((unsigned int)size < strlen(hostname) + 1) {
        result = -1;
    } else {
        strcpy(name, hostname);
        result = 0;
    }
    return result;
}

#ifdef NONMATCHING
// 65/66: one likely branch.
int unet_get_local_address(ipaddress_t *address)
{
    char name[256];
    int result = unet_gethostname(name, sizeof(name));
    if (result == 0)
        result = unet_namelookup(name, address);
    return result;
}
#endif
