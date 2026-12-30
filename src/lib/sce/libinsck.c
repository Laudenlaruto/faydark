/* srs/sceInsockSetErrnoMode: Sony SDK libinsck, the BSD socket layer over libnet (sceInet*).
 * Every call runs under one lock (block/unblock), released around each libnet call; each thread has its own
 * libnet client, errno and h_errno (thread_enter/thread_leave). */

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
typedef struct cell cell;       /* first: `struct cell *` inside the structure would not alias the `cell *` list heads */
struct cell {
    cell *next;                 /* 0x00 */
    cell *prev;                 /* 0x04 */
    u_int size;                 /* 0x08: bytes after the header */
};

typedef struct {
    int reserved;
    unsigned char data[12];
} sceInetAddress;

typedef struct {
    int type;                   /* 0x00 */
    int local_port;             /* 0x04 */
    sceInetAddress remote_addr; /* 0x08 */
    int remote_port;            /* 0x18 */
    int reserved[9];            /* 0x1C */
} sceInetParam;

typedef struct {
    int cid;                    /* 0x00 */
    int proto;                  /* 0x04 */
    int recv_queue_length;      /* 0x08 */
    int send_queue_length;      /* 0x0C */
    sceInetAddress local_adr;   /* 0x10 */
    int local_port;             /* 0x20 */
    sceInetAddress remote_adr;  /* 0x24 */
    int remote_port;            /* 0x34 */
    int state;                  /* 0x38 */
    int reserved[4];            /* 0x3C */
} sceInetInfo;

typedef struct {
    int cid;
    short events;
    short revents;
} sceInetPollFd;

/* sceSifMClientData of libnet: only its size matters here */
typedef struct {
    int pad[15];
} sceLibnetClient;

/* one per thread that called into the library */
typedef struct thread_info {
    struct thread_info *next;   /* 0x00 */
    struct thread_info *prev;   /* 0x04 */
    int tid;                    /* 0x08 */
    int err;                    /* 0x0C: errno */
    int herr;                   /* 0x10: h_errno */
    sceLibnetClient libnet;     /* 0x14 */
    void *buf;                  /* 0x50 */
    u_int *abuf;                /* 0x54: buf, 64-byte aligned */
    u_int bufsize;              /* 0x58 */
    int stacksize;              /* 0x5C */
    int prio;                   /* 0x60 */
} thread_info;

typedef struct sock {
    struct sock *next;          /* 0x00 */
    struct sock *prev;          /* 0x04 */
    int id;                     /* 0x08 */
    int cid;                    /* 0x0C: libnet connection */
    sceInetParam param;         /* 0x10 */
    struct sock *lhead;         /* 0x50: connections waiting in listen */
    struct sock *ltail;         /* 0x54 */
    struct sock *ahead;         /* 0x58: connections being accepted */
    struct sock *atail;         /* 0x5C */
    int rtimeo;                 /* 0x60 */
    int stimeo;                 /* 0x64 */
    int shtimeo;                /* 0x68 */
} sock;

struct in_addr {
    u_int s_addr;
};

typedef long ssize_t;

struct sockaddr_in {
    unsigned char sin_len;
    unsigned char sin_family;
    unsigned short sin_port;
    struct in_addr sin_addr;
    char sin_zero[8];
};

struct hostent {
    char *h_name;
    char **h_aliases;
    int h_addrtype;
    int h_length;
    char **h_addr_list;
};

extern int CreateSema(struct SemaParam *param);
extern int DeleteSema(int id);
extern int GetThreadId(void);
extern int *__errno(void);
extern void *memset(void *d, int c, size_t n);
extern void bcopy(const void *s, void *d, size_t n);
extern u_int sceInsockHtonl(u_int x);
extern unsigned short sceInsockHtons(unsigned short x);
extern int sceLibnetInitialize(sceLibnetClient *cd, u_int bufsize, int stacksize, int prio);
extern int sceLibnetTerminate(sceLibnetClient *cd);
extern int sceInetAbort(sceLibnetClient *cd, u_int *buf, int cid, int flags);
extern int sceInetCreate(sceLibnetClient *cd, u_int *buf, sceInetParam *param);
extern int sceInetOpen(sceLibnetClient *cd, u_int *buf, int cid, int ms);
extern int sceInetClose(sceLibnetClient *cd, u_int *buf, int cid, int ms);
extern int sceInetControl(sceLibnetClient *cd, u_int *buf, int cid, int code, void *ptr, int len);
extern int sceInetSend(sceLibnetClient *cd, u_int *buf, int cid, const void *ptr, int count, int *flags, int ms);
extern int sceInetRecv(sceLibnetClient *cd, u_int *buf, int cid, void *ptr, int count, int *flags, int ms);
extern int sceInetSendTo(sceLibnetClient *cd, u_int *buf, int cid, const void *ptr, int count, int *flags,
                         sceInetAddress *addr, int port, int ms);
extern int sceInetRecvFrom(sceLibnetClient *cd, u_int *buf, int cid, void *ptr, int count, int *flags,
                           sceInetAddress *addr, int *port, int ms);
extern int sceInetPoll(sceLibnetClient *cd, u_int *buf, sceInetPollFd *fds, int nfds, int ms);
extern int sceInetName2Address(sceLibnetClient *cd, u_int *buf, int flags, sceInetAddress *addr, const char *name,
                               int ms, int nretry);
extern int sceInetAddress2Name(sceLibnetClient *cd, u_int *buf, int flags, char *name, int len,
                               sceInetAddress *addr, int ms, int nretry);

