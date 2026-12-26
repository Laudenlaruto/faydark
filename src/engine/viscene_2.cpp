// srs/VIScene.

struct VIEnvRay {
    char unknown0[0x34];
    int hit;
};

class VIWorld {
public:
    int Collide(VIEnvRay &ray);
    char unknown0[0x540];
};

class VIScene {
public:
    int Collide(VIEnvRay &ray);
    int unknown0;
    VIWorld world;
    int collideCount;
};

int VIScene::Collide(VIEnvRay &ray)
{
    ray.hit = 1;
    int result = world.Collide(ray);
    collideCount++;
    return result;
}
