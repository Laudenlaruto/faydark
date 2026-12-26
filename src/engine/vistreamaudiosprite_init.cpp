// VIStreamAudioSprite::Init.

struct VIVect3 {
    float x;
    float y;
    float z;

    VIVect3 &operator=(const VIVect3 &v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
};

struct VIBBox {
    VIVect3 min;
    VIVect3 max;
};

class VISphere {
public:
    void Init(const VIBBox &box);

    float f[4];
};

class VIStreamAudioSprite {
public:
    int Init(const VIBBox &box);

    char pad0[8];
    VIBBox mBox;
    VISphere mSphere;
};

#ifdef NONMATCHING
// not yet matching
int VIStreamAudioSprite::Init(const VIBBox &box)
{
    mBox = box;
    mSphere.Init(box);
    return 0;
}
#endif
