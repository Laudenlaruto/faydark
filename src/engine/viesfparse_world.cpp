// VIESFParse::ParseWorld.

class VIObjFile {
public:
    int ReadBegin(unsigned short &type, unsigned short &version);
};

class VIESFParse {
public:
    int ParseWorld(int index);
    int ParseWorldObj(int index);

    char pad0[0x24];
    VIObjFile *mFile;
};

int VIESFParse::ParseWorld(int index)
{
    unsigned short type;
    unsigned short version;

    if (mFile->ReadBegin(type, version) < 0)
        return -1;
    if (type != 0x8000)
        return -1;
    return ParseWorldObj(index) < 0 ? -1 : 0;
}
