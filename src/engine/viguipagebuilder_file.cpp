// VIGUIPageBuilder: BuildPageFromFile. The classes are partial.

extern "C" {
void *malloc(unsigned int size);
void free(void *p);
void *memset(void *p, int c, unsigned int size);
}

class VIFile {
public:
    enum SeekOrigin { SEEK_START, SEEK_UNKNOWN, SEEK_END };

    VIFile();
    ~VIFile();
    int Open(const char *name, int mode);
    void Close();
    int Seek(long to, SeekOrigin origin);
    long Tell();
    int Read(void *to, int size);

    long unknown[24];
};

class VIGUIPage {
public:
    void SetName(const char *name);
};

class VIGUIPageBuilder {
public:
    VIGUIPage *BuildPageFromFile(const char *name);
    VIGUIPage *BuildPageFromBuffer(const char *buffer, int size);
};

VIGUIPage *VIGUIPageBuilder::BuildPageFromFile(const char *name)
{
    VIFile file;
    if (!name)
        return 0;
    if (file.Open(name, 33) != 0)
        return 0;
    file.Seek(0, VIFile::SEEK_END);
    int size = file.Tell();
    if (size <= 0)
        return 0;
    char *buffer = (char *)malloc(size + 1);
    memset(buffer, 0, size + 1);
    file.Seek(0, VIFile::SEEK_UNKNOWN);
    file.Read(buffer, size);
    file.Close();
    VIGUIPage *page = BuildPageFromBuffer(buffer, size);
    free(buffer);
    if (!page)
        return 0;
    page->SetName(name);
    return page;
}
