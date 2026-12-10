// MCA_Cmd (main/MCA_Process), apart from the headers.
struct queueCmd {
    int cmd;
    int a;
    int b;
    int c;
};

extern queueCmd commandQueue[256];
extern int queueEnd;
extern int queueStart;

// Queues a memory card command; when the queue wraps onto its start, waits a little.
#ifdef NONMATCHING
// unverified: left by an interrupted run
void MCA_Cmd(int cmd, int a, int b, int c)
{
    queueCmd *q = &commandQueue[queueEnd];
    int next = queueEnd + 1;
    if (next == 0x100)
        next = 0;
    q->cmd = cmd;
    q->a = a;
    q->b = b;
    q->c = c;
    queueEnd = next;
    if (queueEnd == queueStart) {
        int i = 0xFF;
        do {
            i -= 0x20;
        } while (i >= 0);
    }
}
#endif
