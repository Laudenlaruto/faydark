// srs/VIHSpriteAnim and VIHSprite: the size of an animation's data, and finding a trigger. The classes are partial.

class VIHSpriteAnim {
public:
    int CalcDataSize();

    char pad0[8];
    int format;                     // 0x08
    int nodes;                      // 0x0C
    int frames;                     // 0x10
    int triggers;                   // 0x14
    char pad18[0x24 - 0x18];
    int nodeOffset;                 // 0x24
    int frameOffset;                // 0x28
    int triggerOffset;              // 0x2C
    int size;                       // 0x30
};

int VIHSpriteAnim::CalcDataSize()
{
    switch (format) {
    case 0:
        nodeOffset = 0;
        frameOffset = nodes * 8;
        triggerOffset = frameOffset + nodes * frames * 32;
        size = triggerOffset + triggers * 8;
        break;
    case 1:
        nodeOffset = 0;
        frameOffset = nodes * 8;
        triggerOffset = frameOffset + nodes * frames * 16;
        size = triggerOffset + triggers * 8;
        break;
    default:
        return -1;
    }
    return 0;
}

struct VIHSpriteTrigger {
    int id;                         // 0x00
    int f4, f8, fC;
};

template <class T> struct VIArray {
    T &operator[](int i) const { return data[i]; }
    int Size() const { return size; }

    int size;
    T *data;
};

class VIHSprite {
public:
    int FindTrigger(int id, int &index);

    char pad0[0x58];
    VIArray<VIHSpriteTrigger> triggers;     // 0x58
};

int VIHSprite::FindTrigger(int id, int &index)
{
    for (int i = 0; i < triggers.Size(); i++) {
        if (triggers[i].id == id) {
            index = i;
            return 1;
        }
    }
    return 0;
}
