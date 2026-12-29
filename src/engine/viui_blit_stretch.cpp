// VIUI: pictures that are stretched, cut out or repeated. The classes are partial.

class VIVect2I {
public:
    VIVect2I(int ax, int ay) { x = ax; y = ay; }
    VIVect2I(const VIVect2I &v) { x = v.x; y = v.y; }

    int x, y;
};

enum VIUITexId {};
enum VIAlphaBlendMode {};
enum VIResourceType {};

struct VIUITexture {
    VIUITexId id;               // 0x00
    int name;                   // 0x04
    int x;                      // 0x08
    int y;                      // 0x0C
    int width;                  // 0x10
    int height;                 // 0x14
};

VIUITexture *GetUITexture(VIUITexId texture);
unsigned int VIHashResourceID_Icon(const char *name);

class VIString {
public:
    static char *str16to8(char *to, unsigned int size, const unsigned short *from);
};

class VIStringTable {
public:
    const unsigned short *GetString(int row, int column);

    int unknown[4];
};

class VIDictionary {
public:
    int Find(unsigned int name, VIResourceType &type, int &index);
};

class VIRaster {
public:
    int Blit(int material, unsigned int flags, const VIVect2I &at, const VIVect2I &size, const VIVect2I &from, VIAlphaBlendMode mode, float alpha);
    int StretchBlit(int material, unsigned int flags, const VIVect2I &at, const VIVect2I &size, const VIVect2I &from, const VIVect2I &fromSize, VIAlphaBlendMode mode, float alpha);
};

class VIUI {
public:
    int StretchBlitEx(VIUITexId texture, VIVect2I at, VIVect2I size, VIAlphaBlendMode mode, float alpha);
    int Blit(int name, VIVect2I at, VIVect2I from, VIVect2I size, VIAlphaBlendMode mode, float alpha, unsigned int flags);
    int BlitStuddedHorz(VIVect2I at, VIUITexId bar, VIUITexId stud, int width, int studs, VIAlphaBlendMode mode, float alpha, unsigned int flags);
    int BlitHorz(VIVect2I at, VIUITexId bar, int width, VIAlphaBlendMode mode, float alpha, unsigned int flags);
    int BlitEx(VIUITexId texture, VIVect2I at, VIAlphaBlendMode mode, float alpha, unsigned int flags);

    VIStringTable strings;      // 0x00
    VIStringTable icons;        // 0x10
    int f20[4];
    int language;               // 0x30
    int f34[5];
    VIRaster *raster;           // 0x48
    int f4C;
    VIDictionary *dictionary;   // 0x50
};

#ifdef NONMATCHING
// 67/71: one load and one store in another place.
int VIUI::StretchBlitEx(VIUITexId texture, VIVect2I at, VIVect2I size, VIAlphaBlendMode mode, float alpha)
{
    char name[64];
    VIUITexture *t = GetUITexture(texture);
    if (!t)
        return -1;
    VIVect2I from(t->x, t->y);
    VIVect2I fromSize(t->width, t->height);
    name[0] = 0;
    VIString::str16to8(name, sizeof(name), icons.GetString(t->name, language));
    int index = -1;
    VIResourceType type;
    if (!dictionary->Find(VIHashResourceID_Icon(name), type, index))
        return -1;
    return raster->StretchBlit(index, 0, at, size, from, fromSize, mode, alpha);
}
#endif

int VIUI::Blit(int name, VIVect2I at, VIVect2I from, VIVect2I size, VIAlphaBlendMode mode, float alpha, unsigned int flags)
{
    int index = -1;
    VIResourceType type;
    if (!dictionary->Find(name, type, index))
        return -1;
    raster->Blit(index, flags, at, size, from, mode, alpha);
    return 0;
}

// A bar with studs on it at equal distances.
int VIUI::BlitStuddedHorz(VIVect2I at, VIUITexId bar, VIUITexId stud, int width, int studs, VIAlphaBlendMode mode, float alpha, unsigned int flags)
{
    VIVect2I to(at);
    if (width <= 0)
        return 0;
    BlitHorz(at, bar, width, mode, alpha, flags);
    VIUITexture *t = GetUITexture(stud);
    if (!t)
        return -1;
    int step = width / (studs + 1) - t->width / 2;
    for (int i = 0; i < studs; i++) {
        to.x += step;
        BlitEx(stud, to, mode, alpha, flags);
    }
    return 0;
}
