// VIGUI* one-field accessors (8-byte functions). All match with tools/match.py, but they live at
// 0x010xxxxx, outside the .text section tools/gen_config.py can link C++ into, so they are not
// listed in config/decompiled.txt yet.
class VIWnd;
class VIWndGenericRenderer;
class VIGUIDataStore;
class VIGUITexture;
class VIGUIPage;
class VIGUIObject;
enum GUIType { GUIType_0 };
enum VIGUISelectEffect { VIGUISelectEffect_0 };
enum VIGUITileSet { VIGUITileSet_0 };
enum VIGUITileType { VIGUITileType_0 };
enum VIUITexId { VIUITexId_0 };
enum VIGUITextAlignment { VIGUITextAlignment_0 };

class VIGUITextureSet {
public:
    VIGUITextureSet();
    void AddTexture(VIGUITexture *tex, unsigned char n);
    VIGUITexture *GetCurrentTexture();
};
VIGUITextureSet::VIGUITextureSet() {}
void VIGUITextureSet::AddTexture(VIGUITexture *tex, unsigned char n) {}
VIGUITexture *VIGUITextureSet::GetCurrentTexture() { return 0; }

class VIGUIText {
public:
    char pad000[0x28];
    void *stringDataModel;      // 0x28
    char pad02C[0xB8 - 0x2C];
    int alignment;              // 0xB8
    int wrapMode;               // 0xBC
    int passwordMode;           // 0xC0
    char padC4[0xC8 - 0xC4];
    int shadow;                 // 0xC8
    char padCC[0xFC - 0xCC];
    int ellipses;               // 0xFC

    void SetEllipses(bool b);
    void SetPasswordMode(bool b);
    void *GetStringDataModel();
    int OnKeyUp(int key);
    void SetShadow(bool b);
    void SetAlignment(VIGUITextAlignment a);
    void SetWrapMode(bool b);
};
void VIGUIText::SetEllipses(bool b) { ellipses = b; }
void VIGUIText::SetPasswordMode(bool b) { passwordMode = b; }
void *VIGUIText::GetStringDataModel() { return stringDataModel; }
int VIGUIText::OnKeyUp(int key) { return 0; }
void VIGUIText::SetShadow(bool b) { shadow = b; }
void VIGUIText::SetAlignment(VIGUITextAlignment a) { alignment = a; }
void VIGUIText::SetWrapMode(bool b) { wrapMode = b; }

class VIGUIObject {
public:
    char pad000[0x20];
    int guiType;                // 0x20
    VIWndGenericRenderer *renderer; // 0x24
    void *dataModel;            // 0x28
    VIGUIDataStore *dataStore;  // 0x2C
    short x;                    // 0x30
    short y;                    // 0x32
    char pad034[0x38 - 0x34];
    short selectedX;            // 0x38
    char pad03A[0x40 - 0x3A];
    int selectEffect;           // 0x40
    int tileSet;                // 0x44
    int tileType;               // 0x48
    unsigned char depthLevel;   // 0x4C
    char pad04D[0x50 - 0x4D];
    int texture;                // 0x50
    int rollTexture;            // 0x54
    int capTexture;             // 0x58
    int textureID;              // 0x5C
    int rollTextureID;          // 0x60
    int selected;               // 0x64
    short buttonX;              // 0x68
    short buttonY;              // 0x6A
    char pad06C[0x6E - 0x6C];
    short imageOffsetX;         // 0x6E
    char pad070[0x74 - 0x70];
    float alphaTarget;          // 0x74
    char pad078[0x7C - 0x78];
    float selectedAlpha;        // 0x7C
    float alphaFadeVal;         // 0x80

