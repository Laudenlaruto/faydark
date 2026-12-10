// Unit main/soundFlushCommandBuffer: the small sound helpers.
extern "C" int sceSdRemote(int rpc, int cmd, int arg1, int arg2);

struct ChannelInfo {            // 0x14 bytes
    int pad0;
    unsigned short flags;       // 0x04: bits 1 and 4 mean the channel is in use
    char pad06[0x0E];
};

extern ChannelInfo channelInfo[];
extern int nextChannel;

// Silences both cores' main volumes (left and right) on the sound chip.
void soundQuiet(void)
{
    sceSdRemote(1, 0x8010, 0x980, 0);
    sceSdRemote(1, 0x8010, 0xA80, 0);
    sceSdRemote(1, 0x8010, 0x981, 0);
    sceSdRemote(1, 0x8010, 0xA81, 0);
}

// The next free voice (round robin over the 0x2B channels, tried at most 0x2C times), or -1.
int findChannel(void)
{
    int i = 0;
    int n;
    do {
        if (i++ >= 0x2C)
            return -1;
        n = nextChannel + 1;
        nextChannel = n < 0x2B ? n : 0;
        n = nextChannel;
    } while (channelInfo[n].flags & 5);
    return n;
}
