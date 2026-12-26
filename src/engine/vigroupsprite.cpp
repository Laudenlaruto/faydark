// srs/VIGroupSprite.

struct VIVect3 {
    float x, y, z;
};

class VIMatrix44 {
public:
    void Transform(const VIVect3 &position, float scale, const VIVect3 &hpr);
};

struct VIGroupMember {
    VIVect3 position;
    float scale;
    VIVect3 hpr;
    int unknown1C;
};

class VIGroupSprite {
public:
    int CalcMemberTransform(int member, VIMatrix44 &matrix);
    char unknown0[0x48];
    VIGroupMember members[1];
};

int VIGroupSprite::CalcMemberTransform(int member, VIMatrix44 &matrix)
{
    matrix.Transform(members[member].position, members[member].scale, members[member].hpr);
    return 0;
}
