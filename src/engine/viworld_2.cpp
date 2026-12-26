// srs/VIWorld.

class VIWorld {
public:
    int IsEmpty();
    char unknown0[0x34];
    int f34;
    int f38;
    int f3C;
};

int VIWorld::IsEmpty()
{
    if (!f34 && !f3C)
        return 1;
    return 0;
}
