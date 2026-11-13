/* main/QueueInit: Sony SDK libkernl, the console (tty) input queue. */

typedef struct {
    int size;       /* 0x00 */
    int count;      /* 0x04 */
    char *read;     /* 0x08 */
    char *write;    /* 0x0C */
    char buf[256];  /* 0x10 */
} Queue;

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
