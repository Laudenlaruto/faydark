// Placement new, as libstdc++'s <new> defines it; throw() keeps the compiler's null check, which retail has.
#pragma once

inline void* operator new(__SIZE_TYPE__, void* p) throw() { return p; }
