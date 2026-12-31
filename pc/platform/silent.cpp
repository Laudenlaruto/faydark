// The PS2's other chips, for a game without a picture and without sound: they take what the game gives them and do nothing with it. Every function here has to
// get a real counterpart: graphics in stage 3, sound in stage 4. (What is not even here ends the program, see link.py.)
#include <cstddef>
#include <cstdint>
#include <cstring>

#define NOTHING(name) int name(...) { return 0; }
#define DONE(name) int name(...) { return 1; }

extern "C" {

// the sound processor and its driver
NOTHING(sceSdRemote)
NOTHING(sceSdRemoteInit)
DONE(sceSdTransToIOP)
NOTHING(sceSifCallRpc)
NOTHING(sceSifCheckStatRpc)
NOTHING(sceSifInitRpc)
DONE(sceSifLoadModule)
int sceSifBindRpc(void *client, int, int)
{
    int serve = 1;                              // the game waits until this is set
    memcpy((char *)client + 0x24, &serve, 4);
    return 0;
}
DONE(sceSifSetDma)
int sceSifDmaStat(int) { return -1; }           // the transfer is over

// the transfers to the graphics chip, and the chip
struct Channel {                                // sceDmaChan: the registers that the game touches
    unsigned chcr, pad[63];
};
Channel *sceDmaGetChan(int number)
{
    static Channel channels[10];
    return &channels[number % 10];
}
NOTHING(sceDmaReset)
NOTHING(sceDmaSend)
NOTHING(sceDmaSendN)
NOTHING(sceDmaSync)
NOTHING(sceGsResetPath)
NOTHING(sceGsSyncPath)
NOTHING(sceGsSyncV)

// the controllers: none is connected
NOTHING(scePadGetState)
NOTHING(scePadRead)
NOTHING(scePadSetActDirect)
NOTHING(scePadSetActAlign)
NOTHING(scePadSetMainMode)
NOTHING(scePadInfoAct)
NOTHING(scePadInfoMode)
NOTHING(scePadInfoPressMode)
NOTHING(scePadEnterPressMode)
DONE(scePadGetReqState)
DONE(scePadGetSlotMax)

// the memory cards: no card is in the slots. A command only starts something; sceMcSync gives its result, once.
static bool cardCommand;
static int cardError()
{
    cardCommand = true;
    return 0;
}
NOTHING(sceMcInit)
int sceMcGetInfo(int, int, int *type, int *free, int *format)
{
    if (type)
        *type = 0;                              // 2 would be a card of the PS2
    if (free)
        *free = 0;
    if (format)
        *format = 0;
    return cardError();
}
int sceMcGetDir(int, int, const char *, unsigned, int, void *) { return cardError(); }
int sceMcSync(int, int *, int *result)
{
    if (!cardCommand)
        return -1;                              // no command is under way
    cardCommand = false;
    if (result)
        *result = -10;                          // no card
    return 1;
}

// threads and interrupts: there is one thread, and nothing interrupts it. The one thread the game starts unpacks textures; it never runs.
int CreateThread(void *)
{
    static int number = 1;
    return ++number;
}
int CreateSema(void *)
{
    static int number = 0;
    return ++number;
}
NOTHING(StartThread)
NOTHING(WakeupThread)
NOTHING(TerminateThread)
NOTHING(SignalSema)
NOTHING(AddIntcHandler)
NOTHING(AddDmacHandler)
NOTHING(EnableIntc)
NOTHING(EnableDmac)
DONE(DIntr)
DONE(EIntr)

}  // extern "C"
