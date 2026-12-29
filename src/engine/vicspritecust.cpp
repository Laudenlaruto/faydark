// srs/VICSpriteCust.
#include "vidictionary.h"

enum VICSpriteRace { VICSpriteRaceNone };

class VICSpriteCust {
public:
    static int GetFaceTexture(int a, int b, VICSpriteRace race, VIDictionary &dictionary);
    static unsigned int GetFaceResourceID(int a, int b, VICSpriteRace race);
};

int VICSpriteCust::GetFaceTexture(int a, int b, VICSpriteRace race, VIDictionary &dictionary)
{
    int index;
    if (dictionary.FindTyped(GetFaceResourceID(a, b, race), VIRESOURCE_SURFACE, index))
        return index;
    return -1;
}
