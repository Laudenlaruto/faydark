// VIPrimBuffer: how its numbers are packed. The class is partial.

extern "C" float powf(float x, float y);

class VIPrimBuffer {
public:
    int Unlock();
    int SetPacking(int positionBits, int normalBits, int uvBits);

    int unknown0[2];
    int type;                   // 0x08
    int locked;                 // 0x0C
    int unknown10[8];
    float positionScale;        // 0x30
    float normalScale;          // 0x34
    float uvScale;              // 0x38
    float colorScale;           // 0x3C
};

int VIPrimBuffer::Unlock()
{
    if (!locked)
        return -1;
    switch (type) {
    case 2:
        colorScale = 1.0f / 128.0f;
        break;
    case 4:
        colorScale = 1.0f / 128.0f;
        break;
    case 5:
        colorScale = 1.0f / 127.0f;
        break;
    case 8:
        uvScale = 1.0f / 128.0f;
        colorScale = 1.0f / 128.0f;
        break;
    default:
        colorScale = 1.0f;
        break;
    }
    locked = 0;
    return 0;
}

int VIPrimBuffer::SetPacking(int positionBits, int normalBits, int uvBits)
{
    positionScale = 1.0f / powf(2.0f, positionBits);
    normalScale = 1.0f / powf(2.0f, normalBits);
    uvScale = 1.0f / powf(2.0f, uvBits);
    return 0;
}
