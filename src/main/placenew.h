// Placement new, as <new> declares it, and the block allocator whose memory it builds the objects in (mem.h).
#ifndef PLACENEW_H
#define PLACENEW_H

void *blockAlloc(int size);
void blockFree(void *p);
inline void *operator new(__SIZE_TYPE__ size, void *place) throw() { return place; }

#endif