extern int thread_count;
extern thread_info *thread_head, *thread_tail;
extern sock *socket_head, *socket_tail;
extern struct hostent static_hostent;
extern char *static_aliases;
extern char *static_h_addr_list[2];
extern struct in_addr static_in_addr;
extern char static_h_name[256];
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
#define WORK_SIZE(n) (((n) + 99) & ~63)
#define NEXTCELL(c) ((cell *)((char *)(c) + ((c)->size + sizeof(cell))))

struct thread_info;
struct sock;
struct thread_info *thread_enter(int keep);
void thread_terminate(struct thread_info *t);
int connect_check(struct thread_info *t, struct sock *so);
int add_listen(struct thread_info *t, struct sock *so);
int unused_socket_id(void);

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

/* takes a cell out of its list */
#define UNLINK_CELL(c, head, tail)          \
    {                                       \
        cell *next = (c)->next;             \
        cell *prev = (c)->prev;             \
                                            \
        if (next)                           \
            next->prev = prev;              \
        else                                \
            tail = prev;                    \
    }                                       \
    {                                       \
        cell *next = (c)->next;             \
        cell *prev = (c)->prev;             \
                                            \
        if (prev)                           \
            prev->next = next;              \
        else                                \
            head = next;                    \
    }

static void *mem_alloc(size_t size)
{
    cell *b, *c;
    u_int rest, avail;

    size = (size + 3) & ~3;
    for (c = free_head; c; c = c->next) {
        if (size < c->size)
            break;
    }
    if (c == 0)
        return 0;
    avail = c->size - sizeof(cell);
    rest = avail - size;
    b = c;
    if (rest) {
        c = (cell *)((char *)b + (size + sizeof(cell)));
        b->size = size;
        c->size = rest;
        if ((c->next = b->next))
            c->next->prev = c;
        else
            free_tail = c;
        if ((c->prev = b->prev))
            c->prev->next = c;
        else
            free_head = c;
    } else {
        UNLINK_CELL(c, free_head, free_tail);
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
        b->prev->next = b;
        busy_tail = b;
    } else {
        if ((b->prev = c->prev))
            b->prev->next = b;
        else
            busy_head = b;
        b->next = c;
        c->prev = b;
    }
    return b + 1;
}

static void mem_free(void *p)
{
    cell *b, *x;

    if (p) {
        b = (cell *)p - 1;
        UNLINK_CELL(b, busy_head, busy_tail);
        x = b;
        while (x->next == NEXTCELL(x))
            x = x->next;
        x = NEXTCELL(x);
        if (x < cell_hi) {
            if ((b->prev = x->prev))
                b->prev->next = b;
            else
                free_head = b;
            b->next = x;
            x->prev = b;
        } else {
            b->next = 0;
            if ((b->prev = free_tail))
                b->prev->next = b;
            else
                free_head = b;
            free_tail = b;
        }
        if (b->prev && NEXTCELL(b->prev) == b) {
            b->prev->size += b->size + sizeof(cell);
            b = b->prev;
            if ((b->next = b->next->next))
                b->next->prev = b;
            else
                free_tail = b;
        }
        if (b->next && NEXTCELL(b) == b->next) {
            b->size += b->next->size + sizeof(cell);
            if ((b->next = b->next->next))
                b->next->prev = b;
            else
                free_tail = b;
        }
    }
}

int sceInsockInitMemory(void *ptr, u_int size)
{
    cell *c = ptr;
    u_int mis = (u_int)c & 3;

    if (mis) {
        if (size < mis)
            return -1;
        c = (cell *)((char *)c + mis);
        size -= mis;
    }
    if (size < sizeof(cell))
        return -1;
    free_tail = free_head = c;
    c->prev = 0;
    c->next = 0;
    c->size = size - sizeof(cell);
    cell_hi = (cell *)((char *)(cell_lo = c) + size);
    sceInsockMallocFunction = mem_alloc;
    sceInsockFreeFunction = mem_free;
    return 0;
}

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

/* the link fields of a thread, a socket, or a socket's listen or accept queue */
#define UNLINK(p, head, tail)               \
    if ((p)->prev)                          \
        (p)->prev->next = (p)->next;        \
    else                                    \
        head = (p)->next;                   \
    if ((p)->next)                          \
        (p)->next->prev = (p)->prev;        \
    else                                    \
        tail = (p)->prev

static inline void unlink_thread(thread_info *t)
{
    thread_info *next = t->next;

    if (t->prev)
        t->prev->next = next;
    else
        thread_head = next;
    if (t->next)
        t->next->prev = t->prev;
    else
        thread_tail = t->prev;
}

static inline void unlink_socket(sock *p)
{
    sock *next = p->next;

    if (p->prev)
        p->prev->next = next;
    else
        socket_head = next;
    if (p->next)
        p->next->prev = p->prev;
    else
        socket_tail = p->prev;
}