    void SetGUIType(GUIType t);
    GUIType GetGUIType();
    void SetGUIRenderer(VIWndGenericRenderer *r);
    void SetGUIDataStore(VIGUIDataStore *d);
    void SetAlphaFadeVal(float f);
    VIGUIObject *GetName();
    void SetSelectedX(short v);
    void SetSelectEffect(VIGUISelectEffect e);
    short GetX();
    short GetY();
    void SetTileSet(VIGUITileSet t);
    void SetTileType(VIGUITileType t);
    short GetButtonX();
    short GetButtonY();
    short GetImageOffsetX();
    short GetImageOffsetY();
    void SetDepthLevel(unsigned char d);
    unsigned char GetDepthLevel();
    void SetTexture(VIUITexId t);
    void SetRollTexture(VIUITexId t);
    void SetCapTexture(VIUITexId t);
    void SetTextureID(int id);
    void SetRollTextureID(int id);
    void SetAlphaTarget(float f);
    void SetSelectedAlpha(float f);
    void *GetDataModel();
    void SetSelected(bool b);
    int IsSelected();
    void OnKeyUp(int key);
    void OnKeyDown(int key);
    int HandleEvent(VIWnd *w, int a, int b, int c);
};
void VIGUIObject::SetGUIType(GUIType t) { guiType = t; }
GUIType VIGUIObject::GetGUIType() { return (GUIType)guiType; }
void VIGUIObject::SetGUIRenderer(VIWndGenericRenderer *r) { renderer = r; }
void VIGUIObject::SetGUIDataStore(VIGUIDataStore *d) { dataStore = d; }
void VIGUIObject::SetAlphaFadeVal(float f) { alphaFadeVal = f; }
VIGUIObject *VIGUIObject::GetName() { return this; }
void VIGUIObject::SetSelectedX(short v) { selectedX = v; }
void VIGUIObject::SetSelectEffect(VIGUISelectEffect e) { selectEffect = e; }
short VIGUIObject::GetX() { return x; }
short VIGUIObject::GetY() { return y; }
void VIGUIObject::SetTileSet(VIGUITileSet t) { tileSet = t; }
void VIGUIObject::SetTileType(VIGUITileType t) { tileType = t; }
short VIGUIObject::GetButtonX() { return buttonX; }
short VIGUIObject::GetButtonY() { return buttonY; }
short VIGUIObject::GetImageOffsetX() { return imageOffsetX; }
short VIGUIObject::GetImageOffsetY() { return imageOffsetX; }
void VIGUIObject::SetDepthLevel(unsigned char d) { depthLevel = d; }
unsigned char VIGUIObject::GetDepthLevel() { return depthLevel; }
void VIGUIObject::SetTexture(VIUITexId t) { texture = t; }
void VIGUIObject::SetRollTexture(VIUITexId t) { rollTexture = t; }
void VIGUIObject::SetCapTexture(VIUITexId t) { capTexture = t; }
void VIGUIObject::SetTextureID(int id) { textureID = id; }
void VIGUIObject::SetRollTextureID(int id) { rollTextureID = id; }
void VIGUIObject::SetAlphaTarget(float f) { alphaTarget = f; }
void VIGUIObject::SetSelectedAlpha(float f) { selectedAlpha = f; }
void *VIGUIObject::GetDataModel() { return dataModel; }
void VIGUIObject::SetSelected(bool b) { selected = b; }
int VIGUIObject::IsSelected() { return selected; }
void VIGUIObject::OnKeyUp(int key) {}
void VIGUIObject::OnKeyDown(int key) {}
int VIGUIObject::HandleEvent(VIWnd *w, int a, int b, int c) { return 0; }

class VIGUIPageBuilder {
public:
    VIGUIPage *page;            // 0x0
    VIGUIObject *object;        // 0x4
    VIWndGenericRenderer *renderer; // 0x8

    void SetCurrentGUIPage(VIGUIPage *p);
    VIGUIPage *GetCurrentGUIPage();
    VIWndGenericRenderer *GetGenericRenderer();
    void SetCurrentGUIObject(VIGUIObject *o);
    VIGUIObject *GetCurrentGUIObject();
};
void VIGUIPageBuilder::SetCurrentGUIPage(VIGUIPage *p) { page = p; }
VIGUIPage *VIGUIPageBuilder::GetCurrentGUIPage() { return page; }
VIWndGenericRenderer *VIGUIPageBuilder::GetGenericRenderer() { return renderer; }
void VIGUIPageBuilder::SetCurrentGUIObject(VIGUIObject *o) { object = o; }
VIGUIObject *VIGUIPageBuilder::GetCurrentGUIObject() { return object; }

class VIGUIPage {
public:
    char pad000[0x6C];
    short selectorX;            // 0x6C
    short selectorY;            // 0x6E

    VIGUIPage *GetName();
    void SetSelectorX(short v);
    void SetSelectorY(short v);
};
VIGUIPage *VIGUIPage::GetName() { return this; }
void VIGUIPage::SetSelectorX(short v) { selectorX = v; }
void VIGUIPage::SetSelectorY(short v) { selectorY = v; }
