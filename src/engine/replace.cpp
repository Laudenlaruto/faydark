// Container instantiations of srs/replace.
#include "vicontainers.h"

class VISpellEffect;

template int VIPool<VISpellEffect *>::End() const;
template VIPool<VISpellEffect *>::VIPool();

#include "vicontainers.h"

template int VIPool<VISpellEffect *>::Clear();
template VIPool<VISpellEffect *>::~VIPool();


template int VIPool<VISpellEffect *>::Next(int) const;


template int VIPool<VISpellEffect *>::Begin() const;
template int VIPool<VISpellEffect *>::DestroyPool();

template int VIPool<VISpellEffect *>::Allocate();

#ifdef NONMATCHING
// Drafts, see the FAKEMATCH note on VIPool<T>::Slot.
template int VIPool<VISpellEffect *>::LinkFreeChain(int);
template int VIPool<VISpellEffect *>::Add(VISpellEffect *const &);
template int VIPool<VISpellEffect *>::Erase(int);
#endif
