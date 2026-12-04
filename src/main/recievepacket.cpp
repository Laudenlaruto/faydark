// Unit main/recievePacket: voice/comm system.
int netGetLocalPlayerNmSafe(int n);
int netSendMessage(int handle, unsigned char *buf, int len);

extern int commPV;
extern int commSendmask;
extern int commStatusHandle;
extern int commNameMask;

void commSystemEnable()
{
    unsigned char mask = (1 << netGetLocalPlayerNmSafe(0)) | 0x80;
    netSendMessage(commStatusHandle, &mask, 1);
    commNameMask = 0;
}

void commSystemDisable()
{
    unsigned char mask = 1 << netGetLocalPlayerNmSafe(0);
    netSendMessage(commStatusHandle, &mask, 1);
    commNameMask = 0;
}

void commSetPlaybackVolume(int v) { commPV = v; }

void commSetLocalEcho(int on)
{
    if (on != 0) {
        int playerNum = netGetLocalPlayerNmSafe(0);
        commSendmask |= 1 << playerNum;
    } else {
        int playerNum = netGetLocalPlayerNmSafe(0);
        commSendmask &= ~(1 << playerNum);
    }
}

extern int commRVInternal;
extern int commRVThresh;

void commSetRecordVolume(int v) { commRVInternal = (v * 25) / 0x10000; }

void commSetRecordThreshold(int v) { commRVThresh = (v * 0x7FFF) / 0x20000; }

// A voice packet waiting to be played: the audio itself, then whether the slot is taken.
struct Packet {
    char data[0x84];
    char used;
};
struct PacketAudio {
    char data[0x84];
};

extern Packet packetbuffer[][16];  // 0x442668: per player, a ring of 16
extern int packetshift;            // 0x486624: where the ring starts

// Queues a packet for the player behind the last one already waiting (or past the first four slots when none is).
void recievePacket(int player, unsigned char *audio)
{
    int last = -1;
    int i;
    int next;
    for (i = 0; i < 16; i++) {
        int j = i + packetshift;
        Packet *q;
        j %= 16;
        q = &packetbuffer[player][j];
        if (q->used != 0)
            last = i;
    }
    next = (last != -1) ? last + 1 : 4;
    if (next != 16) {
        Packet *s = &packetbuffer[player][(next + packetshift) % 16];
        *(PacketAudio *)s = *(PacketAudio *)audio;
        s->used = 1;
    }
}
