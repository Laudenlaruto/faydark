// VIESFParse chunk readers that loop over sub-objects.

class VIObjFile {
public:
    int ReadBegin(unsigned short &type, unsigned short &version);
    int NumSubObjects();
    int ReadEnd();
};

class VIESFParse {
public:
    int ParseSurfaceArray();
    int ParseZoneActors();
    int ParseZoneResources();
    int ParseZoneStaticLightings();
    int ParseSurface();
    int ParseZoneRoomActors();
    int ParseZoneResource();
    int ParseZoneRoomStaticLightings();

    char pad0[0x24];
    VIObjFile *mFile;
};

int VIESFParse::ParseSurfaceArray()
{
    unsigned short type;
    unsigned short version;
    int i;

    if (mFile->ReadBegin(type, version) < 0 || type != 0x1001) {
        return -1;
    }
    for (i = 0; i < mFile->NumSubObjects(); i++) {
        if (ParseSurface() < 0) {
            return -1;
        }
    }
    return mFile->ReadEnd() < 0 ? -1 : 0;
}

int VIESFParse::ParseZoneActors()
{
    unsigned short type;
    unsigned short version;
    int i;

    if (mFile->ReadBegin(type, version) < 0 || type != 0x3290) {
        return -1;
    }
    for (i = 0; i < mFile->NumSubObjects(); i++) {
        if (ParseZoneRoomActors() < 0) {
            return -1;
        }
    }
    return mFile->ReadEnd() < 0 ? -1 : 0;
}

int VIESFParse::ParseZoneResources()
{
    unsigned short type;
    unsigned short version;
    int i;

    if (mFile->ReadBegin(type, version) < 0 || type != 0x3100) {
        return -1;
    }
    for (i = 0; i < mFile->NumSubObjects(); i++) {
        if (ParseZoneResource() < 0) {
            return -1;
        }
    }
    return mFile->ReadEnd() < 0 ? -1 : 0;
}

int VIESFParse::ParseZoneStaticLightings()
{
    unsigned short type;
    unsigned short version;
    int i;

    if (mFile->ReadBegin(type, version) < 0 || type != 0x32B0) {
        return -1;
    }
    for (i = 0; i < mFile->NumSubObjects(); i++) {
        if (ParseZoneRoomStaticLightings() < 0) {
            return -1;
        }
    }
    return mFile->ReadEnd() < 0 ? -1 : 0;
}
