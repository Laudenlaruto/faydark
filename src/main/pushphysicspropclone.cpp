// PushPhysicsProp::clone (unit main/GameObject), on its own so the build names it if a header declaration moves it.
// NONMATCHING draft, 121/143 aligned, same size: only the order of the word copies after fE8 differs (retail interleaves 0xF4/0x10C,
// 0xF8/0x110 where we copy 0xF4/0x104, 0xF8/0x108).
#ifdef NONMATCHING
#include "gameobject.h"

GameObject *PushPhysicsProp::clone() { return new (blockAlloc(sizeof(PushPhysicsProp))) PushPhysicsProp(*this); }
#endif
