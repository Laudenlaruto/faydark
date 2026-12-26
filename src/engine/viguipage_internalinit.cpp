// VIGUIPage::InternalInit.

extern "C" void *memset(void *s, int c, unsigned int n);

class VIGUIPage {
public:
    void InternalInit();

    char mData[0x40];
    char pad40[0x64 - 0x40];
    int f64;
    int f68;
    short f6C;
    short f6E;
    float f70;
    float f74;
};

#ifdef NONMATCHING
// needs -G0: the float literal goes gp-relative under -G8
void VIGUIPage::InternalInit()
{
    memset(this, 0, 0x40);
    f64 = 0;
    f68 = 0;
    f6C = -1;
    f6E = -1;
    f70 = 1.0f;
    f74 = 0.03f;
}
#endif
