// VIColorBuffer: giving its memory back. The class is partial.

class VIColorBuffer {
public:
    int Clear();

    int unknown0[2];
    int f8;                     // 0x08
    int fC;                     // 0x0C: -1 for none
    int f10[9];                 // 0x10
    char *data;                 // 0x34
};

int VIColorBuffer::Clear()
{
    if (data)
        delete[] data;
    f8 = 0;
    fC = -1;
    f10[0] = 0;
    f10[1] = 0;
    f10[2] = 0;
    f10[3] = 0;
    f10[4] = 0;
    f10[5] = 0;
    f10[6] = 0;
    f10[7] = 0;
    f10[8] = 0;
    data = 0;
    return 0;
}
