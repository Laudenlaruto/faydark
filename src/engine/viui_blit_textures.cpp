// VIUI: pictures by their number in the table, at their own size or a given one. The classes are partial.

class VIVect2I {
public:
    VIVect2I() { x = 0; y = 0; }
    VIVect2I(int ax, int ay) { x = ax; y = ay; }
    VIVect2I(const VIVect2I &v) { x = v.x; y = v.y; }

    int x, y;
};

enum VIUITexId {};
enum VIUIIconName {};
enum VIAlphaBlendMode {};
enum VIResourceType {};

struct VIUITexture {
    VIUITexId id;               // 0x00
    VIUIIconName name;          // 0x04: the row of the icon's name in the table
    int x;                      // 0x08
    int y;                      // 0x0C
    int width;                  // 0x10
    int height;                 // 0x14
    VIAlphaBlendMode mode;      // 0x18
    float alpha;                // 0x1C
    unsigned int flags;         // 0x20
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
    int Blit(int material, unsigned int flags, const VIVect2I &at, const VIVect2I &from, const VIVect2I &size, VIAlphaBlendMode mode, float alpha);
    int StretchBlit(int material, unsigned int flags, const VIVect2I &at, const VIVect2I &size, const VIVect2I &from, const VIVect2I &fromSize, VIAlphaBlendMode mode, float alpha);
};

class VIUI {
public:
    int StretchBlitEx(VIUITexId texture, VIVect2I at, VIVect2I size, VIAlphaBlendMode mode, float alpha);
    int Blit(int name, VIVect2I at, VIVect2I size, VIVect2I from, VIAlphaBlendMode mode, float alpha, unsigned int flags);
    int BlitStuddedHorz(VIVect2I at, VIUITexId bar, VIUITexId stud, int width, int studs, VIAlphaBlendMode mode, float alpha, unsigned int flags);
    int BlitHorz(VIVect2I at, VIUITexId bar, int width, VIAlphaBlendMode mode, float alpha, unsigned int flags);
    int BlitEx(VIUITexId texture, VIVect2I at, VIAlphaBlendMode mode, float alpha, unsigned int flags);
    int BlitEx(VIUITexId texture, VIVect2I at, VIVect2I size, VIAlphaBlendMode mode, float alpha, unsigned int flags);
    int Blit(VIUITexId texture, VIVect2I at);
    int Blit(VIUITexId texture, VIVect2I at, VIVect2I size);
    int BlitAbilityIcon(VIVect2I at, int active, VIAlphaBlendMode mode, float alpha);

    VIStringTable strings;      // 0x00
    VIStringTable icons;        // 0x10
    int f20[4];
    int language;               // 0x30
    int f34[5];
    VIRaster *raster;           // 0x48
    int f4C;
    VIDictionary *dictionary;   // 0x50
};

// The one in viui_blit_stretch.cpp again: retail expands it here.
inline int VIUI::Blit(int name, VIVect2I at, VIVect2I size, VIVect2I from, VIAlphaBlendMode mode, float alpha, unsigned int flags)
{
    int index = -1;
    VIResourceType type;
    if (!dictionary->Find(name, type, index))
        return -1;
    raster->Blit(index, flags, at, from, size, mode, alpha);
    return 0;
}

// 85/87, 98/100, 87/89 and 98/100: retail ends the name between the stores of the two numbers of the size.
int VIUI::Blit(VIUITexId texture, VIVect2I at)
{
    char name[64];
    VIUITexture *t = GetUITexture(texture);
    if (!t)
        return -1;
    VIVect2I from(t->x, t->y);
    VIVect2I extent(t->width, t->height);
    name[0] = 0;
    VIString::str16to8(name, sizeof(name), icons.GetString(t->name, language));
    return Blit(VIHashResourceID_Icon(name), at, extent, from, t->mode, t->alpha, t->flags);
}

// -1 for the size of the picture.
int VIUI::Blit(VIUITexId texture, VIVect2I at, VIVect2I size)
{
    char name[64];
    VIUITexture *t = GetUITexture(texture);
    if (!t)
        return -1;
    VIVect2I extent;
    VIVect2I from(t->x, t->y);
    extent.x = size.x == -1 ? t->width : size.x;
    extent.y = size.y == -1 ? t->height : size.y;
    name[0] = 0;
    VIString::str16to8(name, sizeof(name), icons.GetString(t->name, language));
    return Blit(VIHashResourceID_Icon(name), at, extent, from, t->mode, t->alpha, t->flags);
}

int VIUI::BlitEx(VIUITexId texture, VIVect2I at, VIAlphaBlendMode mode, float alpha, unsigned int flags)
{
    char name[64];
    VIUITexture *t = GetUITexture(texture);
    if (!t)
        return -1;
    VIVect2I from(t->x, t->y);
    VIVect2I extent(t->width, t->height);
    name[0] = 0;
    VIString::str16to8(name, sizeof(name), icons.GetString(t->name, language));
    return Blit(VIHashResourceID_Icon(name), at, extent, from, mode, alpha, flags);
}

int VIUI::BlitEx(VIUITexId texture, VIVect2I at, VIVect2I size, VIAlphaBlendMode mode, float alpha, unsigned int flags)
{
    char name[64];
    VIUITexture *t = GetUITexture(texture);
    if (!t)
        return -1;
    VIVect2I extent;
    VIVect2I from(t->x, t->y);
    extent.x = size.x == -1 ? t->width : size.x;
    extent.y = size.y == -1 ? t->height : size.y;
    name[0] = 0;
    VIString::str16to8(name, sizeof(name), icons.GetString(t->name, language));
    return Blit(VIHashResourceID_Icon(name), at, extent, from, mode, alpha, flags);
}

// The icon between two caps.
int VIUI::BlitAbilityIcon(VIVect2I at, int active, VIAlphaBlendMode mode, float alpha)
{
    VIVect2I to(at);
    VIUITexture *left = GetUITexture((VIUITexId)77);
    if (!left)
        return -1;
    BlitEx((VIUITexId)77, to, mode, alpha, 0);
    VIUITexId icon = (VIUITexId)80;
    if (active)
        icon = (VIUITexId)79;
    VIUITexture *middle = GetUITexture(icon);
    if (!middle)
        return -1;
    to.x += left->width;
    BlitEx(icon, to, mode, alpha, 0);
    to.x += middle->width;
    BlitEx((VIUITexId)78, to, mode, alpha, 0);
    return 0;
}
