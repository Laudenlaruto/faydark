// VIScene actor iteration and environment flags.

class VIVect3;
class VIActor;

template <class T>
class VIList {
public:
    int Next(int index) const;
    int End() const;

    char pad[0xC];
};

struct VIWorldLeaf {
    int f0;
    int mEnvFlags;
};

struct VIWorldRegionData {
    char pad0[0x50];
    VIWorldLeaf *mLeaves;
    char pad54[0x250 - 0x54];

    VIWorldLeaf &GetLeaf(int index)
    {
        return mLeaves[index];
    }
};

class VIWorld {
public:
    int FindLeaf(const VIVect3 &position, int &region, int &leaf) const;

    char pad0[0x4C];
    VIWorldRegionData *mRegions;
};

class VIScene {
public:
    int GetNextActor(int index) const;
    int GetEnvFlags(const VIVect3 &position);

    int f0;
    VIWorld mWorld;
    char pad54[0x3CC - 0x54];
    VIList<VIActor> mActors;
};

int VIScene::GetNextActor(int index) const
{
    if (mActors.Next(index) != mActors.End())
        return mActors.Next(index);
    return -1;
}

#ifdef NONMATCHING
// address operand order differs
int VIScene::GetEnvFlags(const VIVect3 &position)
{
    int region;
    int leaf;

    if (mWorld.FindLeaf(position, region, leaf) < 0)
        return -1;
    VIWorldRegionData *data = &mWorld.mRegions[region];
    return (data->mLeaves + leaf)->mEnvFlags;
}
#endif
