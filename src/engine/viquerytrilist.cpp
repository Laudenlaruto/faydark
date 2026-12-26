// srs/VIQueryTriList.

class VIPlane;

class VIBBox {
public:
    int StoreOutward(VIPlane *planes) const;
};

class VIQueryTriList {
public:
    int Volume(const VIBBox &box);
    char unknown0[0x2C];
    char planes[1];
};

int VIQueryTriList::Volume(const VIBBox &box)
{
    return box.StoreOutward((VIPlane *)planes);
}
