// srs/VIZoneRadialFlora.

class VIZoneRadialFlora {
public:
    int Init();
    int Clear();
};

int VIZoneRadialFlora::Init()
{
    return Clear() < 0 ? -1 : 0;
}
