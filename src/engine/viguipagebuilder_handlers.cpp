// VIGUIPageBuilder: what the tags of a page's description make, one handler for every kind of object. The classes are partial.

// The library's operator for everything that has an operator==.
template <class T> inline bool operator!=(const T &a, const T &b)
{
    return !(a == b);
}

extern "C" {
int strcmp(const char *a, const char *b);
int strcasecmp(const char *a, const char *b);
int atoi(const char *text);
int printf(const char *format, ...);
int sprintf(char *to, const char *format, ...);
void free(void *p);
}

void *operator new(unsigned int size) throw();

enum VIXMLCallbackType { XML_BEGIN, XML_END };
enum GUIType { GUITYPE_OBJECT, GUITYPE_TEXT, GUITYPE_TOGGLE, GUITYPE_EDIT, GUITYPE_BUTTON, GUITYPE_COMBOBOX };

class VIUI;
class VIWndGenericRenderer;
class VIGUIPage;
class VIXMLHandler;

class VIXMLCallbackData {
public:
    const char *GetTagName();
    VIXMLCallbackType GetCallbackType();
    VIXMLHandler *GetXMLHandler();
    void *GetClientData();
    char *GetAttribute(const char *name);
    int GetIntegerAttribute(const char *name, int missing);

    int unknown[5];
};

class VIXMLHandler {
public:
    void PushXMLCallbackFunction(void (*handler)(VIXMLCallbackData data));
    void PopXMLCallbackFunction();
};

class VIWnd {
public:
    static VIUI *mUI;
};

class VIGUIObject {
public:
    GUIType GetGUIType();
    int GetButtonX();
    int GetButtonY();

    int unknown0[37];
    virtual ~VIGUIObject();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void SetTexture(int texture);
};

class VIGUIComboBox : public VIGUIObject {
public:
    void AddOption(char *text);
    void SetPopupSize(int width, int height);
};

class VIGUIPage {
public:
    VIGUIPage();
    void Init(VIWndGenericRenderer *renderer, int columns, int rows);
    void AddGUIObject(VIGUIObject *object);
    void AddGUIObject(VIGUIObject *object, int column, int row);

    int unknown[31];
};

class VIGUIPageBuilder {
public:
    VIGUIPage *GetCurrentGUIPage();
    void SetCurrentGUIPage(VIGUIPage *page);
    VIGUIObject *GetCurrentGUIObject();
    VIWndGenericRenderer *GetGenericRenderer();
};

extern char *VIGUIStateCodes[56];

char *FilterTokens(VIUI *ui, const char *text);
void ObjectXMLHandler(VIXMLCallbackData data);
void TextXMLHandler(VIXMLCallbackData data);
void PageXMLHandler(VIXMLCallbackData data);

