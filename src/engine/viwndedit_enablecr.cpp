// VIWndEdit carriage return key.
extern unsigned char sKeyMap[];

class VIWndEdit {
public:
    char pad0[0x1B8];
    int enableCr;       // 0x1B8
    void EnableCr(int on);
};

void VIWndEdit::EnableCr(int on)
{
    unsigned char *keys = sKeyMap;
    enableCr = on;
    if (on)
        keys[0x40] = 6;
    else
        keys[0x40] = 0;
}
