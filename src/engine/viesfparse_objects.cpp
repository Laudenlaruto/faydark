// VIESFParse: the kinds of objects in a file. The classes are partial.

class VIResourceDir;
class VIZoneRadialFlora;
template <class T> class VIArray;

class VIObjFile {
public:
    int ReadBegin(unsigned short &type, unsigned short &version);
    int ReadEnd();
    int NumSubObjects();
};

class VIESFParse {
public:
    int ParseParticleDefinition();
    int ParseParticleDefinitionObj();
    int ParseSurfaceArrayObj();
    int ParseSurface();
    int ParseSurfaceObj();
    int ParseHSpriteAnim();
    int ParseHSpriteAnimObj();
    int ParseStaticLighting(VIArray<int> &lights);
    int ParseStaticLightingObj(VIArray<int> &lights);
    int ParseZoneFlora();
    int ParseZoneFloraSpriteArray(VIZoneRadialFlora &flora);
    int ParseZoneFloraSets(VIZoneRadialFlora &flora);
    int ParseResourceDir(int index, VIResourceDir &directory);
    int ParseResourceDirObj(int index, VIResourceDir &directory);

    char pad0[12];
    int f0C;                    // 0x0C
    char pad10[28 - 16];
    char *zone;                 // 0x1C
    int f20;
    VIObjFile *file;            // 0x24
};

int VIESFParse::ParseParticleDefinition()
{
    unsigned short type, version;
    int result;
    if (file->ReadBegin(type, version) < 0)
        return -1;
    if (type != 0xC000) {
        result = -1;
        if (file->ReadEnd() < 0)
            return -1;
    } else {
        result = ParseParticleDefinitionObj();
        if (result < 0)
            return -1;
    }
    return result;
}

int VIESFParse::ParseSurfaceArrayObj()
{
    if (f0C) {
        for (int i = 0; i < file->NumSubObjects(); i++) {
            if (ParseSurface() < 0)
                return -1;
        }
    }
    return file->ReadEnd() < 0 ? -1 : 0;
}

int VIESFParse::ParseSurface()
{
    unsigned short type, version;
    if (file->ReadBegin(type, version) < 0)
        return -1;
    if (type != 0x1000)
        return -1;
    int result = ParseSurfaceObj();
    if (result < 0)
        return -1;
    return result;
}

int VIESFParse::ParseHSpriteAnim()
{
    unsigned short type, version;
    if (file->ReadBegin(type, version) < 0)
        return -1;
    if (type != 0x2600)
        return -1;
    int result = ParseHSpriteAnimObj();
    if (result < 0)
        return -1;
    return result;
}

int VIESFParse::ParseStaticLighting(VIArray<int> &lights)
{
    unsigned short type, version;
    if (file->ReadBegin(type, version) < 0)
        return -1;
    if (type != 0x6010)
        return -1;
    int result = ParseStaticLightingObj(lights);
    if (result < 0)
        return -1;
    return result;
}

int VIESFParse::ParseZoneFlora()
{
    unsigned short type, version;
    if (file->ReadBegin(type, version) < 0)
        return -1;
    if (type != 0x32D0)
        return -1;
    if (ParseZoneFloraSpriteArray(*(VIZoneRadialFlora *)(zone + 116)) < 0)
        return -1;
    if (ParseZoneFloraSets(*(VIZoneRadialFlora *)(zone + 116)) < 0)
        return -1;
    return file->ReadEnd() < 0 ? -1 : 0;
}

int VIESFParse::ParseResourceDir(int index, VIResourceDir &directory)
{
    unsigned short type, version;
    if (file->ReadBegin(type, version) < 0)
        return -1;
    if (type != 0xA000)
        return -1;
    return ParseResourceDirObj(index, directory) < 0 ? -1 : 0;
}
