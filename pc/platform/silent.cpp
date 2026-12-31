// The PS2's other chips, for a game without a picture and without sound: they take what the game gives them and do nothing with it. Every function here has to
// get a real counterpart: graphics in stage 3, sound in stage 4. (What is not even here ends the program, see link.py.)
#include "drawing.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

#define NOTHING(name) int name(...) { return 0; }
#define DONE(name) int name(...) { return 1; }

void (*drawingSent)(int channel, const void *data, int quadwords);
void (*drawingLists)();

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
int sceDmaSend(Channel *channel, void *chain)
{
    if (drawingSent)
        drawingSent(int(channel - sceDmaGetChan(0)), chain, 0);
    return 0;
}
int sceDmaSendN(Channel *channel, void *data, int quadwords)
{
    if (drawingSent)
        drawingSent(int(channel - sceDmaGetChan(0)), data, quadwords & 0xFFFF);
    return 0;
}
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
int CreateSema(void *)
{
    static int number = 0;
    return ++number;
}
NOTHING(SignalSema)
int PollSema(int) { return -1; }                  // nothing has been signalled
NOTHING(AddIntcHandler)
NOTHING(AddDmacHandler)
NOTHING(EnableIntc)
NOTHING(EnableDmac)
DONE(DIntr)
DONE(EIntr)

}  // extern "C"
