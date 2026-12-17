// Unit main/MCA_Process.

extern int MCA_Formatted[2][4];     // per memory card slot and port: formatted, -1 until known
extern int MCA_Present[2][4];       // per memory card slot and port: card present

extern int checkResults;
extern "C" int sceMcSync(int mode, int *cmd, int *result);
int commandQueueEmpty();

// Whether a memory card command is still going: results are being checked, the card library is busy, or commands are queued.
int MCA_Busy()
{
    if (checkResults == 1)
        return 1;
    if (sceMcSync(1, 0, 0) == 0)
        return 1;
    return commandQueueEmpty() == 0;
}

struct queueCmd {
    int cmd;
    int a;
    int b;
    int c;
};

extern queueCmd commandQueue[256];
extern int queueStart;
extern int MCA_Result;
extern int MCA_Port;
extern int MCA_Slot;
extern int MCA_FileOpen;
extern int file;
extern int clearBytes;
extern int cardType;
extern char nullBuff[];
extern char MCA_DirContents[];
extern "C" int sceMcOpen(int port, int slot, const char *name, int mode);
extern "C" int sceMcClose(int fd);
extern "C" int sceMcSeek(int fd, int offset, int origin);
extern "C" int sceMcRead(int fd, void *buf, int size);
extern "C" int sceMcWrite(int fd, const void *buf, int size);
extern "C" int sceMcGetDir(int port, int slot, const char *name, unsigned mode, int maxent, char *table);
extern "C" int sceMcDelete(int port, int slot, const char *name);
extern "C" int sceMcGetInfo(int port, int slot, int *type, int *free, int *format);
extern "C" int sceMcFormat(int port, int slot);
extern "C" int sceMcChdir(int port, int slot, const char *newdir, int *curdir);
extern "C" int sceMcMkdir(int port, int slot, const char *name);
void serviceResult(queueCmd *cmd, int *result);

#ifdef NONMATCHING
// Runs the memory card command queue: when the library is idle, collects the last result, then starts the command at the
// head of the queue; once a command has finished (clearBytes is -1) the head moves on. Returns whether anything is pending.
int MCA_Process(int *result)
{
    static queueCmd cq;
    int busy = sceMcSync(1, 0, &MCA_Result) == 0;
    if (!busy && checkResults) {
        serviceResult(&cq, result);
        checkResults = 0;
    }
    if (commandQueueEmpty() == 0 && !busy) {
        checkResults = 1;
        cq = commandQueue[queueStart];
        switch (cq.cmd) {
        case 0:
            MCA_FileOpen = 1;
            file = sceMcOpen(MCA_Port, MCA_Slot, (const char *)cq.a, cq.b);
            break;
        case 1:
            MCA_FileOpen = 0;
            sceMcClose(file);
        case 12:
        default:
            break;
        case 5:
            if (cq.a == 0) {
                if (clearBytes == -1)
                    clearBytes = cq.b;
                int n = 0x4000;
                if (clearBytes < n)
                    n = clearBytes;
                commandQueue[queueStart].b = n;
                cq.b = n;
                sceMcWrite(file, nullBuff, n);
                clearBytes -= n;
                if (clearBytes <= 0)
                    clearBytes = -1;
            } else {
                sceMcWrite(file, (void *)cq.a, cq.b);
            }
            break;
        case 3:
        case 4:
            sceMcRead(file, (void *)cq.a, cq.b);
            break;
        case 2:
            sceMcSeek(file, cq.a, cq.b);
            break;
        case 6:
            sceMcGetDir(MCA_Port, MCA_Slot, (const char *)cq.a, 0, 0x40, MCA_DirContents);
            break;
        case 7:
            sceMcDelete(MCA_Port, MCA_Slot, (const char *)cq.a);
            break;
        case 8:
            sceMcGetInfo(cq.a, cq.b, &cardType, (int *)cq.c, 0);
            break;
        case 9:
            sceMcFormat(cq.a, cq.b);
            break;
        case 10:
            sceMcChdir(MCA_Port, MCA_Slot, (const char *)cq.a, 0);
            break;
        case 11:
            sceMcMkdir(MCA_Port, MCA_Slot, (const char *)cq.a);
            break;
        }
        if (clearBytes == -1) {
            int next = queueStart + 1;
            if (next == 0x100)
                next = 0;
            queueStart = next;
        }
    }
    return commandQueueEmpty() == 0 || busy;
}
#endif

// Forgets everything known about the cards.
void MCA_ClearInfo()
{
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 4; j++) {
            MCA_Present[i][j] = 0;
            MCA_Formatted[i][j] = -1;
        }
    }
}
