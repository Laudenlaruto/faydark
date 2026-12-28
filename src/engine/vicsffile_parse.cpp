// VICSFFile: Parse. The classes are partial.

extern "C" int printf(const char *format, ...);

class VIESFParse;
class VIScene;

class VIFile {
public:
    VIFile();
    ~VIFile();
    int Open(const char *name, int mode);

    long unknown[24];
};

class VICSFFile {
public:
    int Parse(const char *name, VIESFParse &parse, VIScene &scene);
    int Parse(VIFile &file, VIESFParse &parse, VIScene &scene);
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
