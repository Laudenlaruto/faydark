// Snowblind particle system: the attributes a particle definition and its motifs share (srs/VIParticleAttributes).
#ifndef VIPARTICLE_H
#define VIPARTICLE_H

#pragma interface

#include "vimath.h"
#include "vicontainers.h"

struct VIColor32F {
    float r, g, b, a;

#ifdef VIPARTICLE_COLOR_CTOR    // viparticleattributes.cpp
    VIColor32F() { r = 0.0f; g = 0.0f; b = 0.0f; a = 0.0f; }
    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
#endif
};

class VIParticleAttributes {
public:
    VIParticleAttributes();
    ~VIParticleAttributes() {}

    float Friction() const;
    void SetFriction(float v);
    float Birthrate() const;
    void SetBirthrate(float v);
    float BirthrateVar() const;
    void SetBirthrateVar(float v);
    float Lifespan() const;
    void SetLifespan(float v);
    float LifespanVar() const;
    void SetLifespanVar(float v);
    float Velocity() const;
    void SetVelocity(float v);
    float VelocityVar() const;
    void SetVelocityVar(float v);
    float StartSize() const;
    void SetStartSize(float v);
    float StartSizeVar() const;
    void SetStartSizeVar(float v);
    float EndSize() const;
    void SetEndSize(float v);
    float EndSizeVar() const;
    void SetEndSizeVar(float v);
    float InheritVelocity() const;
    void SetInheritVelocity(float v);
    float DeltaSpawn() const;
    void SetDeltaSpawn(float v);
    const VIColor32F &StartColorVar() const;
    void SetStartColorVar(const VIColor32F &c);
    const VIColor32F &EndColorVar() const;
    void SetEndColorVar(const VIColor32F &c);
    const VIColor32F &GradientColor(int i) const;
    void SetGradientColor(int i, const VIColor32F &c);
    float GradientRepeat() const;
    void SetGradientRepeat(float v);
    const VIVect3 &InnerOffset() const;
    void SetInnerOffset(const VIVect3 &v);
    const VIVect3 &InnerHprVar() const;
    void SetInnerHprVar(const VIVect3 &v);
    const VIVect3 &OuterOffset() const;
    void SetOuterOffset(const VIVect3 &v);
    const VIVect3 &OuterHprVar() const;
    void SetOuterHprVar(const VIVect3 &v);
    const VIVect3 &NozzleAxis() const;
    void SetNozzleAxis(const VIVect3 &v);
    const VIVect3 &NozzleHprVar() const;
    void SetNozzleHprVar(const VIVect3 &v);
    int GravityOn() const;
    void SetGravityOn(int on);
    int IsPatternSet() const;
    int PatternSize() const;
    const VIVect3 &Pattern(int i) const;
    void ClearPattern();
    int SetPattern(VIVect3 *points, int count);

    float friction;   // 0x0
    float birthrate;   // 0x4
    float birthrateVar;   // 0x8
    float lifespan;   // 0xC
    float lifespanVar;   // 0x10
    float velocity;   // 0x14
    float velocityVar;   // 0x18
    VIVect3 unknown1C;   // 0x1C
    float startSize;   // 0x28
    float startSizeVar;   // 0x2C
    float endSize;   // 0x30
    float endSizeVar;   // 0x34
    VIColor32F gradient[32];   // 0x38
    VIColor32F startColorVar;   // 0x238
    VIColor32F endColorVar;   // 0x248
    float inheritVelocity;   // 0x258
    float deltaSpawn;   // 0x25C
    float gradientRepeat;   // 0x260
    VIVect3 innerOffset;   // 0x264
    VIVect3 innerHprVar;   // 0x270
    VIVect3 outerOffset;   // 0x27C
    VIVect3 outerHprVar;   // 0x288
    VIVect3 nozzleAxis;   // 0x294
    VIVect3 nozzleHprVar;   // 0x2A0
    int innerOffsetSet;   // 0x2AC: the offset is not zero
    int innerHprVarSet;   // 0x2B0
    int outerOffsetSet;   // 0x2B4
    int outerHprVarSet;   // 0x2B8
    int nozzleHprVarSet;   // 0x2BC
    VIVect3 *pattern;   // 0x2C0
    int patternSize;   // 0x2C4
    char pad2C8[0x2CC - 0x2C8];
    int changed;   // 0x2CC
    float gravity;   // 0x2D0
};

// A named set of overrides inside a definition.
class VIParticleMotif : public VIParticleAttributes {
public:
    VIParticleMotif();
    ~VIParticleMotif();
    const char *Name() const;
    void SetName(const char *s);
    unsigned int NameHash() const;

    char name[0x20];            // 0x2D4
    unsigned int nameHash;      // 0x2F4
};

class VIParticleDefinitionEx : public VIParticleAttributes {
public:
    enum BLENDMODE { BLEND0 };
    enum TEXTURES { TEXTURES0, TEXTURES1 };

    VIParticleDefinitionEx();
    BLENDMODE BlendMode() const;
    void SetBlendModeEx(BLENDMODE v);
    int ZWrite() const;
    void SetZWriteEx(bool v);
    int ZTest() const;
    void SetZTestEx(bool v);
    int TextureConfiguration() const;
    void SetTextureConfigurationEx(int v);
    VIParticleMotif *FindMotif(const char *s) const;
    VIParticleMotif *FindMotif(unsigned int hash) const;
    VIParticleMotif *FirstMotif() const;
    int MotifCount() const;

    VIPool<VIParticleMotif *> motifs;   // 0x2D4
    BLENDMODE blendMode;        // 0x2EC
    int zWrite;                 // 0x2F0
    int zTest;                  // 0x2F4
    TEXTURES textureConfiguration; // 0x2F8
};

#endif
