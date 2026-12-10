// Container::clone (unit main/GameObject), on its own so the build names it if a header declaration moves it.
// NONMATCHING draft, 84/92 aligned, same size: only the scheduling of the f58..f68 word copies differs (retail loads 0x64, 0x58,
// 0x68, 0x60, 0x5C in that order).
#ifdef NONMATCHING
#include "gameobject.h"

GameObject *Container::clone() { return new (blockAlloc(sizeof(Container))) Container(*this); }
#endif
