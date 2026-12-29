// VICSFFile: Parse. The classes are partial.

extern "C" int printf(const char *format, ...);

class VIESFParse;
class VIScene;

class VIFile {
public:
    VIFile();
    ~VIFile();
    int Open(const char *name, int mode);
    int Open(const void *data, long size, int mode, long limit);

    long unknown[24];
};

class VICSFFile {
public:
    int Parse(const char *name, VIESFParse &parse, VIScene &scene);
    int Parse(VIFile &file, VIESFParse &parse, VIScene &scene);
    int Parse(void *data, long size, VIESFParse &parse, VIScene &scene);
};

int VICSFFile::Parse(const char *name, VIESFParse &parse, VIScene &scene)
{
    VIFile file;
    printf("Decompressing %s\n", name);
    if (file.Open(name, 33) < 0)
        return -1;
    if (Parse(file, parse, scene) < 0)
        return -1;
    return 0;
}

int VICSFFile::Parse(void *data, long size, VIESFParse &parse, VIScene &scene)
{
    VIFile file;
    printf("Decompressing memory file (%d bytes)\n", size);
    if (file.Open(data, size, 33, size) < 0)
        return -1;
    if (Parse(file, parse, scene) < 0)
        return -1;
    return 0;
}
