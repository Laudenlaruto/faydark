// VIWadFile: the directory of the archive, by the names' hash. The class is partial.

extern "C" char *strcpy(char *to, const char *from);

class VIWadFile {
public:
    struct Entry {
        int hash;               // 0x00
        int unknown[3];
    };

    Entry *LookupEntry(const char *name);
    int HashStringLowercase(const char *name);

    char pad0[192];
    int count;                  // 0xC0
    Entry *entries;             // 0xC4
};

VIWadFile::Entry *VIWadFile::LookupEntry(const char *name)
{
    int hash = HashStringLowercase(name);
    Entry *result = 0;
    for (int i = 0; i < count; i++) {
        if (entries[i].hash == hash) {
            result = &entries[i];
            break;
        }
    }
    return result;
}

int VIWadFile::HashStringLowercase(const char *name)
{
    char text[256];
    char *p = text;
    strcpy(p, name);
    int hash = 0;
    while (*p) {
        if (*p >= 'A' && *p <= 'Z')
            *p += 'a' - 'A';
        hash = hash * 131 + *p;
        p++;
    }
    return hash;
}
