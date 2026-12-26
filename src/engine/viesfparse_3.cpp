// srs/VIESFParse.

class VIObjFile {
public:
    int ReadBegin(unsigned short &type, unsigned short &version);
};

class VIESFParse {
public:
    int ParseMaterialPal();
    int ParseMaterialPalObj();
    char unknown0[0x24];
    VIObjFile *file;
};

int VIESFParse::ParseMaterialPal()
{
    unsigned short type;
    unsigned short version;
    if (file->ReadBegin(type, version) < 0)
        return -1;
    if (type != 0x1110)
        return -1;
    return ParseMaterialPalObj();
}
