// srs/VIParticleSystem.

class VILNode;

class VILList {
public:
    VILNode *RemHead();
    void AddTail(VILNode *node);
    char unknown0[0xC];
};

struct VIParticleSystemPool {
    char unknown0[0x40];
    VILList free;
};

class VIParticleEmitter {
public:
    void Purge();
    char unknown0[0x50];
    VIParticleSystemPool *system;
    char unknown54[0xA0 - 0x54];
    VILList particles;
    int count;
};

void VIParticleEmitter::Purge()
{
    VILNode *node;
    while ((node = particles.RemHead()) != 0)
        system->free.AddTail(node);
    count = 0;
}
