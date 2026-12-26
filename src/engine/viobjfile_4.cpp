// srs/VIObjFile.

struct VIObjHeader {
    unsigned short type;
    unsigned short version;
    int size;
    int subObjects;
    int unknownC[5];
};

class VIObjFile {
public:
    int NumSubObjects();
    int ObjectSize();
    int ObjectType();
    int ObjectVersion();
    char unknown0[0xE8];
    int depth;
    int unknownEC;
    VIObjHeader headers[10];
};

int VIObjFile::NumSubObjects()
{
    if (depth < 0)
        return -1;
    return headers[depth].subObjects;
}

int VIObjFile::ObjectSize()
{
    if (depth < 0)
        return 0;
    return headers[depth].size;
}

int VIObjFile::ObjectType()
{
    if (depth < 0)
        return 0;
    return headers[depth].type;
}

int VIObjFile::ObjectVersion()
{
    if (depth < 0)
        return 0;
    return headers[depth].version;
}
