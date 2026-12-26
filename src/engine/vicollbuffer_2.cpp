// srs/VICollBuffer.

extern "C" float powf(float x, float y);

class VICollBuffer {
public:
    int SetPacking(int packing);
    char unknown0[0x10];
    float scale;
};

int VICollBuffer::SetPacking(int packing)
{
    scale = 1.0f / powf(2.0f, (float)packing);
    return 0;
}