thread_info *thread_enter(int keep)
{
    int tid = GetThreadId();
    thread_info *t;

    if (block() < 0)
        return 0;
    for (t = thread_head; t; t = t->next) {
        if (tid == t->tid)
            goto found;
    }
    if (++thread_count >= 256) {
        t = thread_tail;
        unlink_thread(t);
        sceLibnetTerminate(&t->libnet);
        my_free(t->buf);
        my_free(t);
        thread_count--;
    }
    t = my_malloc(sizeof(thread_info));
    if (t == 0)
        goto found;
    t->tid = tid;
    t->bufsize = 0x800;
    t->stacksize = 0x2000;
    t->prio = 0x20;
    t->buf = my_malloc(WORK_SIZE(t->bufsize) + 63);
    if (t->buf == 0) {
        my_free(t);
        thread_count--;
        unblock();
        return 0;
    }
    t->abuf = (u_int *)(((int)t->buf + 63) & ~63);
    if (sceLibnetInitialize(&t->libnet, WORK_SIZE(t->bufsize), t->stacksize, t->prio) < 0) {
        my_free(t->buf);
        my_free(t);
        thread_count--;
        unblock();
        return 0;
    }
    if ((t->next = thread_head))
        t->next->prev = t;
    else
        thread_tail = t;
    thread_head = t;
    t->prev = 0;
found:
    if (keep == 0)
        t->err = 0;
    return t;
}

static int thread_leave(thread_info *t, int err)
{
    t->err = err;
    if (sceInsockErrnoMode)
        *__errno() = err;
    unblock();
    return err ? -1 : 0;
}

int *__sceInsockErrnoLoc(void)
{
    static int enomem = 12;
    thread_info *t = thread_enter(1);

    if (t == 0)
        return &enomem;
    unblock();
    return &t->err;
}

int *__sceInsockHErrnoLoc(void)
{
    static int netdb_internal = -1;
    thread_info *t = thread_enter(1);

    if (t == 0)
        return &netdb_internal;
    unblock();
    return &t->herr;
}

static sock *socket_info(int s)
{
    sock *p;

    for (p = socket_head; p; p = p->next) {
        if (s == p->id)
            return p;
    }
    return 0;
}

static void conv_addr_to_inet(sceInetAddress *d, const struct in_addr *s)
{
    memset(d, 0, sizeof(*d));
    *(u_int *)d->data = sceInsockHtonl(s->s_addr);
}

static void conv_addr_from_inet(struct in_addr *d, const sceInetAddress *s)
{
    d->s_addr = sceInsockHtonl(*(u_int *)s->data);
}

static int conv_port_to_inet(int port)
{
    if (port == 0)
        return -1;
    return sceInsockHtons(port);
}

static unsigned short conv_port_from_inet(int port)
{
    return sceInsockHtons(port);
}

/* libnet's error codes to errno */
static int conv_errno(int e)
{
    switch (e) {
    case 0:
        return 0;
    case -500:
        return 116;
    case -501:
        return 113;
    case -502:
        return 16;
    case -503:
        return 115;
    case -504:
        return 12;
    case -505:
    case -506:
        return 125;
    case -507:
        return 127;
    case -508:
        return 128;
    case -509:
        return 110;
    case -510:
        return 104;
    case -511:
        return 111;
    case -512:
    case -513:
        return 22;
    case -514:
        return 118;
    }
    return -1;
}

int unused_socket_id(void)
{
    sock *p, *q;
    int id;

    for (id = 0;; id++) {
        for (p = socket_head; p; p = p->next) {
            if (id == p->id)
                break;
            for (q = p->lhead; q; q = q->next) {
                if (id == q->id)
                    break;
            }
            if (q)
                break;
            for (q = p->ahead; q; q = q->next) {
                if (id == q->id)
                    break;
            }
            if (q)
                break;
        }
        if (p == 0)
            break;
    }
    return id;
}

int sceInsockSetSifMBindRpcValue(u_int bufsize, int stacksize, int prio)
{
    thread_info *t = thread_enter(0);

    if (t == 0)
        return -1;
    sceLibnetTerminate(&t->libnet);
    my_free(t->buf);
    t->stacksize = stacksize;
    t->prio = prio;
    t->bufsize = bufsize;
    t->buf = my_malloc(WORK_SIZE(bufsize) + 63);
    if (t->buf == 0) {
        unlink_thread(t);
        my_free(t);
        thread_count--;
        return thread_leave(t, 12);
    }
    t->abuf = (u_int *)(((int)t->buf + 63) & ~63);
    if (sceLibnetInitialize(&t->libnet, WORK_SIZE(t->bufsize), t->stacksize, t->prio) < 0) {
        unlink_thread(t);
        my_free(t);
        thread_count--;
        return thread_leave(t, 22);
    }
    return thread_leave(t, 0);
}

int sceInsockSetRecvTimeout(int s, int ms)
{
    thread_info *t = thread_enter(0);
    sock *so;

    if (t == 0)
        return -1;
    so = socket_info(s);
    if (so == 0)
        return thread_leave(t, 9);
    so->rtimeo = ms;
    thread_leave(t, 0);
    return 0;
}

int sceInsockSetSendTimeout(int s, int ms)
{
    thread_info *t = thread_enter(0);
    sock *so;

    if (t == 0)
        return -1;
    so = socket_info(s);
    if (so == 0)
        return thread_leave(t, 9);
    so->stimeo = ms;
    thread_leave(t, 0);
    return 0;
}

int sceInsockSetShutdownTimeout(int s, int ms)
{
    thread_info *t = thread_enter(0);
    sock *so;

    if (t == 0)
        return -1;
    so = socket_info(s);
    if (so == 0)
        return thread_leave(t, 9);
    so->shtimeo = ms;
    thread_leave(t, 0);
    return 0;
}

