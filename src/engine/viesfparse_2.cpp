// srs/VIESFParse.

class VIObjFile {
public:
    int ReadBegin(unsigned short &type, unsigned short &version);
};

class VIESFParse {
public:
    int ParseActor();
    int ParseActorObj();
    char unknown0[0x24];
    VIObjFile *file;
};

int VIESFParse::ParseActor()
{
    unsigned short type;
    unsigned short version;
    if (file->ReadBegin(type, version) < 0)
        return -1;
    if (type != 0x6000)
        return -1;
    return ParseActorObj();
}
