/* main/QueueInit: Sony SDK libkernl, the console (tty): input queue, read, write and the DECI2 handler. */

typedef struct {
    int size;       /* 0x00 */
    volatile int count; /* 0x04 */
    char *read;     /* 0x08 */
    char *write;    /* 0x0C */
    char buf[256];  /* 0x10 */
} Queue;

typedef struct {
    unsigned short length;      /* 0x00 */
    unsigned short reserved;    /* 0x02 */
    unsigned short protocol;    /* 0x04 */
    char source;                /* 0x06 */
    char destination;           /* 0x07 */
    int status;                 /* 0x08 */
    char data[308];             /* 0x0C */
} TtyPacket;

typedef struct {
    volatile int socket;        /* 0x00 */
    volatile int wlen;          /* 0x04 */
    volatile int rlen;          /* 0x08 */
    volatile int wbusy;         /* 0x0C: a packet is on its way */
    TtyPacket *wptr;            /* 0x10 */
    TtyPacket *rptr;            /* 0x14 */
    Queue *queue;               /* 0x18 */
} TtyInfo;

extern TtyInfo tinfo;
extern TtyPacket wbuf;
extern TtyPacket rbuf;
#define UNCACHED(p) ((void *)((unsigned int)(p) | 0x20000000))

extern int kprintf(const char *fmt, ...);
extern int sceDeci2Open(unsigned short port, void *opt, void (*handler)(int, int, void *));
extern int sceDeci2ReqSend(int s, char dest);
extern void sceDeci2Poll(int s);
extern int sceDeci2ExRecv(int s, void *buf, unsigned short length);
extern int sceDeci2ExSend(int s, void *buf, unsigned short length);
extern int DIntr(void);
extern int EIntr(void);
extern void FlushCache(int op);

Queue *QueueInit(int size)
{
    static Queue q;

    q.size = size;
    q.count = 0;
    q.write = q.buf;
    q.read = q.buf;
    return &q;
}

void QueuePeekWriteDone(Queue *q)
{
    q->count++;
    q->write++;
    if (q->write == q->buf + q->size)
        q->write = q->buf;
}

void QueuePeekReadDone(Queue *q)
{
    q->count--;
    q->read++;
    if (q->read == q->buf + q->size)
        q->read = q->buf;
}

void sceTtyHandler(int event, int param, void *opt)
{
    TtyInfo *ti = opt;
    TtyPacket *pkt;
    int n;
    int sent;

    switch (event) {
    case 1:
    case 2:
        if (param) {
            if (ti->rlen + param > sizeof(TtyPacket))
                kprintf("TTY: packet size larger than expect\n");
            n = sceDeci2ExRecv(ti->socket, (char *)ti->rptr + ti->rlen, param);
            if (n < 0)
                kprintf("TTY: receive error");
            ti->rlen += n;
        } else {
            pkt = ti->rptr;
            for (n = 12; n < pkt->length; n++) {
                *ti->queue->write = ((char *)ti->rptr)[n];
                QueuePeekWriteDone(ti->queue);
            }
            ti->rlen = 0;
        }
        break;
    case 3:
        sent = sceDeci2ExSend(ti->socket, ti->wptr, ti->wlen);
        if (sent < 0) {
            kprintf("TTY: send err %d\n", sent);
            ti->wbusy = 0;
        } else {
            ti->wptr = (TtyPacket *)((char *)ti->wptr + sent);
            ti->wlen -= sent;
        }
        break;
    case 4:
        if (ti->wlen)
            kprintf("TTY: err ti->wlen=%08x\n", ti->wlen);
        ti->wbusy = 0;
        break;
    }
}

int sceTtyWrite(const char *buf, int len)
{
    int n = 0;
    int total = 0;
    int oi;
    TtyPacket *pkt;
    char *p;

    if (tinfo.wbusy)
        return -1;
    oi = DIntr();
    tinfo.wbusy = 1;
    pkt = tinfo.wptr = UNCACHED(&wbuf);
    p = pkt->data;
    while (len--) {
        if (*buf == '\n') {
            *p++ = '\r';
            n++;
            if (n >= 256)
                break;
        }
        *p++ = *buf++;
        n++;
        total++;
        if (n >= 256)
            break;
    }
    tinfo.wlen = n + 12;
    pkt->length = tinfo.wlen;
    if (sceDeci2ReqSend(tinfo.socket, pkt->destination) < 0) {
        tinfo.wbusy = 0;
        if (oi)
            EIntr();
        return -1;
    }
    while (tinfo.wbusy)
        sceDeci2Poll(tinfo.socket);
    if (oi)
        EIntr();
    return total;
}

int sceTtyRead(char *buf, int len)
{
    int i;

    for (i = 0; i < len; i++) {
        while (tinfo.queue->count == 0)
            ;
        buf[i] = *tinfo.queue->read;
        QueuePeekReadDone(tinfo.queue);
        if (buf[i] == '\n' || buf[i] == '\r')
            return i + 1;
    }
    return i;
}

int sceTtyInit(void)
{
    TtyPacket *pkt;

    FlushCache(0);
    tinfo.socket = sceDeci2Open(0x210, &tinfo, sceTtyHandler);
    if (tinfo.socket < 0)
        return 0;
    tinfo.wbusy = 0;
    tinfo.wlen = 0;
    tinfo.rlen = 0;
    tinfo.rptr = UNCACHED(&rbuf);
    pkt = tinfo.wptr = UNCACHED(&wbuf);
    pkt->reserved = 0;
    pkt->protocol = 0x210;
    pkt->source = 'E';
    pkt->destination = 'H';
    pkt->status = 0;
    tinfo.queue = QueueInit(256);
    return 1;
}
