// VIFile: opening a file of the disc, and waiting for the drive. The class is partial.

struct sceCdlFILE {
    unsigned int lsn;           // 0x00
    unsigned int size;
    char name[16];
    unsigned char date[8];
    unsigned int flag;
};

struct sceCdRMode {
    unsigned char trycount;     // 0x00
    unsigned char spindlctrl;
    unsigned char datapattern;
    unsigned char pad;
};

extern "C" {
int printf(const char *format, ...);
int sceCdSync(int mode);
int sceCdGetError(void);
int sceCdDiskReady(int mode);
int sceCdRead(unsigned int sector, unsigned int sectors, void *to, sceCdRMode *mode);
}
void VIEEFileDelay(int ticks);
int VICdStreamSync(int mode);
int VICdStreamStatus();
int VICdStreamDiskReady();
int VICdStreamRead(unsigned int sector, unsigned int sectors, void *to, int mode);

class VIString {
public:
    static int snprintf(char *text, int size, const char *format, ...);
    static char *strupr(char *text);
};

class VIFile {
public:
    int Open(const char *name, int newMode);
    int CDSync(int wait);
    int CDDiskReady(int wait);
    int CDSearchFile(sceCdlFILE *found, const char *name);
    int BufferClear();

    static int sIopStream;

    int handle;                 // 0x00
    int mode;                   // 0x04
    int atEnd;                  // 0x08
    int fC;
    long position;              // 0x10
    int unknown18[12];
    sceCdlFILE file;            // 0x48
    sceCdRMode readMode;        // 0x6C
    int reading;                // 0x70
    unsigned int readSector;    // 0x74
    unsigned int readSectors;   // 0x78
    void *readTo;               // 0x7C
    sceCdRMode *lastMode;       // 0x80
    int unknown84[13];
    char *memory;               // 0xB8
    char *buffer;               // 0xBC: aligned
};

int VIFile::Open(const char *name, int newMode)
{
    mode = newMode;
    if (newMode & 1) {
    } else if (newMode & 2) {
    } else if (!(newMode & 4)) {
        return -1;
    }
    char path[256];
    VIString::snprintf(path, sizeof(path), "%s\\%s;1", "", name);
    VIString::strupr(path);
    for (int i = 0; path[i]; i++) {
        if (path[i] == '/')
            path[i] = '\\';
    }
    CDDiskReady(0);
    if (!CDSearchFile(&file, path)) {
        printf("VIEEFile: Unable to locate %s\n", path);
        return -1;
    }
    if (!sIopStream) {
        readMode.trycount = 20;
        readMode.spindlctrl = 1;
        readMode.datapattern = 0;
    }
    printf("VIEEFile: %s opened\n", path);
    handle = 0;
    position = 0;
    BufferClear();
    if (!(mode & 0x40)) {
        memory = new char[0x8010];
        if (!memory)
            return -1;
        buffer = (char *)((int)(memory + 16) & -16);
    }
    atEnd = 0;
    return 0;
}

// A read that failed is begun again as soon as the disc is ready.
int VIFile::CDSync(int wait)
{
    int result;
    if (!sIopStream) {
        result = sceCdSync(wait);
        if (result == 0) {
            while (sceCdGetError() && reading) {
                printf("CDSync: Error %d, restarting previous read\n", sceCdGetError());
                while (sceCdDiskReady(0) != 2) {
                    printf("CDSync: Waiting for disk ready\n");
                    VIEEFileDelay(480);
                }
                sceCdSync(0);
                sceCdRead(readSector, readSectors, readTo, lastMode);
                result = sceCdSync(0);
            }
            reading = 0;
        }
    } else {
        result = VICdStreamSync(wait);
        if (result == 0) {
            while (VICdStreamStatus() && reading) {
                printf("CDSync: Error %d, restarting previous read\n", VICdStreamStatus());
                while (VICdStreamDiskReady() < 0) {
                    printf("CDSync: Waiting for disc ready\n");
                    VIEEFileDelay(480);
                }
                VICdStreamSync(0);
                VICdStreamRead(readSector, readSectors, readTo, 2);
                result = VICdStreamSync(0);
            }
            reading = 0;
        }
    }
    return result;
}
