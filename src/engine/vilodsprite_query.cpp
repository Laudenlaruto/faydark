// VILODSprite collision and query forwarders to the current sprite.

class VICollSphere;
class VICollRay;
class VISceneFilter;
class VICollide;
class VIScene;
class VIBBox;
class VIQueryTriList;
class VIMatrix44;

class VISpriteLayout {
public:
    char pad0[0x3C];
};

class VISprite : public VISpriteLayout {
public:
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
    virtual int Collide(VICollSphere &sphere, VISceneFilter &filter, VIScene &scene, VICollide &result);
    virtual int Collide(VICollRay &ray, VISceneFilter &filter, VIScene &scene, VICollide &result);
    virtual void Virtual6();
    virtual void Virtual7();
    virtual int QueryIntersection(const VIBBox &box, VIQueryTriList &list, const VIMatrix44 &matrix, VIScene &scene);
};

class VIScene {
public:
    VISprite *Sprite(int index);
};

class VILODSprite {
public:
    int Collide(VICollSphere &sphere, VISceneFilter &filter, VIScene &scene, VICollide &result);
    int Collide(VICollRay &ray, VISceneFilter &filter, VIScene &scene, VICollide &result);
    int QueryIntersection(const VIBBox &box, VIQueryTriList &list, const VIMatrix44 &matrix, VIScene &scene);

    char pad0[0x4C];
    int mSprite;
};

int VILODSprite::Collide(VICollSphere &sphere, VISceneFilter &filter, VIScene &scene, VICollide &result)
{
    return scene.Sprite(mSprite)->Collide(sphere, filter, scene, result);
}

int VILODSprite::Collide(VICollRay &ray, VISceneFilter &filter, VIScene &scene, VICollide &result)
{
    return scene.Sprite(mSprite)->Collide(ray, filter, scene, result);
}

int VILODSprite::QueryIntersection(const VIBBox &box, VIQueryTriList &list, const VIMatrix44 &matrix, VIScene &scene)
{
    return scene.Sprite(mSprite)->QueryIntersection(box, list, matrix, scene);
}
