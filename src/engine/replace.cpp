// Container instantiations of srs/replace.
#include "vicontainers.h"

class VISpellEffect;

template int VIPool<VISpellEffect *>::Begin() const;
template int VIPool<VISpellEffect *>::End() const;
template VIPool<VISpellEffect *>::VIPool();
