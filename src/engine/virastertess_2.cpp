// srs/VIRasterTess.

struct VITessVertex;

class VIRasterTess {
public:
    int Tessellate(int count, VITessVertex *vertices);
    void Tessellate(int depth, int count, VITessVertex *vertices);
    char unknown0[0x300];
    int f300;
    char unknown304[0xF44 - 0x304];
    int fF44;
};

int VIRasterTess::Tessellate(int count, VITessVertex *vertices)
{
    f300 = -1;
    fF44 = 0;
    Tessellate(0, count, vertices);
    return 0;
}
