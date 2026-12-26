// srs/VICSpriteCust.

enum VICSpriteRace { VICSpriteRaceNone };
enum VIResourceType { VIResourceTexture = 1 };
class VIResource;

class VIDictionary {
public:
    VIResource *FindTyped(unsigned int id, VIResourceType type, int &index);
};

class VICSpriteCust {
public:
    static int GetFaceTexture(int a, int b, VICSpriteRace race, VIDictionary &dictionary);
    static unsigned int GetFaceResourceID(int a, int b, VICSpriteRace race);
};

int VICSpriteCust::GetFaceTexture(int a, int b, VICSpriteRace race, VIDictionary &dictionary)
{
    int index;
    if (dictionary.FindTyped(GetFaceResourceID(a, b, race), VIResourceTexture, index))
        return index;
    return -1;
}
