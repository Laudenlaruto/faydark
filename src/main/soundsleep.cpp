// Unit main/soundFlushCommandBuffer: soundSleep.
extern "C" int sceSifFreeIopHeap(int addr);
extern "C" int sceSifCallRpc(void *cd, unsigned fno, unsigned mode, void *send, int ssize, void *recv, int rsize,
                             void *func, void *arg);

struct SndBlk { char b[16]; };
struct StreamSlot {             // 0x1C4 bytes
    char pad00[0x2C];
    int f2C;
    int f30;
    char pad34[0x1C4 - 0x34];
};

extern int streamAllocation[];  // 3 IOP heap blocks
extern StreamSlot stream[];     // 3 slots
extern char gCd[];
extern SndBlk sbuffin;
extern char sbuff_007DD840[];

// Frees the IOP heap blocks of the streams, clears the streams and tells the IOP sound driver to sleep (0xA0).
void soundSleep(void)
{
    int *p = streamAllocation;
    int i = 2;
    do {
        i--;
        if (*p != 0) {
            sceSifFreeIopHeap(*p);
            *p = 0;
        }
        p++;
    } while (i >= 0);
    int j = 2;
    char *q = (char *)stream;
    q += 0x30;
    do {
        j--;
        *(int *)(q - 4) = 0;
        *(int *)q = 0;
        q += 0x1C4;
    } while (j >= 0);
    SndBlk *x = &sbuffin;
    char *y = gCd;
    char *z = sbuff_007DD840;
    sceSifCallRpc(y, 0xA0, 0, x, 0, z, 0x40, 0, 0);
}
