// Unit main/soundFlushCommandBuffer: the small sound helpers.
extern "C" int sceSdRemote(int rpc, int cmd, int arg1, int arg2);

struct ChannelInfo {            // 0x14 bytes
    int pad0;
    unsigned short flags;       // 0x04: bits 1 and 4 mean the channel is in use
    char pad06[0x0E];
};

extern ChannelInfo channelInfo[];
extern int nextChannel;

struct SndBlk { char b[16]; };
extern "C" int sceSifCallRpc(void *cd, unsigned fno, unsigned mode, void *send, int ssize, void *recv, int rsize,
                             void *func, void *arg);
extern char gCd[];
extern SndBlk sbuffin;
extern char sbuff_007DD840[];

// Asks the IOP sound driver to switch off (0xB0).
void soundIOPDisable(void)
{
    SndBlk s;
    sbuffin = s;
    sceSifCallRpc(gCd, 0xB0, 0, &sbuffin, 0x10, sbuff_007DD840, 0x40, 0, 0);
}

// Asks the IOP sound driver to switch on (0xC0).
void soundIOPEnable(void)
{
    SndBlk s;
    sbuffin = s;
    sceSifCallRpc(gCd, 0xC0, 0, &sbuffin, 0x10, sbuff_007DD840, 0x40, 0, 0);
}

extern int nmSounds;

extern float soundMusicVolume;
extern float musicDuckAmount;
extern const float D_0048202C;      // the quietest music volume that is still played
extern const float D_00482030;
void soundSetStreamVolume(int stream, float vol);
void soundStartDialogStream(int stream, int index, int volume);
void soundStartDialogStream(int stream, char *name, int volume);

// Starts the music stream for entry `index` (when the music volume is not off), looped and at the ducked volume.
void soundStartMusic(int index, int flags)
{
    if (soundMusicVolume < D_0048202C)
        return;
    flags |= 2;
    soundSetStreamVolume(0, musicDuckAmount * soundMusicVolume * 0.46875f);
    soundStartDialogStream(0, index, flags | 0x20);
}

// The same for a music file by name.
void soundStartMusic(char *name, int flags)
{
    if (soundMusicVolume < D_00482030)
        return;
    flags |= 2;
    soundSetStreamVolume(0, musicDuckAmount * soundMusicVolume * 0.46875f);
    soundStartDialogStream(0, name, flags | 0x20);
}

// What is left of a debug listing: walks the busy channels and spins nmSounds times for each.
void soundPrintChannelInfo(void)
{
    for (int i = 0; i < 0x2B; i++) {
        if (channelInfo[i].flags & 4) {
            for (int j = 0; j < nmSounds; j++)
                ;
        }
    }
}

struct SeqSlot {                // 0x4C bytes
    char pad00[4];
    char active;                // 0x04
    char pad05[0x0B];
    float f10;
    int f14;
    float f18;
    int f1C;
    char pad20[4];
    unsigned short flags;       // 0x24
    char pad26[0x16];
    char persistent;            // 0x3C
    char pad3D[0x0F];
};

extern SeqSlot sequence[];

#ifdef NONMATCHING
// First draft, 21/44 aligned, 0x98 bytes against 0xb0: retail addresses the sequence through four separate pointers (the
// slot, +0x10 twice and +0x3C) and the stores are ordered by them; the structs that give that addressing are not found.

// Keeps a sound from being cleared: a sequence (id with 0x8000) is reset to full volume and flagged, a plain channel is flagged.
void soundMakePersistant(int id)
{
    if (id == -1)
        return;
    if (id & 0x8000) {
        SeqSlot *s = &sequence[id & 0xFF];
        s->persistent = 1;
        s->f10 = 1.0f;
        s->f18 = 1.0f;
        s->f14 = 0;
        s->flags = (s->flags | 1) & 0xFFFB;
        s->f1C = 0;
    } else if (id >= 0) {
        channelInfo[id].flags |= 1;
    }
}
#endif

extern float streamVolume[];
void soundUpdateAdjustments(void);

struct AdjBlk { int a, b, c, d; };
extern int soundStereoEnable;
int soundGetStreamPlayStatus(int stream);

