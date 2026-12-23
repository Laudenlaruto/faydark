// Small accessors of srs/VIZoneRoom. The classes are partial: only the members these functions touch.

class VIZoneRoom {
public:
    int DestRoom(int a0);

    char pad0[0x64 - 0x0];
    int f64;
};

int VIZoneRoom::DestRoom(int a0)
{
    f64 = a0;
    return 0;
}