int GetTextureID(const char *name)
{
    if (!name)
        return 0;
    int texture;
    if (strcmp(name, "DarkTile") == 0)
        texture = 91;
    else if (strcmp(name, "BlueTile") == 0)
        texture = 32;
    else if (strcasecmp(name, "GrayTile") == 0)
        texture = 51;
    else if (strcasecmp(name, "MetalTopTile") == 0)
        texture = 37;
    else if (strcasecmp(name, "TitleTile") == 0)
        texture = 34;
    else if (strcasecmp(name, "MetalLeftTile") == 0)
        texture = 42;
    else if (strcasecmp(name, "Scrollwork") == 0)
        texture = 4;
    else if (strcasecmp(name, "BluePointerR") == 0)
        texture = 89;
    else if (strcasecmp(name, "BluePointerL") == 0)
        texture = 88;
    else if (strcasecmp(name, "BluePointerU") == 0)
        texture = 90;
    else if (strcasecmp(name, "BluePointerD") == 0)
        texture = 87;
    else if (strcasecmp(name, "LoginBarTop") == 0)
        texture = 163;
    else if (strcasecmp(name, "LoginBarVert") == 0)
        texture = 161;
    else if (strcasecmp(name, "LoginBarBott") == 0)
        texture = 162;
    else if (strcasecmp(name, "LoginBarTop") == 0)
        texture = 163;
    else if (strcasecmp(name, "TopBlueGem") == 0)
        texture = 145;
    else if (strcasecmp(name, "TopRedGem") == 0)
        texture = 144;
    else if (strcasecmp(name, "BottomBlueGem") == 0)
        texture = 147;
    else if (strcasecmp(name, "BottomRedGem") == 0)
        texture = 146;
    else if (strcasecmp(name, "LoginParchScroll") == 0)
        texture = 143;
    else if (strcasecmp(name, "LoginPlaqueLeft") == 0)
        texture = 148;
    else if (strcasecmp(name, "LoginPlaqueTile") == 0)
        texture = 167;
    else if (strcasecmp(name, "ParchIndentCap") == 0)
        texture = 141;
    else if (strcasecmp(name, "ParchIndentTile") == 0)
        texture = 150;
    else if (strcasecmp(name, "DarkTile") == 0)
        texture = 91;
    else if (strcasecmp(name, "TargetCap") == 0)
        texture = 25;
    else if (strcasecmp(name, "TargetTile") == 0)
        texture = 26;
    else if (strcasecmp(name, "StationX") == 0)
        texture = 173;
    else if (strcasecmp(name, "StationSqr") == 0)
        texture = 174;
    else if (strcasecmp(name, "StationTri") == 0)
        texture = 175;
    else if (strcasecmp(name, "StationCir") == 0)
        texture = 176;
    else if (strcasecmp(name, "TextCapL") == 0)
        texture = 177;
    else if (strcasecmp(name, "TextCapR") == 0)
        texture = 178;
    else if (strcasecmp(name, "TextTile") == 0)
        texture = 179;
    else if (strcasecmp(name, "CBox") == 0)
        texture = 180;
    else if (strcasecmp(name, "CBoxCheck") == 0)
        texture = 181;
    else if (strcasecmp(name, "ButtonCapL") == 0)
        texture = 182;
    else if (strcasecmp(name, "ButtonCapR") == 0)
        texture = 183;
    else if (strcasecmp(name, "ButtonTile") == 0)
        texture = 184;
    else {
        printf("!!Warning: using numeric text id %s\n", name);
        texture = atoi(name);
    }
    return texture;
}

void ButtonXMLHandler(VIXMLCallbackData data)
{
    VIGUIPageBuilder *builder = (VIGUIPageBuilder *)data.GetClientData();
    if (!builder)
        return;
    VIXMLHandler *handler = data.GetXMLHandler();
    if (!handler)
        return;
    const char *tag = data.GetTagName();
    if (!tag)
        return;
    VIGUIObject *object = builder->GetCurrentGUIObject();
    if (!object)
        return;
    GUIType type = object->GetGUIType();
    if (type != GUITYPE_BUTTON)
        return;
    if (data.GetCallbackType() == XML_BEGIN) {
        TextXMLHandler(data);
    } else if (data.GetCallbackType() == XML_END) {
        if (strcasecmp(tag, "Button") == 0) {
            handler->PopXMLCallbackFunction();
            VIGUIPage *page = builder->GetCurrentGUIPage();
            if (page) {
                int x = object->GetButtonX();
                int y = object->GetButtonY();
                if (x == -1 || y == -1)
                    page->AddGUIObject(object);
                else
                    page->AddGUIObject(object, x, y);
            }
        }
    }
}

