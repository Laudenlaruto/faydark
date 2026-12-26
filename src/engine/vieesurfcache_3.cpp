// srs/VIEESurfCache.

class VIEESurfCache {
public:
    int Init(int base, int size);
    int Clear();
    int f0;
    int f4;
    char unknown8[8];
    int f10;
};

int VIEESurfCache::Init(int base, int size)
{
    f4 = size;
    f0 = base;
    f10 = 0;
    return Clear() < 0 ? -1 : 0;
}
