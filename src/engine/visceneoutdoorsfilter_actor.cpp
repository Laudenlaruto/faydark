// VISceneOutdoorsFilter: actors without the indoor flag pass.
class VIScene;

struct VISceneFilterActor {
    char pad0[0x40];
    int flags;      // 0x40
    int Indoor() const { return (flags >> 3) & 1; }
};

class VISceneOutdoorsFilter {
public:
    int FilterActor(VIScene &scene, int actor);
};

#ifdef NONMATCHING
// 4/5: retail ends in sltiu, ours in xori.
int VISceneOutdoorsFilter::FilterActor(VIScene &scene, int actor)
{
    return ((VISceneFilterActor *)actor)->Indoor() == 0;
}
#endif
