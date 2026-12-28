// runPrediction (main/GameObject), on its own.
#define NETPARTNER_LINK
#define NETPARTNER_HISTORY
#include "net.h"
#include "creature.h"
#include "pad.h"
#include "controlpack.h"

#ifdef NONMATCHING
// 964 of 978, same size, with a block that never runs (a CCompress and a CDecompress of its own, 0x50 each). Retail has these 160 bytes on its stack (0x240 to 0x2E0) and uses them nowhere, and it works out the address of the writer twice and reads its data pointer back
// // (0x0012A39C to 0x0012A3C0), as it does when something stood between start() and compress(). Without the block: 721 of 978, 14 instructions fewer. Left: 0xF800 in the last loop of compress() (0x0012A998 to 0x0012AA10), kept in a register by ours.
extern int objectIgnoreFlags;
extern char netPrediction;
extern char netPredictionFastForward;
extern char netLogDisable;
extern pad pad[4];
int engineGetAIStepCount();
int netGetLocalPlayerNm(int n);

inline void rbegin(BitBufferReader *r, unsigned short *data)
{
    r->data = data;
    r->pos = 0;
}

// Lets the player on this computer run ahead of the game, which waits for what comes over the net: his copy goes through the frames up to now with the
// controller as it was (packed and unpacked, so that he sees what the others will see), and everything else stays as it is.
void runPrediction(int)
{
    if (!localPredictedPlayer) {
        for (int i = 0; i < engineGetAIStepCount(); i++)
            gameCam->Update();
        return;
    }
    int local = netGetLocalPlayerNm(0);
    objectIgnoreFlags = 0x200000;
    Creature *real = player[local].creature;
    if (frameNm < localNetFrameNm) {
        for (; frameNm < localNetFrameNm; frameNm++) {
            netPrediction = 1;
            netLogDisable = 1;
            NetPartner::Frame *h = &partners[local].history[frameNm & 0xFF];
            NetPartner::Frame frame = *h;
            {
                unsigned short packed[256];
                BitBufferWriter w;
                BitBufferReader r;
                start(&w, packed);
                rbegin(&r, packed);
                if (0) {
                    CCompress c = compImmediateCompressor;
                    CDecompress d = compImmediateDecompressor;
                    c.compress(&w, &frame.state, 1);
                    d.decompress(&r, &frame.state, 1, 0);
                }
                compImmediateCompressor.compress(&w, &frame.state, 1);
                compImmediateDecompressor.decompress(&r, &frame.state, 1, 0);
            }
            padProcessData(&pad[local], (padUnprocessedData *)&frame.state, (padStateData *)localPlayerPadState);
            netCameraYaw[local] = frame.state.yaw;
            if (player[local].creature)
                player[local].creature = localPredictedPlayer;
            int seed = syncRandState;
            float hp = player[local].hp;
            float energy = player[local].energy.current;
            if (frameNm < localNetFrameNm - engineGetAIStepCount()) {
                netPredictionFastForward = 1;
                localPredictedPlayer->flags |= 0x4000000;
            } else {
                netPredictionFastForward = 0;
                localPredictedPlayer->flags &= ~0x4000000;
            }
            localPredictedPlayer->msg_run();
            if (!netPredictionFastForward)
                gameCam->Update();
            player[local].hp = hp;
            player[local].energy.current = energy;
            syncRandState = seed;
            player[local].creature = real;
        }
        netLogDisable = 0;
        netPrediction = 0;
    }
    Creature *c = player[local].creature;
    if (c) {
        Creature *copy = localPredictedPlayer;
        if (copy) {
            copy->glow = c->glow;
            copy->flash = c->flash;
        }
    }
}
#endif
