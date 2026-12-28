// VITCPSocket2: Send. The class is partial.

extern "C" {
int printf(const char *format, ...);
int sceInetSend(void *client, void *context, int id, const char *data, int size, int *flags, int timeout);
}

class VITCPSocket2 {
public:
    int CanRead() { return fd != -1; }
    int Send(const char *data, int size, int *flags, int timeout);

    char pad0[12];
    void *context;              // 0x0C
    char client[60];            // 0x10
    int fd;                     // 0x4C
};

// Twice the same test, as in retail (0x101e1f0, 0x101e1f8).
int VITCPSocket2::Send(const char *data, int size, int *flags, int timeout)
{
    if (fd == -1)
        return -1;
    if (!CanRead())
        return -1;
    printf("In send\n");
    int result = sceInetSend(client, context, fd, data, size, flags, timeout);
    printf("!!Send returned %i\n", result);
    return result;
}
