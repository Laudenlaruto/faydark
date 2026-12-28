// Units in which retail inlined the iterators into their callers.
#define VIMAP_INLINE_ITERATORS
#include "vimap.h"

#ifdef NONMATCHING
// 58/80: retail keeps DestroyPool()'s i and the parameter of the inlined Next() in two registers.
template int VIMap<unsigned int, int>::DestroyPool();
#endif
template int VIMultiMap<float, int>::Prev(int) const;
