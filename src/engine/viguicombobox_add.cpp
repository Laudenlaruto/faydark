// srs/VIGUIComboBox: adding an option. Partial classes.

extern "C" char *__wrap_strdup(const char *s);

template <class T> class VIList {
public:
    int Add(const T &item);
    int Size() const;
    char unknown0[0xC];
};

class VIGUIComboBox {
public:
    void AddOption(char *name);
    int SetValue(int value);

    char pad0[0x104];
    VIList<char *> options;         // 0x104
    char pad110[0x128 - 0x110];
    int selectFirst;                // 0x128
};

void VIGUIComboBox::AddOption(char *name)
{
    if (name) {
        char *copy = __wrap_strdup(name);
        if (copy)
            options.Add(copy);
        if (selectFirst && options.Size() == 1)
            SetValue(0);
    }
}