// Sends the IOP driver the stereo flag and the three stream volumes (in 1/256ths, the last a full 256 once stream 2 is not playing).
void soundUpdateAdjustments(void)
{
    AdjBlk l;
    l.a = soundStereoEnable;
    l.b = (int)(streamVolume[0] * 256.0f);
    l.c = (int)(streamVolume[1] * 256.0f);
    if (!(soundGetStreamPlayStatus(2) & 0x80))
        l.d = 0x100;
    else
        l.d = (int)(streamVolume[2] * 256.0f);
    *(AdjBlk *)&sbuffin = l;
    sceSifCallRpc(gCd, 0x80, 0, &sbuffin, 0x10, sbuff_007DD840, 0x40, 0, 0);
}

#ifdef NONMATCHING
// First draft, 15/20 aligned and the same size: the max/min get the right operands but retail puts the max result in $f1
// (the zero in $f1 too) and loads the old volume later; the expression that gives that is not found.
// Sets the volume of a stream (kept between 0 and 1) and has the sound chip told when it changed.
void soundSetStreamVolume(int stream, float vol)
{
    float *p = &streamVolume[stream];
    float t = 0.0f >? vol;
    float v = 1.0f <? t;
    if (v != *p) {
        *p = v;
        soundUpdateAdjustments();
    }
}
#endif

#ifdef NONMATCHING
// Draft in the upstream shape, 38/42 aligned and the same size (0xb4): only the registers of two loop constants (the kons
// address and the voice table plus one) are swapped; a candidate for the permuter.
struct VoiceInfo {
    char core, voice;
};
extern VoiceInfo channelVoiceInfo[];    // the core and the voice of each channel
extern int koffs[2];                // the key-off and key-on bits of each core
extern int kons[2];

// Stops every sequence and channel: all the sequences go inactive, every voice is keyed off and its channel freed.
void soundStopAllSounds(void)
{
    signed char *t0, *t1;
    for (int j = 31; j >= 0; j--)
        sequence[j].active = 0;
    t0 = (signed char *)channelVoiceInfo;
    for (int i = 0; i < 0x2B; i++) {
        int o = i << 1;
        int a = *(signed char *)(o + (int)t0);
        t1 = t0 + 1;
        int b = *(signed char *)(o + (int)t1);
        channelInfo[i].flags = 0;
        int *p = &koffs[a];
        *p |= 1 << b;
        kons[a] &= ~(1 << b);
    }
}
#endif

struct SoundName {              // 0x10 bytes
    char *name;
    int id;                     // 0x04
    int pad08[2];
};

extern SoundName soundList[];
extern "C" int strcasecmp(const char *, const char *);

// The id registered for a sound name (compared without case), or 0 when there is none.
int soundMapSound(char *name, int unused)
{
    for (int i = 0; i < nmSounds; i++) {
        if (strcasecmp(soundList[i].name, name) == 0)
            return soundList[i].id;
    }
    return 0;
}

#ifdef NONMATCHING
extern "C" int scePrintf(const char *, ...);
void __assert(const char *file, unsigned int line, const char *expr, int value);
extern const char D_004747B0[];     // "SOUND ERROR: %s\n"
extern const char D_00474668[];     // "sound.cc"
extern const char D_004859B8[];     // "0"

// First draft: retail passes $ra itself as the fourth argument, __builtin_return_address(0) reloads it from the frame (the same
// limit as in mem.cpp and particledef.cpp).
// Prints a sound error and fails an assert (the caller's address goes with it).
void soundError(char *msg)
{
    scePrintf(D_004747B0, msg);
    __assert(D_00474668, 0x770, D_004859B8, (int)__builtin_return_address(0));
}
#endif

void *memAlloc(int size, char *name);
void memFree(void *p);
extern char D_004859B0[];

// Reads the effect settings of both cores from the sound chip into a scratch buffer (which is then dropped).
void soundGetAudioEffect(void)
{
    void *buf = memAlloc(0x14, D_004859B0);
    sceSdRemote(1, 0x8140, 0, (int)buf);
    sceSdRemote(1, 0x8140, 1, (int)buf);
    memFree(buf);
}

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
