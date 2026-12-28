// srs/VIGUIPage: constructors. The classes are partial.

template <class T> class VIList {
public:
    VIList();

    char pad[0xC];
};

class VIGUIObject;

class VIGUISelectionGrid {
public:
    VIGUISelectionGrid() { cells = 0; column = 0; row = 0; }

    int width;                      // 0x00
    int height;                     // 0x04
    int column;                     // 0x08
    int row;                        // 0x0C
    VIGUIObject ***cells;           // 0x10
    virtual ~VIGUISelectionGrid();
};

class VIGUIPageData {
public:
    char pad0[0x40];
};

class VIGUIPage {
public:
    VIGUIPage();
    VIGUIPage(const char *name);
    int InternalInit();
    int SetName(const char *name);

    char pad0[0x40];
    VIList<VIGUIObject *> objects;  // 0x40
    VIGUISelectionGrid grid;        // 0x4C
    char pad64[0x78 - 0x64];
    virtual ~VIGUIPage();           // 0x78
};

VIGUIPage::VIGUIPage()
{
    InternalInit();
}

VIGUIPage::VIGUIPage(const char *name)
{
    InternalInit();
    SetName(name);
}
