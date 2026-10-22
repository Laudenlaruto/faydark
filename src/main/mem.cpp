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

#ifdef NONMATCHING
// 4/123: draft of the algorithm only. Retail copies ra into s1 at entry (`move s1,ra`) while
// __builtin_return_address(0) reloads it from the frame; retail also re-reads rawMin/mark/MEM_FreeHeap
// inside the search loop, ours hoists them.
void *memAlloc(int size, char *tag)
{
    unsigned ra = (unsigned)__builtin_return_address(0);
    size = maxInt(size, 0x40);
    memCheckHeapReal(D_00483B18, 0x1F6);
    MemNode *n = startNode;
    MemNode *first = n;
    int pad = -1;
    do {
        if (!n->used) {
            char *data = n->data;
            int need;
            int misaligned = (unsigned char)(int)data;
            if (!misaligned) {
                need = size;
            } else {
                pad = rawMin + 0x1C;
                int addr = (int)n + pad;
                pad = pad - addr % 256 + 0x100;
                need = size + pad;
            }
            need = (need + 7) & ~7;
            int avail = n->size;
            if (avail >= need) {
                if (misaligned) {
                    int front = pad - 0x38;
                    MemNode *nn = (MemNode *)((char *)n + front);
                    MemNode *np = (MemNode *)((char *)nn + 0x1C);
                    MemNode *nxt = n->next;
                    np->prev = n;
                    data = (char *)n + pad;
                    np->next = nxt;
                    np->size = avail - front - 0x1C;
                    n->size = front;
                    n->next->prev = np;
                    n->next = np;
                    n = np;
                    np->magic = (short)0xABCD;
                    np->used = 0;
                    np->tag = 0;
                    avail = n->size;
                }
                if (rawMin < avail - need) {
                    MemNode *rest = (MemNode *)((char *)n + need + 0x1C);
                    rest->next = n->next;
                    rest->prev = n;
                    rest->size = avail - need - 0x1C;
                    n->next->prev = rest;
                    rest->magic = (short)0xABCD;
                    rest->used = 0;
                    n->next = rest;
                    rest->tag = 0;
                    n->size = need;
                    avail = need;
                }
                MEM_FreeHeap = MEM_FreeHeap - avail - 0x1C;
                n->tag = tag;
                n->used = 1;
                n->marks = mark;
                movingNode = n->next;
                n->ra = ra;
                return data;
            }
        }
        n = n->next;
    } while (n != first);
    memDumpHeap();
    scePrintf(D_00461EB8, ra, size);
    *(int *)0 = 0;
    return 0;
}
#endif

#ifdef NONMATCHING
// 35/60: same instructions up to scheduling: retail keeps `rest->tag = 0` (sw zero,8(v0)) in the memFree
// delay slot and stores n->size before the call; ours swaps those two, plus a few register-order details.
void *memRealloc(void *p, int newSize)
{
    MemNode *n = (MemNode *)((char *)p - 0x1C);
    newSize = maxInt(newSize, 0x40);
    int size = n->size;
    if (size < newSize) {
        void *q = memAlloc(newSize, (char *)D_00483B10);
        memcpy(q, p, n->size);
        return q;
    }
    if (size - newSize < 0x81)
        return p;
    newSize = (newSize + 7) & ~7;
    MemNode *rest = (MemNode *)((char *)n + newSize + 0x1C);
    rest->next = n->next;
    rest->prev = n;
    rest->size = size - newSize - 0x1C;
    n->next->prev = rest;
    rest->magic = (short)0xABCD;
    rest->used = 1;
    n->size = newSize;
    n->next = rest;
    rest->tag = 0;
    memFree((char *)p + newSize + 0x1C);
    return p;
}
#endif

void memCheckHeapReal(const char *, int)
{
}

void memDumpHeap()
{
    scePrintf(D_00461EE0);
    scePrintf(D_00461F10, MEM_DumpCount);
    MemNode *n = startNode;
    do {
        char *data = n->data;
        if (!n->used)
            scePrintf(D_00461F30, data, n->size);
        else
            scePrintf(D_00461F48, data, n->tag, n->ra, n->size);
        n = n->next;
    } while (n != startNode);
    scePrintf(D_00461F70, MEM_HeapCapacity, MEM_HeapCapacity - MEM_FreeHeap, MEM_FreeHeap);
    scePrintf(D_00461F90, MEM_DumpCount++);
    scePrintf(D_00461EE0);
}

void dumpMem(void *p, int len)
{
    char *a = (char *)((unsigned)p & ~0xF);
    char *end = (char *)p + len;
    for (; a < end; a++) {
    }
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

void *__wrap_memalign(int align, int size)
{
    if (!enableMallocWrapper)
        return memalign(align, size);
    return memAlloc(size, (char *)D_00461EA8);
}

void *__wrap_realloc(void *p, int size)
{
    if (!enableMallocWrapper)
        return realloc(p, size);
    return memRealloc(p, size);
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
    int a = n;
    int b = size;
    int total = a * b;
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

void memDeleteMarked(int group)
{
    for (;;) {
        int done = 1;
        MemNode *n = startNode;
        MemNode *first = n;
        do {
            char *data = n->data;
            if (n->used) {
                if ((n->marks >> group) & 1) {
                    memFree(data);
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
