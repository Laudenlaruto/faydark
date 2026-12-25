// Container instantiations of srs/replace.
#include "vicontainers.h"

class VISpellEffect;

template int VIPool<VISpellEffect *>::End() const;
template VIPool<VISpellEffect *>::VIPool();

#include "vicontainers.h"

template int VIPool<VISpellEffect *>::Clear();
template VIPool<VISpellEffect *>::~VIPool();


template int VIPool<VISpellEffect *>::Next(int) const;
