// srs/VIRaster: dropping a reference to a font.
#include "vidictionary.h"

class VIRFont : public VIResource {
public:
    ~VIRFont();
};

class VIRaster {
public:
    int ReleaseFont(int font, VIDictionary &dictionary);

    char pad0[0x4C34];
    VIPool<VIRFont *> fonts;        // 0x4C34
};

int VIRaster::ReleaseFont(int font, VIDictionary &dictionary)
{
    VIPool<VIRFont *> &pool = fonts;
    VIRFont *f = pool[font];
    if (--f->users <= 0) {
        if (f->id && dictionary.Remove(*f) < 0)
            return -1;
        delete f;
        if (pool.Erase(font) < 0)
            return -1;
    }
    return 0;
}