int sceInsockAbort(int s, int flags)
{
    thread_info *t = thread_enter(0);
    sock *so, *p;
    int r;

    if (t == 0)
        return -1;
    so = socket_info(s);
    if (so == 0)
        return thread_leave(t, 9);
    if (so->cid) {
        unblock();
        r = sceInetAbort(&t->libnet, t->abuf, so->cid, flags);
        if (block() < 0)
            return thread_leave(t, -1);
        if (r < 0)
            return thread_leave(t, conv_errno(r));
    }
    for (p = so->lhead; p; p = p->next) {
        if (p->cid) {
            unblock();
            sceInetAbort(&t->libnet, t->abuf, p->cid, flags);
            if (block() < 0)
                return thread_leave(t, -1);
        }
    }
    for (p = so->ahead; p; p = p->next) {
        if (p->cid) {
            unblock();
            sceInetAbort(&t->libnet, t->abuf, p->cid, flags);
            if (block() < 0)
                return thread_leave(t, -1);
        }
    }
    thread_leave(t, 0);
    return 0;
}


void thread_terminate(thread_info *t)
{
    unlink_thread(t);
    sceLibnetTerminate(&t->libnet);
    my_free(t->buf);
    my_free(t);
    thread_count--;
}


int sceInsockTerminate(int tid)
{
    thread_info *t;

    if (tid == 0)
        tid = GetThreadId();
    if (block() < 0)
        return -1;
    if (tid == -1) {
        while ((t = thread_head) != 0)
            thread_terminate(t);
    } else {
        for (t = thread_head; t; t = t->next) {
            if (tid == t->tid) {
                thread_terminate(t);
                break;
            }
        }
    }
    if (thread_count <= 0) {
        DeleteSema(sema_id);
        sema_id = -1;
        return 0;
    }
    unblock();
    return 0;
}

int sceInsockSocket(int family, int type, int protocol)
{
    thread_info *t = thread_enter(0);
    sock *so;
    int id;

    if (t == 0)
        return -1;
    if (family != 2)
        return thread_leave(t, 96);
    id = unused_socket_id();
    switch (type) {
    case 2:
        type = 0;
        break;
    case 1:
    case 3:
        break;
    default:
        return thread_leave(t, 107);
    }
    so = my_malloc(sizeof(sock));
    if (so == 0)
        return thread_leave(t, 12);
    memset(so, 0, sizeof(sock));
    so->param.type = type;
    so->id = id;
    so->rtimeo = -1;
    so->stimeo = -1;
    so->shtimeo = -1;
    so->next = socket_head;
    if (socket_head)
        socket_head->prev = so;
    else
        socket_tail = so;
    socket_head = so;
    so->prev = 0;
    thread_leave(t, 0);
    return id;
}

int sceInsockBind(int s, const struct sockaddr_in *addr, int len)
{
    thread_info *t = thread_enter(0);
    sock *so, *p;
    int port;

    if (t == 0)
        return -1;
    so = socket_info(s);
    if (so == 0)
        return thread_leave(t, 9);
    if (len != 16)
        return thread_leave(t, 22);
    if (addr->sin_family != 2)
        return thread_leave(t, 106);
    port = conv_port_to_inet(addr->sin_port);
    for (p = socket_head; p; p = p->next) {
        if (port == p->param.local_port)
            return thread_leave(t, 112);
    }
    so->param.local_port = port;
    return thread_leave(t, 0);
}

int sceInsockConnect(int s, const struct sockaddr_in *addr, int len)
{
    thread_info *t = thread_enter(0);
    sock *so;
    int r;

    if (t == 0)
        return -1;
    so = socket_info(s);
    if (so == 0)
        return thread_leave(t, 9);
    if (len != 16)
        return thread_leave(t, 22);
    if (addr->sin_family != 2)
        return thread_leave(t, 106);
    conv_addr_to_inet(&so->param.remote_addr, &addr->sin_addr);
    so->param.remote_port = conv_port_to_inet(addr->sin_port);
    if (so->param.local_port == 0)
        so->param.local_port = -1;
    unblock();
    r = sceInetCreate(&t->libnet, t->abuf, &so->param);
    if (block() < 0)
        return thread_leave(t, -1);
    if (r <= 0)
        return thread_leave(t, conv_errno(r));
    so->cid = r;
    unblock();
    r = sceInetOpen(&t->libnet, t->abuf, so->cid, -1);
    if (block() < 0)
        return thread_leave(t, -1);
    if (r < 0)
        return thread_leave(t, conv_errno(r));
    return thread_leave(t, 0);
}

int add_listen(thread_info *t, sock *so)
{
    int id = unused_socket_id();
    sock *p;
    int r;

    p = my_malloc(sizeof(sock));
    if (p == 0)
        return 12;
    memset(p, 0, sizeof(sock));
    p->id = id;
    p->param = so->param;
    p->rtimeo = -1;
    p->stimeo = -1;
    p->shtimeo = -1;
    if ((p->prev = so->ltail))
        p->prev->next = p;
    else
        so->lhead = p;
    p->next = 0;
    so->ltail = p;
    unblock();
    r = sceInetCreate(&t->libnet, t->abuf, &p->param);
    if (block() < 0)
        return -1;
    if (r <= 0) {
        if (p->next)
            p->next->prev = p->prev;
        else
            so->ltail = p->prev;
        if (p->prev)
            p->prev->next = p->next;
        else
            so->lhead = p->next;
        my_free(p);
        return conv_errno(r);
    }
    p->cid = r;
    unblock();
    r = sceInetOpen(&t->libnet, t->abuf, p->cid, 0);
    if (block() < 0)
        return -1;
    if (r < 0 && r != -500)
        return conv_errno(r);
    return 0;
}

