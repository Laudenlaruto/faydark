// Small members of srs/VIGUIText. The class is partial: only the members these functions touch.

class VIGUIStringDataModel {
public:
    void SetString(const char *a0);
};

class VIGUIText {
public:
    void SetMaxChars(int a0);
    void SetEditLabel(const char *a0);

    char pad0[0x98 - 0x0];
    char f98[0x20];
    char padB8[0xC4 - 0xB8];
    int fC4;
    char padC8[0xCC - 0xC8];
    char fCC;
};

void VIGUIText::SetMaxChars(int a0)
{
    if (a0 >= -1) {
        fC4 = a0;
    }
}

void VIGUIText::SetEditLabel(const char *a0)
{
    if (a0)
        ((VIGUIStringDataModel *)&fCC)->SetString(a0);
}
