// VIUI::ReloadWords.

extern "C" int printf(const char *fmt, ...);

class VIStringTable {
public:
    void Unload();
    int Load(const char *path);
};

class VIUI : public VIStringTable {
public:
    int ReloadWords();

    char pad0[0x30];
    int f34;
};

int VIUI::ReloadWords()
{
    Unload();
    f34 = 0;
    if (Load("data\\words.txt") < 0)
        return -1;
    printf("WORDS.TXT read from disc.\n");
    return 0;
}
