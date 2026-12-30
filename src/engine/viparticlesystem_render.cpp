// VIParticleSystem::Render: moves the particles of every emitter and draws them. The classes are partial.
#include "vimath.h"
#include "vicolor.h"
#include "vilist.h"

// A square that faces the camera.
struct VIBillboard {
    VIVect3 position;           // 0x00
    int flags;                  // 0x0C
    float width;                // 0x10
    float height;               // 0x14
    int unknown18[2];
    VIColor32F color;           // 0x20
};

class VIRaster {
public:
    int SetMaterial(int material);
    int BeginBillboards(VIBillboard **billboard, int count);
    int EndBillboards();
};

struct VIParticle : public VILNode {
    float age;                  // 0x10: 0 to 1
    float ageRate;              // 0x14
    float drag;                 // 0x18
    float colorRate;            // 0x1C
    VIVect3 position;           // 0x20
    VIVect3 velocity;           // 0x2C
    VIColor32F color;           // 0x38
    VIColor32F f48;             // 0x48
    float size;                 // 0x58
    float growth;               // 0x5C
    float gravity;              // 0x60
    int orientation;            // 0x64
};

struct VIParticleDefinition {
    int unknown0[194];
    int material;               // 0x308
};

class VIParticleEmitter : public VILNode {
public:
    int unknown10[17];
    VIParticleDefinition *definition;   // 0x054
    int unknown58[2];
    VIMatrix44 space;           // 0x060
    VILList particles;          // 0x0A0
    int particleCount;          // 0x0AC
    int unknownB0[17];
    VIColor32F colors[32];      // 0x0F4: over a particle's life
    int unknown2F4[46];
    VIVect3 low;                // 0x3AC: the box round the particles
    VIVect3 high;               // 0x3B8
    VIVect3 attractor;          // 0x3C4
    float attraction;           // 0x3D0
    int placed;                 // 0x3D4
    int attracts;               // 0x3D8
};

class VIParticleSystem {
public:
    int Init(long now, VIRaster *newRaster, int count);
    int Render(long now, VIRaster &raster);

    VIRaster *raster;           // 0x00
    long time;                  // 0x08
    float delta;                // 0x10: the average of the last times in seconds
    float deltas[8];            // 0x14
    VILList emitters;           // 0x34
    VILList unused;             // 0x40
    int particleCount;          // 0x4C
    VIParticle *particles;      // 0x50
};

int VIParticleSystem::Init(long now, VIRaster *newRaster, int count)
{
    int i;

    particleCount = count;
    time = now;
    raster = newRaster;
    particles = new VIParticle[count];
    unused.Init();
    for (i = 0; i < particleCount; i++)
        unused.AddTail(&particles[i]);
    for (i = 0; i < 8; i++)
        deltas[i] = 1.0f / 30.0f;
    delta = 0.0f;
    return 0;
}

int VIParticleSystem::Render(long now, VIRaster &raster)
{
    float seconds = (int)(now - time) * 0.001f;
    float sum = 0.0f;
    int i;

    time = now;
    seconds = seconds < 0.1f ? seconds : 0.1f;
    for (i = 0; i < 7; i++)
        sum += deltas[i];
    sum += seconds;
    sum *= 0.125f;
    for (i = 6; i >= 0; i--)
        deltas[i + 1] = deltas[i];
    deltas[0] = seconds;
    delta = sum;

    for (VIParticleEmitter *emitter = (VIParticleEmitter *)emitters.head; emitter->next; emitter = (VIParticleEmitter *)emitter->next) {
        if (!emitter->particles.head->next)
            continue;
        raster.SetMaterial(emitter->definition->material);
        int left = emitter->particleCount;
        int count;
        VIVect3 step;
        VIColor32F color;
        VIBillboard *billboard = 0;
        emitter->low.Set(10000000.0f, 10000000.0f, 10000000.0f);
        emitter->high.Set(-10000000.0f, -10000000.0f, -10000000.0f);
        VIParticle *next;
        for (VIParticle *particle = (VIParticle *)emitter->particles.head; particle->next; particle = next) {
            next = (VIParticle *)particle->next;
            step = particle->velocity;
            step *= delta;
            particle->velocity *= 1.0f - particle->drag * delta;
            if (!billboard)
                count = raster.BeginBillboards(&billboard, left);
            emitter->space.Mul(particle->position, billboard->position);
            billboard->width = particle->size;
            billboard->height = particle->size;
            billboard->flags = particle->orientation << 2;
            billboard->color = emitter->colors[(int)(particle->age * 31.0f * particle->colorRate) & 31];
            particle->position += step;
            if (particle->position.x < emitter->low.x)
                emitter->low.x = particle->position.x;
            if (particle->position.y < emitter->low.y)
                emitter->low.y = particle->position.y;
            if (particle->position.z < emitter->low.z)
                emitter->low.z = particle->position.z;
            if (particle->position.x > emitter->high.x)
                emitter->high.x = particle->position.x;
            if (particle->position.y > emitter->high.y)
                emitter->high.y = particle->position.y;
            if (particle->position.z > emitter->high.z)
                emitter->high.z = particle->position.z;
            billboard++;
            left--;
            if (--count == 0) {
                raster.EndBillboards();
                billboard = 0;
            }
            if (emitter->attracts) {
                step = emitter->attractor;
                step -= particle->position;
                step.Normalize();
                step *= emitter->attraction * delta;
                particle->velocity += step;
            }
            particle->velocity.y += particle->gravity * delta;
            particle->age += particle->ageRate * delta;
            particle->size += particle->growth * delta;
            if (particle->age >= 1.0f) {
                particle->Remove();
                emitter->particleCount--;
                unused.AddTail(particle);
            }
        }
        if (billboard) {
            raster.EndBillboards();
            billboard = 0;
        }
    }
    return 0;
}
