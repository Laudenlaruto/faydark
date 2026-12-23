// Small accessors of srs/VINameSprite. The classes are partial: only the members these functions touch.
class VICollRay;
class VICollSphere;
class VICollide;
class VIPickSegment;
class VIRaster;
class VIScene;
class VISceneFilter;

class VINameSprite {
public:
    int Collide(VICollSphere & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3);
    int Collide(VICollRay & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3);
    int Pick(VIPickSegment & a0, VISceneFilter & a1, VIScene & a2, VIRaster & a3);
};

int VINameSprite::Collide(VICollSphere & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3)
{
    return 0;
}

int VINameSprite::Collide(VICollRay & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3)
{
    return 0;
}

int VINameSprite::Pick(VIPickSegment & a0, VISceneFilter & a1, VIScene & a2, VIRaster & a3)
{
    return 0;
}