int sceInsockListen(int s, int backlog)
{
    thread_info *t = thread_enter(0);
    sceInetInfo info;
    sock *so;
    int i, r;

    if (t == 0)
        return -1;
    so = socket_info(s);
    if (so == 0)
        return thread_leave(t, 9);
    if (so->param.type != 1)
        return thread_leave(t, 95);
    so->param.type = 2;
    if (so->param.local_port == 0)
        so->param.local_port = -1;
    for (i = 0; i < backlog; i++) {
        r = add_listen(t, so);
        if (r)
            return thread_leave(t, r);
        if (i == 0 && so->param.local_port == -1) {
            unblock();
            r = sceInetControl(&t->libnet, t->abuf, so->lhead->cid, 1, &info, sizeof(info));
            if (block() < 0)
                return thread_leave(t, -1);
            if (r < 0)
                return thread_leave(t, conv_errno(r));
            so->param.local_port = info.local_port;
        }
    }
    return thread_leave(t, 0);
}

int sceInsockAccept(int s, struct sockaddr_in *addr, int *len)
{
    thread_info *t = thread_enter(0);
    sceInetInfo info;
    sock *so, *p;
    int r;

    if (t == 0)
        return -1;
    if ((u_int)*len < 16)
        return thread_leave(t, 22);
    so = socket_info(s);
    if (so == 0)
        return thread_leave(t, 9);
    if (so->param.type != 2)
        return thread_leave(t, 95);
    p = so->lhead;
    if (p == 0)
        return thread_leave(t, -1);
    if ((so->lhead = p->next))
        p->next->prev = 0;
    else
        so->ltail = 0;
    if ((p->next = so->ahead))
        p->next->prev = p;
    else
        so->atail = p;
    p->prev = 0;
    so->ahead = p;
    unblock();
    r = sceInetOpen(&t->libnet, t->abuf, p->cid, -1);
    if (block() < 0) {
        r = -1;
        goto fail_accept;
    }
    if (r < 0 && r != -507) {
        r = conv_errno(r);
        goto fail_accept;
    }
    UNLINK(p, so->ahead, so->atail);
    if ((p->next = socket_head))
        p->next->prev = p;
    else
        socket_tail = p;
    p->prev = 0;
    socket_head = p;
    r = add_listen(t, so);
    if (r)
        goto fail_socket;
    unblock();
    r = sceInetControl(&t->libnet, t->abuf, p->cid, 1, &info, sizeof(info));
    if (block() < 0) {
        r = -1;
        goto fail_socket;
    }
    if (r < 0) {
        r = conv_errno(r);
        goto fail_socket;
    }
    addr->sin_family = 2;
    conv_addr_from_inet(&addr->sin_addr, &info.remote_adr);
    addr->sin_port = conv_port_from_inet(info.remote_port);
    *len = 16;
    thread_leave(t, 0);
    return p->id;
fail_accept:
    UNLINK(p, so->ahead, so->atail);
    sceInetClose(&t->libnet, t->abuf, p->cid, 0);
    my_free(p);
    return thread_leave(t, r);
fail_socket:
    unlink_socket(p);
    sceInetClose(&t->libnet, t->abuf, p->cid, 0);
    my_free(p);
    return thread_leave(t, r);
}

int connect_check(thread_info *t, sock *so)
{
    int r;

    if (so->cid == 0) {
        if (so->param.type != 0 && so->param.type != 3)
            return 128;
        memset(&so->param.remote_addr, 0, sizeof(sceInetAddress));
        so->param.remote_port = 0;
        if (so->param.local_port == 0)
            so->param.local_port = -1;
        r = sceInetCreate(&t->libnet, t->abuf, &so->param);
        if (r <= 0)
            return conv_errno(r);
        so->cid = r;
        r = sceInetOpen(&t->libnet, t->abuf, r, -1);
        if (r < 0)
            return conv_errno(r);
    }
    return 0;
}

ssize_t sceInsockSend(int s, const void *buf, u_int len, int flags)
{
    const char *p = buf;
    thread_info *t;
    sock *so;
    int fl, r, n, sent = 0;

    t = thread_enter(0);
    if (t == 0)
        return -1;
    so = socket_info(s);
    if (so == 0)
        return thread_leave(t, 9);
    if ((so->param.type == 0 || so->param.type == 3) && t->bufsize < len)
        return thread_leave(t, 22);
    r = connect_check(t, so);
    if (r)
        return thread_leave(t, r);
    if (flags & 1)
        fl = 2;
    else
        fl = 0;
    while (len) {
        n = t->bufsize < len ? t->bufsize : len;
        unblock();
        r = sceInetSend(&t->libnet, t->abuf, so->cid, p, n, &fl, so->stimeo);
        if (block() < 0)
            return thread_leave(t, -1);
        if (r < 0)
            return thread_leave(t, conv_errno(r));
        p += r;
        len -= r;
        sent += r;
        if (r < n)
            break;
    }
    if (sent == 0 && so->stimeo >= 0)
        return thread_leave(t, 11);
    thread_leave(t, 0);
    return sent;
}

