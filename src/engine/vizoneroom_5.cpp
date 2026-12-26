// srs/VIZoneRoom.

struct VIZoneRoomPass {
    char unknown0[0x10];
    int start;
    int count;
    int material;
    int f1C;
};

class VIZoneRoom {
public:
    int Begin();
    char unknown0[0x4C];
    int current;
    int f50;
    int numVertices;
    int f58;
    VIZoneRoomPass *passes;
    int f60;
    int material;
};

int VIZoneRoom::Begin()
{
    passes[current].material = material;
    passes[current].count = 0;
    passes[current].start = numVertices;
    passes[current].f1C = 0;
    return 0;
}
