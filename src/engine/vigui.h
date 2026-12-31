// The GUI of the network screens (srs/VIGUI*): a page of objects, the texts among them, their data, and the builder that reads a page from a file.
#ifndef VIGUI_H
#define VIGUI_H

#include "vicolor.h"
#include "vicontainers.h"
#include "viuiwindow.h"         // VIUITexId, VIAlphaBlendMode; vimath.h: VIVect2I

class VIWnd;
class VIWndGenericRenderer;
class VIGUIDataStore;
class VIGUIObject;

enum ModelType { MODELTYPE_NONE, MODELTYPE_STRING, MODELTYPE_TOGGLE };
enum GUIType { GUITYPE_OBJECT, GUITYPE_TEXT, GUITYPE_TOGGLE, GUITYPE_EDIT, GUITYPE_BUTTON, GUITYPE_COMBOBOX };
enum VIGUISelectEffect {        // what an object does when it is selected
    SELECTEFFECT_NONE,
    SELECTEFFECT_SCROLLLEFT,    // it slides to selectedX
    SELECTEFFECT_FADEALPHA,     // its alpha goes to selectedAlpha
    SELECTEFFECT_FADETO         // its alpha goes to targetAlpha, selected or not
};
enum VIGUITileSet { TILESET_NONE = -1, TILESET_PARCHMENT };
enum VIGUITileType { TILETYPE_NONE, TILETYPE_HORIZ, TILETYPE_VERT, TILETYPE_BOTH };
enum VIGUITextAlignment { ALIGNMENT_LEFT, ALIGNMENT_CENTER };

// What an object shows: a name and a kind, then the value.
class VIGUIDataModel {
public:
    VIGUIDataModel(ModelType type);
    VIGUIDataModel(const char *name, ModelType type);
    void Initialize();
    void SetName(const char *newName);
    const char *GetName();
    void SetModelType(ModelType type);
    ModelType GetModelType();

    char name[32];              // 0x00
    ModelType type;             // 0x20
    virtual ~VIGUIDataModel();  // vtable at 0x24
};

class VIGUIStringDataModel : public VIGUIDataModel {
public:
    VIGUIStringDataModel();
    VIGUIStringDataModel(const char *name);
    void InitializeString();
    virtual ~VIGUIStringDataModel();
    void SetString(const char *newText);
    char *GetString();
    void SetMaxLength(int length);
    int GetMaxLength();

    char *text;                 // 0x28: from malloc
    int limit;                  // 0x2C: -1 for none
};

class VIGUIToggleDataModel : public VIGUIDataModel {
public:
    VIGUIToggleDataModel();
    VIGUIToggleDataModel(const char *name);
    void InitializeToggle();
    virtual ~VIGUIToggleDataModel();
    void SetToggleState(bool on);
    int GetToggleState();
    void Toggle();

    int state;                  // 0x28
};

class VIGUIObject {
public:
    VIGUIObject(const char *newName, GUIType newType, VIWndGenericRenderer *newRenderer, VIGUIDataStore *newStore);
    void Initialize();
    void SetName(const char *newName);
    const char *GetName();
    void SetGUIType(GUIType newType);
    GUIType GetGUIType();
    void SetGUIRenderer(VIWndGenericRenderer *newRenderer);
    void SetGUIDataStore(VIGUIDataStore *newStore);
    VIGUIDataModel *GetDataModel();
    void SetPosition(short newX, short newY);
    short GetX();
    short GetY();
    void SetSelectedX(short newX);
    void SetSize(short newWidth, short newHeight);
    void SetSelectEffect(VIGUISelectEffect newEffect);
    void SetTileSet(VIGUITileSet set);
    void SetTileType(VIGUITileType newType);
    void SetDepthLevel(unsigned char level);
    unsigned char GetDepthLevel();
    void SetSelected(bool on);
    int IsSelected();
    void SetButtonPosition(short newX, short newY);
    short GetButtonX();
    short GetButtonY();
    void SetImageOffset(short newX, short newY);
    short GetImageOffsetX();
    short GetImageOffsetY();
    void SetAlpha(float newAlpha);
    void SetAlphaTarget(float newAlpha);
    void SetSelectedAlpha(float newAlpha);
    void SetAlphaFadeVal(float step);
    void SetBGColor(VIColor32F color);
    void AdjustX();
    void AdjustAlpha();
    void FillRectangle(const VIVect2I *corners, const VIColor32F *color, VIAlphaBlendMode mode);
    bool HasTiles() const { return tileSet != -1; }
    static void CleanUp();

    static int m_alphaFillMaterial;

    char name[32];              // 0x00
    GUIType type;               // 0x20
    VIWndGenericRenderer *renderer;     // 0x24
    VIGUIDataModel *model;      // 0x28
    VIGUIDataStore *store;      // 0x2C
    short x;                    // 0x30
    short y;                    // 0x32
    short targetX;              // 0x34: where it slides to
    short left;                 // 0x36: its x while it is not selected
    short selectedX;            // 0x38
    short width;                // 0x3A
    short height;               // 0x3C
    int effect;                 // 0x40: a VIGUISelectEffect
    int tileSet;                // 0x44: a VIGUITileSet
    int tileType;               // 0x48: a VIGUITileType
    unsigned char depthLevel;   // 0x4C: the page keeps its objects in this order
    VIUITexId texture;          // 0x50
    VIUITexId selectedTexture;  // 0x54
    VIUITexId capTexture;       // 0x58: the ends of a bar
    int image;                  // 0x5C
    int selectedImage;          // 0x60
    int selected;               // 0x64
    short buttonX;              // 0x68
    short buttonY;              // 0x6A
    short imageX;               // 0x6C
    short imageY;               // 0x6E
    float alpha;                // 0x70
    float targetAlpha;          // 0x74
    float normalAlpha;          // 0x78
    float selectedAlpha;        // 0x7C
    float alphaStep;            // 0x80
    VIColor32F background;      // 0x84