ssize_t sceInsockRecv(int s, void *buf, u_int len, int flags)
{
    char *p = buf;
    thread_info *t;
    sock *so;
    int fl, r, n, waitall, got = 0;

    t = thread_enter(0);
    if (t == 0)
        return -1;
    so = socket_info(s);
    if (so == 0)
        return thread_leave(t, 9);
    if ((so->param.type == 0 || so->param.type == 3) && t->bufsize < len)
        return thread_leave(t, 22);
    r = connect_check(t, so);
    if (r)
        return thread_leave(t, r);
    fl = 0;
    waitall = flags & 0x40;
    while (len) {
        n = len;
        if (t->bufsize < n)
            n = t->bufsize;
        unblock();
        r = sceInetRecv(&t->libnet, t->abuf, so->cid, p, n, &fl, so->rtimeo);
        if (block() < 0)
            return thread_leave(t, -1);
        if (r < 0)
            return thread_leave(t, conv_errno(r));
        p += r;
        len -= r;
        got += r;
        if (fl & 6)
            break;
        if (waitall && (u_int)(so->param.type - 1) < 2)
            continue;
        if (r < n)
            break;
    }
    if (got == 0 && so->rtimeo >= 0 && !(fl & 4))
        return thread_leave(t, 11);
    thread_leave(t, 0);
    return got;
}

ssize_t sceInsockSendto(int s, const void *buf, u_int len, int flags, const struct sockaddr_in *to, int tolen)
{
    sceInetAddress addr;
    thread_info *t;
    sock *so;
    int fl, r, port;

    t = thread_enter(0);
    if (t == 0)
        return -1;
    so = socket_info(s);
    if (so == 0)
        return thread_leave(t, 9);
    if (so->param.type != 0 && so->param.type != 3)
        return thread_leave(t, 95);
    if (t->bufsize < len)
        return thread_leave(t, 22);
    r = connect_check(t, so);
    if (r)
        return thread_leave(t, r);
    fl = 0;
    conv_addr_to_inet(&addr, &to->sin_addr);
    port = conv_port_to_inet(to->sin_port);
    unblock();
    r = sceInetSendTo(&t->libnet, t->abuf, so->cid, buf, len, &fl, &addr, port, so->stimeo);
    if (block() < 0)
        return thread_leave(t, -1);
    if (r < 0)
        return thread_leave(t, conv_errno(r));
    thread_leave(t, 0);
    return r;
}

ssize_t sceInsockRecvfrom(int s, void *buf, u_int len, int flags, struct sockaddr_in *from, int *fromlen)
{
    sceInetAddress addr;
    thread_info *t;
    sock *so;
    int fl, r, port;

    t = thread_enter(0);
    if (t == 0)
        return -1;
    if ((u_int)*fromlen < 16)
        return thread_leave(t, 22);
    so = socket_info(s);
    if (so == 0)
        return thread_leave(t, 9);
    if (so->param.type != 0 && so->param.type != 3)
        return thread_leave(t, 95);
    if (t->bufsize < len)
        return thread_leave(t, 22);
    r = connect_check(t, so);
    if (r)
        return thread_leave(t, r);
    fl = 0;
    conv_addr_to_inet(&addr, &from->sin_addr);
    port = conv_port_to_inet(from->sin_port);
    unblock();
    r = sceInetRecvFrom(&t->libnet, t->abuf, so->cid, buf, len, &fl, &addr, &port, so->rtimeo);
    if (block() < 0)
        return thread_leave(t, -1);
    if (r < 0)
        return thread_leave(t, conv_errno(r));
    from->sin_family = 2;
    conv_addr_from_inet(&from->sin_addr, &addr);
    from->sin_port = conv_port_from_inet(port);
    *fromlen = 16;
    thread_leave(t, 0);
    return r;
}


int sceInsockShutdown(int s, int how)
{
    thread_info *t = thread_enter(0);
    sock *so, *p, *prev;
    int r;

    if (t == 0)
        return -1;
    so = socket_info(s);
    if (so == 0)
        return thread_leave(t, 9);
    r = 0;
    if (so->cid) {
        unblock();
        r = sceInetClose(&t->libnet, t->abuf, so->cid, so->shtimeo);
        if (block() < 0)
            return thread_leave(t, -1);
    }
    prev = so->prev;
    if (so->next)
        so->next->prev = prev;
    else
        socket_tail = prev;
    if (so->prev)
        so->prev->next = so->next;
    else
        socket_head = so->next;
    while ((p = so->lhead) != 0) {
        so->lhead = p->next;
        if (p->cid) {
            unblock();
            sceInetClose(&t->libnet, t->abuf, p->cid, 0);
            if (block() < 0)
                return thread_leave(t, -1);
        }
        my_free(p);
    }
    my_free(so);
    if (r < 0)
        return thread_leave(t, conv_errno(r));
    return thread_leave(t, 0);
}

int sceInsockPoll(sceInetPollFd *fds, int nfds, int ms)
{
    thread_info *t = thread_enter(0);
    sceInetPollFd *p;
    sock *so;
    int *ids;
    int i, r, cid;

    if (t == 0)
        return -1;
    if (fds == 0 || nfds <= 0)
        return thread_leave(t, 22);
    ids = my_malloc(nfds * sizeof(int));
    if (ids == 0)
        return thread_leave(t, 12);
    for (i = 0; i < nfds; i++)
        ids[i] = fds[i].cid;
    for (i = 0, p = fds; i < nfds; i++, p++) {
        so = socket_info(p->cid);
        if (so == 0) {
            p->cid = 0;
            continue;
        }
        if (so->param.type == 2 && so->lhead) {
            cid = so->lhead->cid;
        } else {
            if (connect_check(t, so)) {
                p->cid = 0;
                continue;
            }
            cid = so->cid;
        }
        p->cid = cid;
    }
    unblock();
    r = sceInetPoll(&t->libnet, t->abuf, fds, nfds, ms);
    if (block() < 0) {
        my_free(ids);
        return thread_leave(t, -1);
    }
    for (i = 0; i < nfds; i++)
        fds[i].cid = ids[i];
    my_free(ids);
    if (r < 0)
        return thread_leave(t, conv_errno(r));
    thread_leave(t, 0);
    return r;
}

