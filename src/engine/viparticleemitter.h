// VIParticleEmitter: a place from which the particles of a definition come (srs/VIParticleEmitter).
#ifndef VIPARTICLEEMITTER_H
#define VIPARTICLEEMITTER_H

#include "vimath.h"
#include "vilist.h"
#include "viparticle.h"

class VIMotifBlender;
class VIParticleDefinition;
class VIParticleSystem;

class VIParticleEmitter : public VILNode {
public:
    VIParticleEmitter();
    ~VIParticleEmitter();
    int Create(VIParticleSystem *newSystem, VIParticleDefinition *newDefinition);
    void Destroy();
    int Update();
    void Purge();
    void BlendMotifs();
    VIBBox Bounds() const;
    VIBBox StaticBounds() const;
    VIBBox DynamicBounds() const;
    void RecomputeStaticBBox();
    const VIMatrix44 &Space() const;
    void SetSpace(const VIMatrix44 &m);
    const VIVect3 &Location() const;
    const VIVect3 &LastLocation() const;
    void SetLocation(const VIVect3 &at);
    const VIMatrix33 &Direction() const;
    void SetDirection(const VIMatrix33 &m);
    void SetDirection(const VIVect3 &newDirection);
    int LinkMotifBlender(const char *name, VIMotifBlender &blender);
    int LinkMotifBlender(unsigned int id, VIMotifBlender &blender);
    void UnlinkAllMotifBlenders();
    int ParticleCount() const;
    void SetAttractor(const VIVect3 &at, float strength);
    void ClearAttractor();

    VIVect3 location;           // 0x010
    VIVect3 lastLocation;       // 0x01C
    VIMatrix33 direction;       // 0x028
    float rest;                 // 0x04C: of the last count of new particles
    VIParticleSystem *system;   // 0x050
    VIParticleDefinition *definition;   // 0x054
    VIMatrix44 space __attribute__((aligned(16)));  // 0x060
    VILList particles;          // 0x0A0
    int particleCount;          // 0x0AC
    VILList blenders;           // 0x0B0
    VIParticleAttributes attributes;    // 0x0BC: the definition's with its motifs blended in
    int version;                // 0x390: of the attributes
    VIBBox staticBounds;        // 0x394: where the particles can come to
    VIBBox dynamicBounds;       // 0x3AC: where they are
    VIVect3 attractor;          // 0x3C4
    float attraction;           // 0x3D0
    int placed;                 // 0x3D4: it has had a location
    int attracts;               // 0x3D8
};

#endif
