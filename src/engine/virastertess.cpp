// srs/VIRasterTess.

class VIRasterTess {
public:
    int Init();
    void InitTree();
    char unknown0[0x300];
    int f300;
    char unknown304[0xF44 - 0x304];
    int fF44;
};

int VIRasterTess::Init()
{
    f300 = -1;
    fF44 = 0;
    InitTree();
    return 0;
}
