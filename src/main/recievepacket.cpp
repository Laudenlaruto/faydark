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

extern char netNetworkMode;
extern int frontEndRunning;
extern signed char enableMallocWrapper;
extern int commRVInternal;
extern int commRVThresh;
extern float commRecord;
extern float commThresh;
extern float commPlayback;
extern int commEcho;
void commProcessReal();

// Converts the configured voice levels to the fixed-point thresholds and runs one pass over the voice buffers.
void commProcess()
{
    if (netNetworkMode == 0)
        return;
    if (frontEndRunning != 0)
        return;
    commRVThresh = (int)(commThresh * 65536.0f) * 0x7FFF / 0x20000;
    commRVInternal = (int)(commRecord * 4.0f * 65536.0f) * 25 / 65536;
    commPV = (int)(commPlayback * 4.0f * 65536.0f);
    if (commEcho != 0)
        commSendmask |= 1 << netGetLocalPlayerNmSafe(0);
    else
        commSendmask &= ~(1 << netGetLocalPlayerNmSafe(0));
    enableMallocWrapper = 1;
    commProcessReal();
    enableMallocWrapper = 0;
}

struct Codec {
    int id;
    char *name;
};
extern int audinitted;
extern int comm_handle;
extern int codec;
extern char D_00486620[];
extern "C" int lgAudInit(int a, int b);
extern "C" void lgCodecInit();
extern "C" Codec *lgCodecEnumerate(int i);
int strcmp(const char *a, const char *b);
extern "C" void lgCodecOpen(int id, int *out);
extern "C" void lgCodecClose(int c);
extern "C" int lgAudClose(int h);
extern "C" int lgAudDeInit(void);

// Starts the audio system once, then opens the codec whose name matches the configured one (the last that does).
void commSystemInit()
{
    enableMallocWrapper = 1;
    if (audinitted == 0) {
        lgAudInit(0, 0);
        audinitted = 1;
    }
    lgCodecInit();
    int last = -1;
    Codec *p;
    for (int i = 0; (p = lgCodecEnumerate(i)) != 0; i++) {
        if (strcmp(p->name, D_00486620) == 0)
            last = p->id;
    }
    lgCodecOpen(last, &codec);
    enableMallocWrapper = 0;
}

// Closes the codec and the voice connection.
// Matched by the permuter farm (9 changed lines from the draft).
void commSystemShutdown() {
    int new_var2;
    int new_var;
    enableMallocWrapper = 1;
    lgCodecClose(codec);
    new_var2 = 0;
    codec += new_var2;
    if (comm_handle != (- 1)) {
        lgAudClose(comm_handle);
    }
    new_var = 0;
    lgAudDeInit();
    enableMallocWrapper = 0;
    comm_handle = -1;
}

extern int timeout;

// Marks every packet slot of every bank as free.
void clearPacketBuffer()
{
    for (int b = 0; b < 4; b++) {
        for (int s = 15; s >= 0; s--)
            packetbuffer[b][s].used = 0;
    }
    timeout = 0;
}

// Frees the oldest slot of every bank and moves the start of the ring along.
void advancePacketshift()
{
    for (int b = 0; b < 4; b++)
        packetbuffer[b][packetshift % 16].used = 0;
    packetshift++;
    packetshift %= 16;
}

// A status byte: the low bits name the players, the top bit says whether they are being sent to.
struct CommStatus {
    unsigned char players : 4;
    unsigned char pad : 3;
    unsigned char on : 1;
};

void commStatusHandler(unsigned char *data, int len)
{
    CommStatus *s = (CommStatus *)data;
    if (s->on)
        commSendmask |= s->players;
    else
        commSendmask &= ~s->players;
}

// Drops the voice connection if one is open.
void commInit()
{
    if (comm_handle != -1) {
        enableMallocWrapper = 1;
        lgAudClose(comm_handle);
        comm_handle = -1;
        enableMallocWrapper = 0;
    }
}

int netRegisterPacketHandler(void (*handler)(unsigned char *, int));
int netRegisterMessageHandler(void (*handler)(unsigned char *, int));
extern int commHandle;
void commHandler(unsigned char *data, int len);

// Hooks the voice packet and status handlers into the network layer.
void commInitNet()
{
    commHandle = netRegisterPacketHandler(commHandler);
    commStatusHandle = netRegisterMessageHandler(commStatusHandler);
}

// A voice packet arrived: the player number sits in the byte after the audio.
void commHandler(unsigned char *data, int len) { recievePacket(data[0x84], data); }

Packet *getBuffer(int player, int slot) { return &packetbuffer[player][(slot + packetshift) % 16]; }
