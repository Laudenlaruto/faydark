// srs/VIZoneRadialFlora: clearing the three tables.

class VIRadialFloraModel;
class VIRadialFloraDist;
class VIRadialFloraSet;

template <class T> class VIArray {
public:
    int Clear();

    int size;
    T *data;
};

class VIZoneRadialFlora {
public:
    int Clear();

    VIArray<VIRadialFloraModel> models; // 0x00
    VIArray<VIRadialFloraDist> dists;   // 0x08
    VIArray<VIRadialFloraSet> sets;     // 0x10
};

int VIZoneRadialFlora::Clear()
{
    if (models.Clear() < 0 || dists.Clear() < 0)
        return -1;
    if (sets.Clear() < 0)
        return -1;
    return 0;
}