int sceInsockSendFin(int s, int flags)
{
    thread_info *t = thread_enter(0);
    sock *so;
    int r;

    if (t == 0)
        return -1;
    so = socket_info(s);
    if (so == 0)
        return thread_leave(t, 9);
    unblock();
    r = sceInetControl(&t->libnet, t->abuf, so->cid, 16, &flags, 4);
    if (block() < 0)
        return thread_leave(t, -1);
    if (r < 0)
        return thread_leave(t, conv_errno(r));
    return thread_leave(t, 0);
}

int sceInsockGetsockopt(int s, int level, int optname, void *optval, int *optlen)
{
    sceInetAddress addr;
    thread_info *t;
    sock *so;
    int r = -1, size, fl;

    t = thread_enter(0);
    if (t == 0)
        return -1;
    so = socket_info(s);
    if (so == 0)
        return thread_leave(t, 9);
    if (level == 6) {
        if (so->cid == 0)
            return thread_leave(t, 9);
        if ((u_int)(so->param.type - 1) >= 2 || optname != 1)
            return thread_leave(t, 109);
        size = 4;
    } else if (level == 0) {
        if (so->param.type != 0)
            return thread_leave(t, 109);
        if (optname == 9)
            size = 4;
        else if (optname == 10)
            size = 4;
        else if (optname == 11)
            size = 4;
        else
            return thread_leave(t, 109);
        r = connect_check(t, so);
        if (r)
            return thread_leave(t, r);
    } else {
        return thread_leave(t, 109);
    }
    if (optval == 0 || optlen == 0 || (u_int)*optlen < 4)
        return thread_leave(t, 22);
    unblock();
    if (level == 6 && optname == 1) {
        r = sceInetControl(&t->libnet, t->abuf, so->cid, 2, &fl, 4);
        *(int *)optval = fl & 1;
    } else if (level == 0) {
        if (optname == 9) {
            r = sceInetControl(&t->libnet, t->abuf, so->cid, 5, &addr, sizeof(addr));
            conv_addr_from_inet(optval, &addr);
        } else if (optname == 10) {
            r = sceInetControl(&t->libnet, t->abuf, so->cid, 7, optval, 4);
        } else if (optname == 11) {
            r = sceInetControl(&t->libnet, t->abuf, so->cid, 9, optval, 4);
        }
    }
    if (block() < 0)
        return thread_leave(t, -1);
    if (r < 0)
        return thread_leave(t, conv_errno(r));
    *optlen = size;
    return thread_leave(t, 0);
}

int sceInsockSetsockopt(int s, int level, int optname, const void *optval, int optlen)
{
    sceInetAddress addr;
    sceInetAddress m1[2];
    sceInetAddress m2[2];
    thread_info *t;
    sock *so;
    int r = -1, size, fl;

    t = thread_enter(0);
    if (t == 0)
        return -1;
    so = socket_info(s);
    if (so == 0)
        return thread_leave(t, 9);
    if (level == 6) {
        if (so->cid == 0)
            return thread_leave(t, 109);
        if ((u_int)(so->param.type - 1) >= 2 || optname != 1)
            return thread_leave(t, 109);
        size = 4;
    } else if (level == 0) {
        if (so->param.type != 0)
            return thread_leave(t, 109);
        if (optname == 9)
            size = 4;
        else if (optname == 10)
            size = 4;
        else if (optname == 11)
            size = 4;
        else if (optname == 12)
            size = 8;
        else if (optname == 13)
            size = 8;
        else
            return thread_leave(t, 109);
        r = connect_check(t, so);
        if (r)
            return thread_leave(t, r);
    } else {
        return thread_leave(t, 109);
    }
    if (optval == 0 || (u_int)optlen < size)
        return thread_leave(t, 22);
    unblock();
    if (level == 6 && optname == 1) {
        fl = *(const int *)optval != 0;
        r = sceInetControl(&t->libnet, t->abuf, so->cid, 3, &fl, 4);
    } else if (level == 0) {
        if (optname == 9) {
            conv_addr_to_inet(&addr, optval);
            r = sceInetControl(&t->libnet, t->abuf, so->cid, 4, &addr, sizeof(addr));
        } else if (optname == 10) {
            r = sceInetControl(&t->libnet, t->abuf, so->cid, 6, (void *)optval, size);
        } else if (optname == 11) {
            r = sceInetControl(&t->libnet, t->abuf, so->cid, 8, (void *)optval, size);
        } else if (optname == 12) {
            conv_addr_to_inet(&m1[0], optval);
            conv_addr_to_inet(&m1[1], (const struct in_addr *)optval + 1);
            r = sceInetControl(&t->libnet, t->abuf, so->cid, 10, m1, sizeof(m1));
        } else if (optname == 13) {
            conv_addr_to_inet(&m2[0], optval);
            conv_addr_to_inet(&m2[1], (const struct in_addr *)optval + 1);
            r = sceInetControl(&t->libnet, t->abuf, so->cid, 11, m2, sizeof(m2));
        }
    }
    if (block() < 0)
        return thread_leave(t, -1);
    if (r < 0)
        return thread_leave(t, conv_errno(r));
    return thread_leave(t, 0);
}

