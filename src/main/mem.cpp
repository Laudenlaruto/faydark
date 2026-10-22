// Memory manager (main/blockAllocInit).
#include "mem.h"

int blockGetNmFree()
{
    int total = 0;
    for (int i = 0; i < 3; i++) {
        int n = 0;
        for (void **p = (void **)region[i].freeList; p; p = (void **)*p)
            n++;
        total += n;
    }
    return total;
}

#ifdef NONMATCHING
// 12/53: right shape (count-down outer loop, hoisted inner loads), but retail keeps a separate pointer to
// region[i].start (offsets -8/-4/0/4) next to the index used for the second part; ours folds them into one.
void blockAllocInit()
{
    char *p = dataBlock;
    memset(p, 0, 0xE7700);
    BlockRegion *r = region;
    for (int i = 0; i < 3; i++, r++) {
        char *q = p;
        r->start = p;
        r->freeList = q;
        p += r->blockSize * r->count;
        if (r->count - 1 > 0) {
            int step = region[i].blockSize;
            int n = region[i].count - 1;
            do {
                char *next = q + step;
                n--;
                *(void **)q = next;
                q = next;
            } while (n);
        }
        *(void **)q = 0;
    }
    region[3].start = p;
    region[3].freeList = dataBlock;
}
#endif

void *blockAlloc(int size)
{
    int i = 0;
    while (region[i].blockSize < size || !region[i].freeList)
        i++;
    if (i == 3)
        return 0;
    int blockSize = region[i].blockSize;
    char *block = (char *)region[i].freeList;
    region[i].freeList = *(void **)block;
    memset(block, 0, blockSize);
    listSetCopyObject(block);
    return block;
}

void blockFree(void *p)
{
    int i = 0;
    while ((char *)p >= region[i + 1].start)
        i++;
    void *head = region[i].freeList;
    region[i].freeList = p;
    *(void **)p = head;
}

void memSetMark(int group)
{
    mark |= 1 << group;
}

void memClearMark(int group)
{
    mark &= ~(1 << group);
}

void memInit(void *base, int size)
{
    for (int i = 0; i < size; i++)
        ((char *)base)[i] = 0xA5;
    MemNode *n = (MemNode *)base;
    movingNode = n;
    startNode = n;
    n->magic = (short)0xABCD;
    n->tag = 0;
    n->used = 0;
    n->size = size - 0x1C;
    n->prev = n;
    n->next = n;
    MEM_FreeHeap = size - 0x1C;
    MEM_HeapCapacity = size;
    rawMin = 0x24;
    MEM_DumpCount = 0;
}

void memCheckHeapReal(const char *, int)
{
}

void memListNonLumpAllocations()
{
    MemNode *n = startNode;
    MemNode *first = n;
    do {
        if (n->used) {
            if (!strstr(n->tag, D_00483B20))
                scePrintf(D_00461FB0, n->tag, n->size >> 10);
            first = startNode;
        }
        n = n->next;
    } while (n != first);
}

void memScrunchHeap()
{
    __wrap_realloc(startNode, 0x1B00000 - (int)startNode);
}

void memUnscrunchHeap()
{
    __wrap_realloc(startNode, MEM_HeapCapacity);
}

void *__wrap_malloc(unsigned size)
{
    if (!enableMallocWrapper)
        return malloc(size);
    return memAlloc(size, (char *)D_00461EA8);
}

void __wrap_free(void *p)
{
    if (!enableMallocWrapper)
        return free(p);
    return memFree(p);
}

#ifdef NONMATCHING
// 1/29: retail copies both arguments (move v1,a0; move v0,a1) before the multiply and tests the flag in a2.
void *__wrap_calloc(int n, int size)
{
    int total = n * size;
    if (!enableMallocWrapper)
        return calloc(n, size);
    void *p = memAlloc(total, (char *)D_00483B10);
    memset(p, 0, total);
    return p;
}
#endif

char *__wrap_strdup(const char *s)
{
    if (!enableMallocWrapper)
        return strdup(s);
    char *p = (char *)memAlloc(strlen(s) + 1, (char *)D_00483B10);
    strcpy(p, s);
    return p;
}

void memScrambleFree()
{
    MemNode *n = startNode;
    MemNode *first = n;
    do {
        if (!n->used) {
            memset(n->data, 0xA5, n->size);
            first = startNode;
        }
        n = n->next;
    } while (n != first);
}

#ifdef NONMATCHING
// 3/58 by the matcher, but the only differences are `move s0,a0; addiu s0,s0,-28` (retail adjusts a copy,
// ours folds it into one addiu) and prev in a3 instead of a2; everything else is instruction-identical.
void memFree(void *p)
{
    MemNode *n = (MemNode *)p;
    n = (MemNode *)((char *)n - 0x1C);
    memCheckHeapReal(D_00483B18, 0x247);
    int size = n->size;
    MemNode *next = n->next;
    MEM_FreeHeap += size + 0x1C;
    movingNode = n;
    n->used = 0;
    n->tag = 0;
    if (!next->used && n < next) {
        next->next->prev = n;
        next->used = 2;
        n->size = size + next->size + 0x1C;
        n->next = n->next->next;
    }
    MemNode *prev = n->prev;
    if (!prev->used && prev < n) {
        prev->next = n->next;
        prev->size = prev->size + n->size + 0x1C;
        n->used = 2;
        n->next->prev = n->prev;
        movingNode = n->prev;
    }
}
#endif

#ifdef NONMATCHING
// 11/31: retail keeps the node in v1 / start in a1 / done in a2 and computes n->data (a0) before the
// `used` test; ours picks a0/v1/a1.
void memDeleteMarked(int group)
{
    for (;;) {
        int done = 1;
        MemNode *first = startNode;
        MemNode *n = first;
        do {
            if (n->used) {
                if ((n->marks >> group) & 1) {
                    memFree(n->data);
                    done = 0;
                    break;
                }
            }
            n = n->next;
        } while (n != first);
        if (done)
            break;
    }
}
#endif

int memTotalAllocations()
{
    int total = 0;
    MemNode *n = startNode;
    do {
        if (n->used)
            total += n->size;
        n = n->next;
    } while (n != startNode);
    return total;
}

int memBiggestFreeBlock()
{
    int best = 0;
    MemNode *n = startNode;
    do {
        if (!n->used && best < n->size)
            best = n->size;
        n = n->next;
    } while (n != startNode);
    return best;
}
