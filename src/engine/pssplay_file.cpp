// The file of a film: opening it on the disc or on the host, and reading it. (The film player itself: pssplay.cpp.)

struct sceCdlFILE {
    unsigned int lsn;           // 0x00
    unsigned int size;          // 0x04
    char name[16];              // 0x08
    unsigned char date[8];
    unsigned int flag;
};

struct sceCdRMode {
    unsigned char trycount;
    unsigned char spindlctrl;
    unsigned char datapattern;
    unsigned char pad;
};

struct StrFile {
    int isOnCD;                 // 0x00
    int size;                   // 0x04
    sceCdlFILE file;            // 0x08
    void *iopBuf;               // 0x2C
    int fd;                     // 0x30
};

#define STMNBLK 0

extern "C" {
extern StrFile infile;
extern int isStrFileInit;
extern int nonBlockReadReq;

int sceCdStRead(unsigned int sectors, unsigned int *buffer, unsigned int mode, unsigned int *error);
int sceRead(int fd, void *buffer, int size);
int sceIoctl(int fd, int request, void *argument);

int strFileRead(void *buffer, int size)
{
    int done;
    unsigned int error;
    int busy;
    if (infile.isOnCD) {
        done = sceCdStRead(size >> 11, (unsigned int *)buffer, STMNBLK, &error) << 11;
    } else {
        if (!nonBlockReadReq) {
            sceRead(infile.fd, buffer, size);
            nonBlockReadReq = 1;
        }
        sceIoctl(infile.fd, 1, &busy);
        done = 0;
        if (!busy) {
            nonBlockReadReq = 0;
            done = size;
        }
    }
    return done;
}
}
