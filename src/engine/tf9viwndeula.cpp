// Container instantiations of srs/tf9VIWndEula.
#include "vicontainers.h"

class VIParticleDefinition;

template int VIPool<VIParticleDefinition *>::End() const;
template VIPool<VIParticleDefinition *>::VIPool();

#include "vicontainers.h"

template VIPool<VIParticleDefinition *>::~VIPool();
template int VIPool<VIParticleDefinition *>::Clear();


template int VIPool<VIParticleDefinition *>::Next(int) const;


template int VIPool<VIParticleDefinition *>::Begin() const;