int _get_peer_or_sock_name(int s, struct sockaddr_in *addr, int *len, int peer)
{
    sceInetInfo info;
    thread_info *t;
    sock *so, *p;
    int r;

    t = thread_enter(0);
    if (t == 0)
        return -1;
    if ((u_int)*len < 16)
        return thread_leave(t, 22);
    so = socket_info(s);
    if (so == 0)
        return thread_leave(t, 9);
    if (so->cid == 0) {
        if (peer)
            return thread_leave(t, 22);
        if (so->param.type != 2 || (p = so->lhead) == 0 || p->cid == 0)
            return thread_leave(t, 9);
        so = p;
    }
    unblock();
    r = sceInetControl(&t->libnet, t->abuf, so->cid, 1, &info, sizeof(info));
    if (block() < 0)
        return thread_leave(t, -1);
    if (r < 0)
        return thread_leave(t, conv_errno(r));
    addr->sin_family = 2;
    if (peer) {
        conv_addr_from_inet(&addr->sin_addr, &info.remote_adr);
        addr->sin_port = conv_port_from_inet(info.remote_port);
    } else {
        conv_addr_from_inet(&addr->sin_addr, &info.local_adr);
        addr->sin_port = conv_port_from_inet(info.local_port);
    }
    *len = 16;
    return thread_leave(t, 0);
}

int sceInsockGetsockname(int s, struct sockaddr_in *addr, int *len)
{
    return _get_peer_or_sock_name(s, addr, len, 0);
}

int sceInsockGetpeername(int s, struct sockaddr_in *addr, int *len)
{
    return _get_peer_or_sock_name(s, addr, len, 1);
}

struct hostent *sceInsockGethostbyname(const char *name)
{
    sceInetAddress addr;
    struct hostent *hp = &static_hostent;
    thread_info *t;
    int r;

    t = thread_enter(0);
    if (t == 0)
        return 0;
    t->herr = 0;
    unblock();
    r = sceInetName2Address(&t->libnet, t->abuf, 0x41, &addr, name, 0, 0);
    if (block() < 0) {
        t->herr = -1;
        thread_leave(t, -1);
        return 0;
    }
    if (r < 0) {
        if (r == -500 || r == -515) {
            t->herr = 1;
            thread_leave(t, 0);
        } else if (r == -516) {
            t->herr = 2;
            thread_leave(t, 0);
        } else if (r == -517) {
            t->herr = 3;
            thread_leave(t, 0);
        } else if (r == -518) {
            t->herr = 4;
            thread_leave(t, 0);
        } else {
            t->herr = -1;
            thread_leave(t, conv_errno(r));
        }
        return 0;
    }
    hp->h_name = 0;
    hp->h_aliases = &static_aliases;
    hp->h_addrtype = 2;
    hp->h_length = 4;
    conv_addr_from_inet(&static_in_addr, &addr);
    t->herr = 0;
    static_h_addr_list[0] = (char *)&static_in_addr;
    hp->h_addr_list = static_h_addr_list;
    thread_leave(t, 0);
    return hp;
}

struct hostent *sceInsockGethostbyaddr(const char *addr, int len, int type)
{
    sceInetAddress a;
    struct hostent *hp = &static_hostent;
    thread_info *t;
    int r;

    t = thread_enter(0);
    if (t == 0)
        return 0;
    if (type != 2) {
        t->herr = -1;
        thread_leave(t, 106);
        return 0;
    }
    if (len != 4) {
        t->herr = -1;
        thread_leave(t, 22);
        return 0;
    }
    t->herr = 0;
    unblock();
    conv_addr_to_inet(&a, (const struct in_addr *)addr);
    r = sceInetAddress2Name(&t->libnet, t->abuf, 0x40, static_h_name, sizeof(static_h_name), &a, 0, 0);
    if (block() < 0) {
        t->herr = -1;
        thread_leave(t, -1);
        return 0;
    }
    if (r < 0) {
        if (r == -500 || r == -515) {
            t->herr = 1;
            thread_leave(t, 0);
        } else if (r == -516) {
            t->herr = 2;
            thread_leave(t, 0);
        } else if (r == -517) {
            t->herr = 3;
            thread_leave(t, 0);
        } else if (r == -518) {
            t->herr = 4;
            thread_leave(t, 0);
        } else {
            t->herr = -1;
            thread_leave(t, conv_errno(r));
        }
        return 0;
    }
    hp->h_name = static_h_name;
    hp->h_aliases = &static_aliases;
    hp->h_addrtype = type;
    hp->h_length = len;
    bcopy(addr, &static_in_addr, 4);
    t->herr = 0;
    static_h_addr_list[0] = (char *)&static_in_addr;
    hp->h_addr_list = static_h_addr_list;
    thread_leave(t, 0);
    return hp;
}

int sceInsockAbortGethostbyname(const char *name)
{
    thread_info *t = thread_enter(0);

    if (t == 0)
        return -1;
    unblock();
    sceInetAbort(&t->libnet, t->abuf, 0, 0x52534c56);
    if (block() < 0)
        return thread_leave(t, -1);
    return thread_leave(t, 0);
}

int sceInsockAbortGethostbyaddr(const char *addr, int len, int type)
{
    return sceInsockAbortGethostbyname(0);
}