    virtual ~VIGUIObject();     // vtable at 0x94
    virtual void SetTexture(VIUITexId newTexture);
    virtual void SetRollTexture(VIUITexId newTexture);
    virtual void SetCapTexture(VIUITexId newTexture);
    virtual void SetTextureID(int id);
    virtual void SetRollTextureID(int id);
    virtual void Render(float time);
    virtual int OnKeyUp(int key);
    virtual int OnKeyDown(int key);     // whether it used the key (VIGUIPage::OnKeyDown)
    virtual int HandleEvent(VIWnd *from, int message, int value, int extra);
};

class VIGUIText : public VIGUIObject {
public:
    VIGUIText(const char *name, VIWndGenericRenderer *renderer, VIGUIDataStore *store);
    VIGUIText(const char *name, GUIType type, VIWndGenericRenderer *renderer, VIGUIDataStore *store);
    virtual ~VIGUIText();
    virtual void Render(float time);
    virtual int OnKeyUp(int key);
    virtual int OnKeyDown(int key);
    virtual int HandleEvent(VIWnd *from, int message, int value, int extra);
    VIGUIStringDataModel *GetStringDataModel();
    char *GetFittedString(const char *string, int width);
    void SetAlignment(VIGUITextAlignment newAlignment);
    void SetTextColor(VIColor32F color);
    VIColor32F GetTextColor();
    void SetRollColor(VIColor32F color);
    VIColor32F GetRollColor();
    void SetEditLabel(const char *newLabel);
    void SetMaxChars(int count);
    void SetShadow(bool on);
    void SetWrapMode(bool on);
    void SetPasswordMode(bool on);
    void SetPassword(int on) { password = on; }
    void SetEllipses(bool on);

    VIColor32F textColor;       // 0x98
    VIColor32F rollColor;       // 0xA8: while it is selected
    int alignment;              // 0xB8: a VIGUITextAlignment
    int wrap;                   // 0xBC
    int password;               // 0xC0
    int maxChars;               // 0xC4: -1 for none
    int shadow;                 // 0xC8
    VIGUIStringDataModel label; // 0xCC: the title of the edit window
    int ellipses;               // 0xFC
    int ellipsesTime;           // 0x100
};

// The objects of a page that can be selected, by column and row.
class VIGUISelectionGrid {
public:
    VIGUISelectionGrid();
    void Init(int newWidth, int newHeight);
    void AddObject(VIGUIObject *object, int x, int y);
    void SelectObject(const char *name);
    VIGUIObject *GetSelectedObject();
    int HandleKeyPress(int key);        // 0 another object is selected, 1 a direction key without effect, 2 another key

    int width;                  // 0x00
    int height;                 // 0x04
    int column;                 // 0x08
    int row;                    // 0x0C
    VIGUIObject ***cells;       // 0x10: [column][row]
    virtual ~VIGUISelectionGrid();      // vtable at 0x14
};

class VIGUIPage {
public:
    VIGUIPage();
    VIGUIPage(const char *newName);
    void InternalInit();
    void Init(VIWndGenericRenderer *newRenderer, int columns, int rows);
    void SetName(const char *newName);
    const char *GetName();
    void Render();
    void AddGUIObject(VIGUIObject *object);
    void AddGUIObject(VIGUIObject *object, int column, int row);
    VIGUIObject *GetObjectByName(const char *name);
    void SelectObject(const char *name);
    void SetSelector(VIGUIObject *object);
    void SetSelectorX(short newX);
    void SetSelectorY(short newY);
    const char *GetStringValue(const char *name);
    void SetStringValue(const char *name, const char *value, bool wide);
    void SetStringValue(const char *name, const unsigned short *value, bool wide);
    bool GetBoolValue(const char *name);
    void SetBoolValue(const char *name, bool value);
    void ClearComboValues(const char *name);
    void AddComboValue(const char *name, const char *value);
    void SetLabelTextColor(const char *name, VIColor32F color);

    char name[64];              // 0x00
    VIList<VIGUIObject *> objects;      // 0x40: by depth level
    VIGUISelectionGrid grid;    // 0x4C
    VIWndGenericRenderer *renderer;     // 0x64
    VIGUIObject *selector;      // 0x68: drawn beside the selected object
    short selectorX;            // 0x6C
    short selectorY;            // 0x6E
    float alpha;                // 0x70
    float alphaStep;            // 0x74

    virtual ~VIGUIPage();       // vtable at 0x78
    virtual void OnKeyUp(int key);
    virtual void OnKeyDown(int key);
    virtual void OnMessage(VIWnd *from, int message, int value, int extra);
};

// Reads a page from its description; what it is at while it reads.
class VIGUIPageBuilder {
public:
    VIGUIPageBuilder(VIWndGenericRenderer *newRenderer);
    VIGUIPage *BuildPageFromFile(const char *name);
    VIGUIPage *BuildPageFromBuffer(const char *buffer, int length);
    void SetCurrentGUIPage(VIGUIPage *newPage);
    VIGUIPage *GetCurrentGUIPage();
    void SetCurrentGUIObject(VIGUIObject *newObject);
    VIGUIObject *GetCurrentGUIObject();
    VIWndGenericRenderer *GetGenericRenderer();

    VIGUIPage *page;            // 0x00
    VIGUIObject *object;        // 0x04
    VIWndGenericRenderer *renderer;     // 0x08
};

#endif
