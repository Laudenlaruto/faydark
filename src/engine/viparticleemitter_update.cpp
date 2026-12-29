// VIParticleEmitter::Update: the particles that are new in this frame. The classes are partial.
#define VIMATRIX44_CTOR
#define VIVECT3_COPY
#include "vimath.h"

extern "C" int rand();

// between -1 and 1
static inline float RandomSigned()
{
    return ((float)rand() - (float)rand()) * (1.0f / 2147483648.0f);
}

class VILNode {
public:
    VILNode *next;              // 0x00
    VILNode *previous;          // 0x04
};

class VILList {
public:
    void AddTail(VILNode *node);
    VILNode *RemHead();

    VILNode *head;              // 0x00
    VILNode *tail;
    VILNode *tailPrevious;
};

class VIParticle : public VILNode {
public:
    int unknown8[2];
    float age;                  // 0x10: 0 to 1
    float rate;                 // 0x14: 1 / the seconds that it lives
    float gravity;              // 0x18
    float f1C;                  // 0x1C
    VIVect3 location;           // 0x20
    VIVect3 velocity;           // 0x2C
    int unknown38[8];
    float size;                 // 0x58
    float growth;               // 0x5C
    float f60;                  // 0x60
    int frame;                  // 0x64
};

class VIParticleDefinitionEx {
public:
    int TextureConfiguration() const;
};

class VIParticleSystem {
public:
    int unknown0[4];
    float seconds;              // 0x10: of this frame
    int unknown14[11];
    VILList free;               // 0x40
};

class VIParticleEmitter {
public:
    int Update();
    void BlendMotifs();

    int unknown0[4];
    VIVect3 location;           // 0x010
    VIVect3 lastLocation;       // 0x01C
    VIMatrix33 direction;       // 0x028
    float rest;                 // 0x04C: of the last count
    VIParticleSystem *system;   // 0x050
    VIParticleDefinitionEx *definition; // 0x054
    int unknown58[18];
    VILList particles;          // 0x0A0
    int particleCount;          // 0x0AC
    int unknownB0[3];
    float gravity;              // 0x0BC
    float perSecond;            // 0x0C0
    float perSecondSpread;
    float life;                 // 0x0C8
    float lifeSpread;
    float speed;                // 0x0D0
    float speedSpread;
    int unknownD8[3];
    float width;                // 0x0E4
    float widthSpread;
    float endWidth;             // 0x0EC
    float endWidthSpread;
    int unknownF4[136];
    float inherit;              // 0x314: of the velocity of the emitter
    float perUnit;              // 0x318: particles for the way of the emitter
    float f31C;                 // 0x31C
    VIVect3 f320;               // 0x320
    VIVect3 f32C;               // 0x32C
    VIVect3 f338;               // 0x338
    VIVect3 f344;               // 0x344
    VIVect3 way;                // 0x350
    VIVect3 f35C;               // 0x35C
    int f368;                   // 0x368
    int f36C;                   // 0x36C
    int f370;                   // 0x370
    int f374;                   // 0x374
    int f378;                   // 0x378
    VIVect3 *points;            // 0x37C: where they begin, 0 for the location
    int pointCount;             // 0x380
    int unknown384[2];
    float f38C;                 // 0x38C
};

int VIParticleEmitter::Update()
{
    if (!system || !definition)
        return -1;
    BlendMotifs();
    float seconds = system->seconds;
    float amount = (perSecond + RandomSigned() * perSecondSpread) * seconds;
    float frames = 1.0f / seconds;
    if (perUnit != 0.0f)
        amount += location.Distance(lastLocation) * perUnit;
    amount += rest;
    int i;
    int number = (int)amount;
    rest = amount - number;
    float share = 1.0f / number;
    VIVect3 at = lastLocation;
    VIVect3 step = location - at;
    step *= share;
    VIMatrix44 rotation;
    VIVect3 offset;
    VIVect3 velocity;
    VIVect3 oldOffset;
    VIVect3 oldVelocity;
    int firstFrame;
    int frameCount;
    switch (definition->TextureConfiguration()) {
    case 1:
        firstFrame = 0;
        frameCount = 1;
        break;
    case 2:
        firstFrame = 5;
        frameCount = 2;
        break;
    case 3:
        firstFrame = 1;
        frameCount = 3;
        break;
    case 4:
        firstFrame = 1;
        frameCount = 4;
        break;
    }
    for (i = 0; i < number; i++) {
        VIParticle *particle = (VIParticle *)system->free.RemHead();
        if (!particle)
            break;
        if (points) {
            particle->location = points[rand() % pointCount];
            particle->location = particle->location * direction;
            particle->location += at;
        } else {
            particle->location = at;
        }
        at += step;
        particles.AddTail(particle);
        particleCount++;
        particle->age = 0.0f;
        float lives = life + RandomSigned() * lifeSpread;
        particle->rate = lives;
        if (lives >= 0.0f)
            lives = lives <? 1000.0f;
        else
            lives = 0.0f;
        particle->rate = 1.0f / lives;
        particle->gravity = gravity;
        particle->f60 = f38C;
        if (firstFrame)
            particle->frame = firstFrame + rand() % frameCount;
        else
            particle->frame = 0;
        particle->f1C = f31C;
        particle->size = (width + RandomSigned() * widthSpread) * 0.5f;
        particle->growth = ((endWidth + RandomSigned() * endWidthSpread) * 0.5f - particle->size) * particle->rate;
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
        velocity = way;
        if (f378) {
            oldVelocity = velocity;
            rotation.RotateHPR(VIVect3(f35C.x * RandomSigned(), f35C.y * RandomSigned(), f35C.z * RandomSigned()));
            rotation.Mul(oldVelocity, velocity);
        }
        if (f374 | f370) {
            oldOffset = offset;
            oldOffset += f338;
            oldVelocity = velocity;
            rotation.RotateHPR(VIVect3(f344.x * RandomSigned(), f344.y * RandomSigned(), f344.z * RandomSigned()));
            rotation.Mul(oldOffset, offset);
            rotation.Mul(oldVelocity, velocity);
        }
        if (f36C | f368) {
            oldOffset = offset;
            oldOffset += f320;
            oldVelocity = velocity;
            rotation.RotateHPR(VIVect3(f32C.x * RandomSigned(), f32C.y * RandomSigned(), f32C.z * RandomSigned()));
            rotation.Mul(oldOffset, offset);
            rotation.Mul(oldVelocity, velocity);
        }
        velocity = velocity * direction;
        offset = offset * direction;
        particle->location += offset;
        velocity *= (speed + RandomSigned() * speedSpread);
        particle->velocity = velocity;
        if (inherit != 0.0f) {
            oldVelocity = location;
            oldVelocity -= lastLocation;
            oldVelocity *= frames;
            oldVelocity *= inherit;
            particle->velocity += oldVelocity;
        }
    }
    return 0;
}