void ComboXMLHandler(VIXMLCallbackData data)
{
    VIGUIPageBuilder *builder = (VIGUIPageBuilder *)data.GetClientData();
    if (!builder)
        return;
    builder->GetGenericRenderer();
    VIUI *ui = VIWnd::mUI;
    VIXMLHandler *handler = data.GetXMLHandler();
    if (!handler)
        return;
    const char *tag = data.GetTagName();
    if (!tag)
        return;
    VIGUIComboBox *combo = (VIGUIComboBox *)builder->GetCurrentGUIObject();
    if (!combo)
        return;
    GUIType type = combo->GetGUIType();
    if (type != GUITYPE_COMBOBOX)
        return;
    if (data.GetCallbackType() == XML_BEGIN) {
        if (strcasecmp(tag, "Option") == 0) {
            char *name = data.GetAttribute("name");
            int low = data.GetIntegerAttribute("minRange", 0);
            int high = data.GetIntegerAttribute("maxRange", 0);
            char *range = data.GetAttribute("namedRange");
            if (name) {
                combo->AddOption(FilterTokens(ui, name));
                free(name);
            }
            if (high != low) {
                for (int i = low; i <= high; i++) {
                    char number[16];
                    sprintf(number, "%i", i);
                    combo->AddOption(number);
                }
            }
            if (range && strcasecmp(range, "states") == 0) {
                for (int i = 0; VIGUIStateCodes[i]; i++)
                    combo->AddOption(VIGUIStateCodes[i]);
            }
        } else if (strcasecmp(tag, "PopupSize") == 0) {
            int width = data.GetIntegerAttribute("width", -1);
            int height = data.GetIntegerAttribute("height", 75);
            combo->SetPopupSize(width, height);
        }
    } else if (data.GetCallbackType() == XML_END) {
        if (strcasecmp(tag, "ComboBox") == 0) {
            handler->PopXMLCallbackFunction();
            VIGUIPage *page = builder->GetCurrentGUIPage();
            if (page) {
                int x = combo->GetButtonX();
                int y = combo->GetButtonY();
                if (x != -1 && y != -1)
                    page->AddGUIObject(combo, x, y);
                else
                    page->AddGUIObject(combo);
            }
            return;
        }
    }
    TextXMLHandler(data);
}

void ToggleXMLHandler(VIXMLCallbackData data)
{
    VIGUIPageBuilder *builder = (VIGUIPageBuilder *)data.GetClientData();
    if (!builder)
        return;
    VIXMLHandler *handler = data.GetXMLHandler();
    if (!handler)
        return;
    const char *tag = data.GetTagName();
    if (!tag)
        return;
    VIGUIObject *object = builder->GetCurrentGUIObject();
    if (!object)
        return;
    GUIType type = object->GetGUIType();
    if (type != GUITYPE_TOGGLE)
        return;
    if (data.GetCallbackType() == XML_BEGIN) {
        if (strcasecmp(tag, "ToggleImage") == 0) {
            char *image = data.GetAttribute("imageType");
            if (image) {
                object->SetTexture(GetTextureID(image));
                free(image);
            }
            return;
        }
    } else if (data.GetCallbackType() == XML_END) {
        if (strcasecmp(tag, "Toggle") == 0) {
            handler->PopXMLCallbackFunction();
            VIGUIPage *page = builder->GetCurrentGUIPage();
            if (!page)
                return;
            int x = object->GetButtonX();
            int y = object->GetButtonY();
            if (x == -1 || y == -1)
                page->AddGUIObject(object);
            else
                page->AddGUIObject(object, x, y);
        }
    }
    ObjectXMLHandler(data);
}

void TopLevelXMLHandler(VIXMLCallbackData data)
{
    VIGUIPageBuilder *builder = (VIGUIPageBuilder *)data.GetClientData();
    if (builder) {
        VIXMLHandler *handler = data.GetXMLHandler();
        if (handler) {
            const char *tag = data.GetTagName();
            if (tag) {
                if (data.GetCallbackType() == XML_BEGIN) {
                    if (strcasecmp(tag, "PS2GUIPage") == 0) {
                        VIGUIPage *page = new VIGUIPage;
                        builder->SetCurrentGUIPage(page);
                        int columns = data.GetIntegerAttribute("gridWidth", 0);
                        int rows = data.GetIntegerAttribute("gridHeight", 0);
                        page->Init(builder->GetGenericRenderer(), columns, rows);
                        handler->PushXMLCallbackFunction(PageXMLHandler);
                    }
                } else {
                    data.GetCallbackType();
                }
            }
        }
    }
}
