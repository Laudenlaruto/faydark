// VIParticleSystem: the particles of a scene, their emitters and their definitions (srs/VIParticleSystem).
#ifndef VIPARTICLESYSTEM_H
#define VIPARTICLESYSTEM_H

#include "vicontainers.h"
#include "vidictionary.h"
#include "vilist.h"

class VIParticle;
class VIParticleDefinition;
class VIRaster;

class VIParticleSystem {
public:
    VIParticleSystem();
    ~VIParticleSystem();
    int Init(long now, VIRaster *newRaster, int count);
    int Clear(VIDictionary &dictionary);
    void Purge();
    int CreateParticleDefinition(int hold);
    VIParticleDefinition *ParticleDefinition(int index);
    int ShareParticleDefinition(int index);
    int ReleaseParticleDefinition(int index, VIDictionary &dictionary);
    int ReleaseAllParticleDefinitions(VIDictionary &dictionary);
    int Render(long now, VIRaster &raster);
    long Time() const;
    float DeltaTime() const;

    VIRaster *raster;           // 0x00
    long time;                  // 0x08
    float delta;                // 0x10: the average of the last times in seconds
    float deltas[8];            // 0x14
    VILList emitters;           // 0x34
    VILList freeParticles;      // 0x40
    int particleCount;          // 0x4C
    VIParticle *particles;      // 0x50
    VIPool<VIParticleDefinition *> definitions; // 0x54
};

#endif
