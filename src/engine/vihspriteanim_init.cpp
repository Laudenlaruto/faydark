// srs/VIHSpriteAnim: Init.
#include "vihsprite.h"

int VIHSpriteAnim::Init(VIHSpriteAnimFormat newFormat, int newTracks, int newFrames, int newTriggers, float newRate, float newSpeed, VIPlaybackType newType)
{
    format = newFormat;
    nodeCount = newTracks;
    frameCount = newFrames;
    triggerCount = newTriggers;
    playRate = newRate;
    playSpeed = newSpeed;
    type = newType;
    if (CalcDataSize() < 0)
        return -1;
    if (Allocate() < 0)
        return -1;
    nodes = (Node *)(data + (int)nodes);
    frames = data + (int)frames;
    triggers = (Key *)(data + (int)triggers);
    int first = 0;
    for (int i = 0; i < nodeCount; i++) {
        nodes[i].firstFrame = first;
        first += frameCount;
    }
    return 0;
}
