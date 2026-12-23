// Container instantiations of srs/tf9VIWndEula.
#include "vicontainers.h"

class VIParticleDefinition;

template int VIPool<VIParticleDefinition *>::End() const;
template VIPool<VIParticleDefinition *>::VIPool();
template int VIPool<VIParticleDefinition *>::Begin() const;
