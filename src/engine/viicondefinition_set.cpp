// VIIconDefinition: the picture of a file on the memory card. The class is partial.

extern "C" char *strcpy(char *to, const char *from);

class VIIconDefinition {
public:
    void SetIcon(void *data, int size);

    char pad0[260];
    char view[64];              // 0x104
    char copy[64];              // 0x144
    char erase[64];             // 0x184
    char pad1C4[964 - 452];
    void *iconData;             // 0x3C4
    int iconSize;               // 0x3C8
};

void VIIconDefinition::SetIcon(void *data, int size)
{
    iconData = data;
    iconSize = size;
    strcpy(view, "static.ico");
    strcpy(copy, "static.ico");
    strcpy(erase, "static.ico");
}
