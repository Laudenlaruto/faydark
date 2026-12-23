// Small accessors of srs/VIPointLight. The classes are partial: only the members these functions touch.
class VICollSphere;
class VICollide;
class VIScene;
class VISceneFilter;

class VIPointLight {
public:
    int Collide(VICollSphere & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3);
};

int VIPointLight::Collide(VICollSphere & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3)
{
    return 0;
}
