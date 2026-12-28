// srs/unet: bringing the network library up and down.

extern "C" {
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

int unet_gethostname(char *name, int size)
{
    int result;
    if (!net_ready) {
        unet_startup_thread(0);
        net_ready = 1;
    }
    if ((unsigned int)size < strlen(hostname) + 1) {
        result = -1;
    } else {
        strcpy(name, hostname);
        result = 0;
    }
    return result;
}
