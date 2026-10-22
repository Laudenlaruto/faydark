// Memory manager: fixed-size block pools (blockAlloc) and the general heap (memAlloc).
// Original translation unit: main/blockAllocInit.
#ifndef MEM_H
#define MEM_H

// One pool of equal-sized blocks. region[3] is a sentinel holding the end of the last pool
// (start) and the base of dataBlock (freeList).
struct BlockRegion {
    int blockSize;      // 0x00
    int count;          // 0x04
    char *start;        // 0x08
    void *freeList;     // 0x0C: singly linked through the first word of each free block
};

// Header of one heap block; the heap is a circular list starting at startNode.
struct MemNode {
    short pad00;
    unsigned short used;    // 0x02
    int size;               // 0x04
    int pad08;
    MemNode *next;          // 0x0C
    MemNode *prev;          // 0x10
    int marks;             // 0x14: one bit per memSetMark() group
    int pad18;
    char data[1];           // 0x1C
};

extern BlockRegion region[];
extern char dataBlock[];
extern MemNode *startNode;
extern int mark;
extern int MEM_FreeHeap;
extern MemNode *movingNode;
extern const char D_00483B18[];  // "mem.cc"
void memCheckHeapReal(const char *file, int line);

void *memset(void *p, int c, unsigned n);
void listSetCopyObject(void *p);

void blockAllocInit();
void *blockAlloc(int size);
int blockGetNmFree();
void blockFree(void *p);
void memSetMark(int group);
void memClearMark(int group);
void memFree(void *p);
void memDeleteMarked(int group);
int memBiggestFreeBlock();
int memTotalAllocations();

#endif
