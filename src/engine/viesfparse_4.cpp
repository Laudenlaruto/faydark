// srs/VIESFParse.
#include "viobjfile.h"

class VIESFParse {
public:
    int ParseZoneRoomActors();
    int ParseZoneRoomActorsObj();
    char unknown0[0x24];
    VIObjFile *file;
};

int VIESFParse::ParseZoneRoomActors()
{
    unsigned short type;
    unsigned short version;
    if (file->ReadBegin(type, version) < 0)
        return -1;
    if (type != 0x3270)
        return -1;
    return ParseZoneRoomActorsObj();
}
