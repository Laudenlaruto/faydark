// Placement new, as libstdc++'s <new> defines it.
#pragma once

inline void* operator new(__SIZE_TYPE__, void* p) throw() { return p; }
