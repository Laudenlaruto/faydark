// VITCPSocket2: Send. The class is partial.

extern "C" {
int printf(const char *format, ...);
int sceInetSend(void *client, void *context, int id, const char *data, int size, int *flags, int timeout);
}

class VITCPSocket2 {
public:
    int Send(const char *data, int size, int *flags, int timeout);

    char pad0[12];
    void *context;              // 0x0C
    char client[60];            // 0x10
    int fd;                     // 0x4C
};

#ifdef NONMATCHING
// Retail tests fd == -1 twice in a row; the second test can never be true.
int VITCPSocket2::Send(const char *data, int size, int *flags, int timeout)
{
    if (fd == -1)
        return -1;
    printf("In send\n");
    int result = sceInetSend(client, context, fd, data, size, flags, timeout);
    printf("!!Send returned %i\n", result);
    return result;
}
#endif
