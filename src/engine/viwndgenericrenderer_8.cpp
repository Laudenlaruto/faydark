// srs/VIWndGenericRenderer.

class VIGUIPage;

template <class T> class VIList {
public:
    int Begin() const;
    int Insert(const T &value, int where);
    char unknown0[0xC];
};

class VIWndGenericRenderer {
public:
    void AddPage(VIGUIPage *page);
    char unknown0[0x28];
    VIList<VIGUIPage *> pages;
    VIGUIPage *current;
};

void VIWndGenericRenderer::AddPage(VIGUIPage *page)
{
    if (page) {
        pages.Insert(page, pages.Begin());
        current = page;
    }
}
