// srs/VIGameOptions: reading the options from the memory card.

extern "C" void *memset(void *dst, int c, unsigned int n);
int VIMemCardReadFile(const char *name, void *buffer, int size);

extern const char D_011C3EE8[]; // "game.opt"

class VIGameOptions {
public:
    int Load();
    void SetDefaults();

    int version;                    // 0x00
    char pad4[0x3FC - 4];
    int magic;                      // 0x3FC
};

int VIGameOptions::Load()
{
    memset(this, 0, sizeof(*this));
    int result = VIMemCardReadFile(D_011C3EE8, this, sizeof(*this));
    if (result < 0) {
        SetDefaults();
        return result;
    }
    if (result < 0x400) {
        SetDefaults();
        return -1;
    }
    if (version != 0 || magic != 0x1234567)
        SetDefaults();
    return 0;
}
