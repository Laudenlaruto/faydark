// VIESFParse zone chunk readers.
#include "viobjfile.h"

class VIESFParse {
public:
    int ParseZoneBase(unsigned long tag);
    int ParseZoneRoomStaticLightings();
    int ParseZoneBaseObj();
    int ParseZoneRoomStaticLightingsObj();

    char pad[0x24];
    VIObjFile *mFile;
};

int VIESFParse::ParseZoneBase(unsigned long tag)
{
    unsigned short type;
    unsigned short version;

    if (mFile->ReadBegin(tag, type, version) < 0) {
        return -1;
    }
    if (type != 0x3200) {
        return -1;
    }
    return ParseZoneBaseObj();
}

int VIESFParse::ParseZoneRoomStaticLightings()
{
    unsigned short type;
    unsigned short version;

    if (mFile->ReadBegin(type, version) < 0) {
        return -1;
    }
    if (type != 0x3290) {
        return -1;
    }
    return ParseZoneRoomStaticLightingsObj();
}
