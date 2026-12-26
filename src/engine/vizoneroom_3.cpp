// srs/VIZoneRoom.

class VIZoneRoom {
public:
    int End();
    void CalcPortalPlane(int portal);
    char unknown0[0x4C];
    int portal;
};

int VIZoneRoom::End()
{
    CalcPortalPlane(portal);
    portal++;
    return 0;
}
