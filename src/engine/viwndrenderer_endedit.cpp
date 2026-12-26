#ifdef NONMATCHING
// not yet matching
// VIWndGenericRenderer::EndEdit.

extern "C" int printf(const char *, ...);

class VIWnd {
public:
    void RemoveChild(VIWnd *child);
};

class VIWndEdit : public VIWnd {
public:
    char pad0[0x1C];
    int f1C;
    char pad20[0x1A8 - 0x20];
    unsigned short *mText;
};

class VIWndGenericRenderer {
public:
    const unsigned short *EndEdit();

    char pad0[0x58C];
    VIWnd *mEditParent;
    VIWndEdit mEdit;
};

const unsigned short *VIWndGenericRenderer::EndEdit()
{
    if (!mEditParent) {
        unsigned short empty[1];
        empty[0] = 0;
        printf("EndEdit() : not in edit mode!\n");
        return empty;
    }
    mEditParent->RemoveChild(&mEdit);
    mEdit.f1C = 0;
    mEditParent = 0;
    return mEdit.mText;
}
#endif
