// srs/VIGUIObject: the constructor, Initialize, FillRectangle and the small members. The classes are partial.
#include "vimath.h"

extern "C" {
void *memset(void *p, int c, unsigned int size);
char *strncpy(char *to, const char *from, unsigned int size);
}

struct VIColor32F {
    float r, g, b, a;
    VIColor32F() { r = 0.0f; g = 0.0f; b = 0.0f; a = 0.0f; }
};

enum GUIType {};
enum VIAlphaBlendMode {};
class VIGUIDataStore;

class VIMaterial {
public:
    int InitSolidFill();
    int SetLayerBlendMode(int layer, VIAlphaBlendMode mode);
};

class VIRaster {
public:
    int CreateMaterial(int count);
    VIMaterial *Material(int index);
    int SetMaterial(int index);
    int BeginTriFan();
    int Color(const VIColor32F &color);
    int Vertex(const VIVect2I &at);
    int EndTriFan();
};

class VIStation {
public:
    char pad0[1552];
    VIRaster raster;            // 0x610
};

class VIWnd {
public:
    VIStation *GetAppPtr();
};

class VIWndGenericRenderer : public VIWnd {
};

class VIGUIObject {
public:
    VIGUIObject(const char *newName, GUIType newType, VIWndGenericRenderer *newRenderer, VIGUIDataStore *newStore);
    void Initialize();
    void SetName(const char *newName);
    void SetBGColor(VIColor32F color);
    void SetSize(short newWidth, short newHeight);
    void SetButtonPosition(short newX, short newY);
    void SetImageOffset(short newX, short newY);
    void SetAlpha(float newAlpha);
    void SetPosition(short newX, short newY);
    void CleanUp();
    void SetGUIType(GUIType newType);
    void SetGUIRenderer(VIWndGenericRenderer *newRenderer);
    void SetGUIDataStore(VIGUIDataStore *newStore);
    void FillRectangle(const VIVect2I *corners, const VIColor32F *color, VIAlphaBlendMode mode);

    static int m_alphaFillMaterial;

    char name[32];              // 0x00
    GUIType type;               // 0x20
    VIWndGenericRenderer *renderer; // 0x24
    void *model;                // 0x28
    VIGUIDataStore *store;      // 0x2C
    short x;                    // 0x30
    short y;                    // 0x32
    short f34;
    short left;                 // 0x36
    short f38;
    short width;                // 0x3A
    short height;               // 0x3C
    int f40;
    int f44;
    int f48;
    char f4C;
    int f50;
    int f54;
    int f58;
    int f5C;
    int f60;
    int f64;
    short buttonX;              // 0x68
    short buttonY;              // 0x6A
    short imageX;               // 0x6C
    short imageY;               // 0x6E
    float alpha;                // 0x70
    float f74;
    float fullAlpha;            // 0x78
    float f7C;
    float f80;
    VIColor32F background;      // 0x84
    virtual ~VIGUIObject();     // vtable at 0x94
};

void VIGUIObject::FillRectangle(const VIVect2I *corners, const VIColor32F *color, VIAlphaBlendMode mode)
{
    VIStation *station = renderer->GetAppPtr();
    if (!station)
        return;
    VIRaster *raster = &station->raster;
    if (!raster)
        return;
    if (m_alphaFillMaterial == -1) {
        m_alphaFillMaterial = raster->CreateMaterial(1);
        if (m_alphaFillMaterial < 0)
            return;
        VIMaterial *material = raster->Material(m_alphaFillMaterial);
        material->InitSolidFill();
        material->SetLayerBlendMode(0, (VIAlphaBlendMode)3);
        if (m_alphaFillMaterial == -1)
            return;
    }
    raster->SetMaterial(m_alphaFillMaterial);
    VIVect2I second(corners[1].x, corners[0].y);
    VIVect2I fourth(corners[0].x, corners[1].y);
    raster->BeginTriFan();
    raster->Color(*color);
    raster->Vertex(corners[0]);
    raster->Vertex(second);
    raster->Vertex(corners[1]);
    raster->Vertex(fourth);
    raster->EndTriFan();
}

VIGUIObject::VIGUIObject(const char *newName, GUIType newType, VIWndGenericRenderer *newRenderer, VIGUIDataStore *newStore)
{
    Initialize();
    SetName(newName);
    SetGUIType(newType);
    SetGUIRenderer(newRenderer);
    SetGUIDataStore(newStore);
}

#ifdef NONMATCHING
// 52/52 instructions, in another order.
void VIGUIObject::Initialize()
{
    memset(name, 0, 31);
    type = (GUIType)0;
    renderer = 0;
    model = 0;
    store = 0;
    SetPosition(0, 0);
    f34 = 0;
    f38 = 0;
    f40 = 0;
    f4C = 0;
    f64 = 0;
    f50 = 0;
    f54 = 0;
    f58 = 0;
    f5C = 0;
    f60 = 0;
    f44 = -1;
    f48 = 0;
    SetSize(-1, -1);
    SetImageOffset(0, 0);
    SetButtonPosition(-1, -1);
    SetAlpha(1.0f);
    f74 = 1.0f;
    f7C = 1.0f;
    f80 = 0.01f;
    memset(&background, 0, sizeof(background));
}
#endif

void VIGUIObject::SetName(const char *newName)
{
    if (newName)
        strncpy(name, newName, 31);
}

void VIGUIObject::SetBGColor(VIColor32F color)
{
    background = color;
}

void VIGUIObject::CleanUp()
{
    m_alphaFillMaterial = -1;
}

void VIGUIObject::SetSize(short newWidth, short newHeight)
{
    width = newWidth;
    height = newHeight;
}

void VIGUIObject::SetButtonPosition(short newX, short newY)
{
    buttonX = newX;
    buttonY = newY;
}

void VIGUIObject::SetImageOffset(short newX, short newY)
{
    imageX = newX;
    imageY = newY;
}

void VIGUIObject::SetAlpha(float newAlpha)
{
    alpha = newAlpha;
    fullAlpha = newAlpha;
}

void VIGUIObject::SetPosition(short newX, short newY)
{
    x = newX;
    left = newX;
    y = newY;
}
