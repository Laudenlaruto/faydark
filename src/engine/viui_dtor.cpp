// VIUI and VIWorld destructors.

class VIWorldRegion;
class VIZone;

template <class T>
class VIArray {
public:
    ~VIArray();

    char pad[8];
};

class VIStringTable {
public:
    ~VIStringTable();

    char pad[0x10];
};

class VIWorldTree {
public:
    ~VIWorldTree();

    char pad[0x14];
};

class VIUI {
public:
    ~VIUI();

    VIStringTable mTable0;
    VIStringTable mTable1;
    VIStringTable mTable2;
};

class VIWorld {
public:
    ~VIWorld();

    char pad0[0x34];
    VIWorldTree mTree;
    VIArray<VIZone> mZones;
    VIArray<VIWorldRegion> mRegions;
};

VIUI::~VIUI()
{
}

VIWorld::~VIWorld()
{
}
