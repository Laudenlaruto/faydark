// VIParticleEmitter orientation setters.
class VIMatrix33 {
public:
    VIMatrix33 &operator=(const VIMatrix33 &m);
    float m[9];
};
class VIMatrix44 {
public:
    float m[16];
};
extern "C" void sceVu0CopyMatrix(void *dst, const void *src);

class VIParticleEmitter {
public:
    void SetDirection(const VIMatrix33 &m);
    void SetSpace(const VIMatrix44 &m);

    char pad0[0x28];
    VIMatrix33 direction;   // 0x28
    char pad4C[0x60 - 0x4C];
    VIMatrix44 space;       // 0x60
};

void VIParticleEmitter::SetDirection(const VIMatrix33 &m)
{
    direction = m;
}

void VIParticleEmitter::SetSpace(const VIMatrix44 &m)
{
    sceVu0CopyMatrix(&space, &m);
}
