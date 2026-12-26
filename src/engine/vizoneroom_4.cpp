// srs/VIZoneRoom.

class VIZoneRoom {
public:
    int Allocate();
    char unknown0[0x70];
    int size;
    char *data;
};

int VIZoneRoom::Allocate()
{
    if (size) {
        data = new char[size];
        if (!data)
            return -1;
    }
    return 0;
}
