// The address of the realm server, when a file on the disc names another one.

class VIFile {
public:
    enum SeekOrigin { SEEK_CURRENT, SEEK_BEGIN, SEEK_END };

    VIFile();
    ~VIFile();
    int Open(const char *name, int mode);
    int Close();
    int Seek(long at, SeekOrigin origin);
    long Tell();
    int Read(void *to, int size);

    long unknown[24];
};

extern "C" {
int printf(const char *format, ...);
void *memset(void *to, int value, unsigned int size);
char *strchr(const char *text, int letter);
}

#ifdef NONMATCHING
// 58/67: the two instructions before the last destructor are the other way round.
char *LoadSRSServer()
{
    static char filebuf[512];
    VIFile file;
    if (file.Open("data/ui/srs.txt", 33) != 0)
        return 0;
    file.Seek(0, VIFile::SEEK_END);
    int size = file.Tell();
    if (size > 0) {
        memset(filebuf, 0, sizeof(filebuf));
        file.Seek(0, VIFile::SEEK_BEGIN);
        file.Read(filebuf, sizeof(filebuf));
        file.Close();
        char *end = strchr(filebuf, '\n');
        if (end)
            *end = 0;
        end = strchr(filebuf, '\r');
        if (end)
            *end = 0;
        printf("Loaded SRS server = %s\n", filebuf);
        return filebuf;
    }
    return 0;
}
#endif
