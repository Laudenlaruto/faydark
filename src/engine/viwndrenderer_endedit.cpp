// VIWndGenericRenderer::EndEdit.

extern "C" int printf(const char *, ...);

class VIWnd {
public:
    void RemoveChild(VIWnd *child);

    char pad0[0x1C];
    int f1C;                    // 0x1C
};

class VIWndEdit : public VIWnd {
public:
    char pad20[0x1A8 - 0x20];
    unsigned short *mText;      // 0x1A8
};

class VIWndGenericRenderer {
public:
    const unsigned short *EndEdit();

    char pad0[0x58C];
    VIWnd *mEditParent;
    VIWndEdit mEdit;
};

// Ends the editing and returns the text.
const unsigned short *VIWndGenericRenderer::EndEdit()
{
    if (!mEditParent) {
        unsigned short empty[1];
        empty[0] = 0;
        printf("EndEdit() : not in edit mode!\n");
        return empty;
    }
    VIWndEdit *edit = &mEdit;
    edit->f1C = 0;
    mEditParent->RemoveChild(edit);
    mEditParent = 0;
    return edit->mText;
}
