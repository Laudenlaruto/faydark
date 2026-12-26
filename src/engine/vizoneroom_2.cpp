// srs/VIZoneRoom.

class VIZoneRoom {
public:
    int CalcDataSize();
    char unknown0[0x50];
    int count50;
    int unknown54;
    int count58;
    int f5C;
    int f60;
    char unknown64[0x70 - 0x64];
    int size;
};

int VIZoneRoom::CalcDataSize()
{
    f5C = 0;
    f60 = count50 * 32;
    size = count50 * 32 + count58 * 12;
    return 0;
}
