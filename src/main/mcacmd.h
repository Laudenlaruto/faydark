// The queue of memory card commands (unit main/MCA_Process).
#ifndef MCACMD_H
#define MCACMD_H

struct queueCmd {
    int cmd;
    int a;
    int b;
    int c;
};

extern queueCmd commandQueue[256];
extern int queueEnd;
extern int queueStart;

#endif
