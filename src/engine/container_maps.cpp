// Members of the trees in which retail has others expanded: these come first.
#include "vimap.h"

class VIDictionary {
public:
    struct VIDictEntry { int unknown[2]; };
};
typedef VIDictionary::VIDictEntry VIDictEntry;

#ifdef NONMATCHING
// 58/80 each: the variable of the loop is not the one in the expanded Next().
template int VIMap<unsigned int, int>::End() const;
template int VIMap<unsigned int, int>::Next(int) const;
template int VIMap<unsigned int, int>::DestroyPool();
template int VIMultiMap<float, int>::End() const;
template int VIMultiMap<float, int>::Next(int) const;
template int VIMultiMap<float, int>::DestroyPool();
#endif
template int VIMap<unsigned int, VIDictEntry>::DestroyPool();
template int VIMap<unsigned int, VIDictEntry>::Allocate();
