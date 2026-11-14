/* srs/sceInsockSetErrnoMode: Sony SDK libinsck, its allocator, errno mode and lock.
 * The rest of the unit (thread registry, socket calls over SIF RPC, from thread_enter on) is not written. */

typedef unsigned int u_int;
typedef unsigned int size_t;

struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    u_int attr;
    u_int option;
};

/* a heap cell: the busy and free lists are both kept in address order */
typedef struct cell {
    struct cell *next;          /* 0x00 */
    struct cell *prev;          /* 0x04 */
    u_int size;                 /* 0x08: bytes after the header */
} cell;

extern int CreateSema(struct SemaParam *param);
extern int WaitSema(int id);
extern int SignalSema(int id);
extern void *__wrap_malloc(size_t n);
extern void __wrap_free(void *p);

extern int sema_id;
extern int sceInsockErrnoMode;
extern void *(*sceInsockMallocFunction)(size_t n);
extern void (*sceInsockFreeFunction)(void *p);
extern cell *busy_head, *busy_tail, *free_head, *free_tail, *cell_lo, *cell_hi;

#define block block_0133BB00    /* another unit has a static block() */
#define NEXTCELL(c) ((cell *)((char *)(c) + (c)->size + sizeof(cell)))

void sceInsockSetErrnoMode(int mode)
{
    sceInsockErrnoMode = mode;
}

int sceInsockGetErrnoMode(void)
{
    return sceInsockErrnoMode;
}

static void *my_malloc(size_t n)
{
    if (sceInsockMallocFunction)
        return sceInsockMallocFunction(n);
    return __wrap_malloc(n);
}

static void my_free(void *p)
{
    if (sceInsockFreeFunction == 0) {
        __wrap_free(p);
        return;
    }
    sceInsockFreeFunction(p);
}

#ifdef NONMATCHING
/* 40 of 86 aligned: first pass; the split/unlink branches and the busy-list insertion are laid out
 * differently. */
static void *mem_alloc(size_t size)
{
    cell *c, *b;
    u_int rest;

    size = (size + 3) & ~3;
    for (c = free_head; c; c = c->next) {
        if (size < c->size)
            break;
    }
    if (c == 0)
        return 0;
    rest = c->size - sizeof(cell) - size;
    b = c;
    if (rest) {
        c = (cell *)((char *)b + size + sizeof(cell));
        b->size = size;
        c->size = rest;
        c->next = b->next;
        if (b->next)
            b->next->prev = c;
        else
            free_tail = c;
        c->prev = b->prev;
        if (b->prev)
            b->prev->next = c;
        else
            free_head = c;
    } else {
        if (b->next)
            b->next->prev = b->prev;
        else
            free_tail = b->prev;
        if (c->prev)
            c->prev->next = c->next;
        else
            free_head = c->next;
    }
    c = NEXTCELL(c);
    if (busy_head == 0) {
        b->prev = 0;
        b->next = 0;
        busy_tail = b;
        busy_head = b;
    } else if (c >= cell_hi) {
        b->next = 0;
        b->prev = busy_tail;
        busy_tail->next = b;
        busy_tail = b;
    } else {
        b->prev = c->prev;
        if (c->prev)
            c->prev->next = b;
        else
            busy_head = b;
        b->next = c;
        c->prev = b;
    }
    return (char *)b + sizeof(cell);
}
#endif

#ifdef NONMATCHING
/* 35 of 107 aligned: first pass. */
static void mem_free(void *p)
{
    cell *b, *x, *f;

    if (p == 0)
        return;
    b = (cell *)p - 1;
    if (b->next)
        b->next->prev = b->prev;
    else
        busy_tail = b->prev;
    if (b->prev)
        b->prev->next = b->next;
    else
        busy_head = b->next;
    x = b;
    while (x->next == NEXTCELL(x))
        x = x->next;
    f = NEXTCELL(x);
    if (f < cell_hi) {
        b->prev = f->prev;
        if (f->prev)
            f->prev->next = b;
        else
            free_head = b;
        b->next = f;
        f->prev = b;
    } else {
        b->next = 0;
        b->prev = free_tail;
        if (free_tail)
            free_tail->next = b;
        else
            free_head = b;
        free_tail = b;
    }
    x = b->prev;
    if (x && NEXTCELL(x) == b) {
        x->size += b->size + sizeof(cell);
        x->next = b->next;
        if (b->next)
            b->next->prev = x;
        else
            free_tail = x;
        b = x;
    }
    x = b->next;
    if (x && NEXTCELL(b) == x) {
        b->size += sizeof(cell) + x->size;
        b->next = x->next;
        if (x->next)
            x->next->prev = b;
        else
            free_tail = b;
    }
}
#endif

#ifdef NONMATCHING
/* 9 of 35 aligned: retail shares one `return -1` between the two size tests and stores the list
 * heads in another order; two shapes tried. */
int sceInsockInitMemory(void *ptr, u_int size)
{
    cell *c = ptr;
    u_int mis = (u_int)c & 3;

    if (mis) {
        if (size < mis)
            return -1;
        size -= mis;
        c = (cell *)((char *)c + mis);
    }
    if (size < sizeof(cell))
        return -1;
    free_head = c;
    free_tail = c;
    c->prev = 0;
    c->next = 0;
    cell_hi = (cell *)((char *)c + size);
    sceInsockMallocFunction = mem_alloc;
    sceInsockFreeFunction = mem_free;
    c->size = size - sizeof(cell);
    cell_lo = c;
    return 0;
}
#endif

void *sceInsockSetMallocFunction(void *(*func)(size_t))
{
    void *old = sceInsockMallocFunction;

    sceInsockMallocFunction = func;
    return old;
}

void *sceInsockSetFreeFunction(void (*func)(void *))
{
    void *old = sceInsockFreeFunction;

    sceInsockFreeFunction = func;
    return old;
}

static int block(void)
{
    struct SemaParam sp;

    if (sema_id < 0) {
        sp.option = 0;
        sp.initCount = 1;
        sp.maxCount = 1;
        sema_id = CreateSema(&sp);
        if (sema_id < 0)
            return -1;
    }
    return WaitSema(sema_id) >= 0 ? 0 : -1;
}

static void unblock(void)
{
    if (sema_id > 0)
        SignalSema(sema_id);
}
