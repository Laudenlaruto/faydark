// srs/VIParticleSystem.

#include "vicontainers.h"

class VIParticleDefinition;

struct VIDefinitionEntry {
    VIParticleDefinition *definition;
    int unknown4;
    int unknown8;
};

class VIParticleSystem {
public:
    VIParticleDefinition *ParticleDefinition(int index);
    char unknown0[0x58];
    VIArray<VIDefinitionEntry> definitions;
};

VIParticleDefinition *VIParticleSystem::ParticleDefinition(int index)
{
    return definitions[index].definition;
}
