// The static members of VIRaster, and the initialiser of its unit. The class is partial.
#include "vieesurfcache.h"

// Entries of the microprogram. The labels are addresses in the memory of the VU, so the assembler does not know their distances.
extern "C" long VIRInit[], VIRMaterial[], VIRStrip[], VIRStrip2[], VIRStrip3[], VIRStrip4[], VIRStrip5[], VIRStrip6[], VIRFan[];

class VIRaster {
public:
    static int ColorMatrix;
    static int PrimBuffer1;
    static int PrimBuffer2;
    static int ObjectBlendsBuffer;
    static int PreTransBuffer;
    static int RenderFlags;
    static int RInitOffset;
    static int RMaterialOffset;
    static int RStripOffset;
    static int RStrip2Offset;
    static int RStrip3Offset;
    static int RStrip4Offset;
    static int RStrip5Offset;
    static int RStrip6Offset;
    static int RFanOffset;
};

int VIRaster::ColorMatrix = 15;
int VIRaster::PrimBuffer1 = 21;
int VIRaster::PrimBuffer2 = 314;
int VIRaster::ObjectBlendsBuffer = 612;
int VIRaster::PreTransBuffer = 932;
int VIRaster::RenderFlags = 964;
int VIRaster::RInitOffset = 0;
int VIRaster::RMaterialOffset = VIRMaterial - VIRInit;
int VIRaster::RStripOffset = VIRStrip - VIRInit;
int VIRaster::RStrip2Offset = VIRStrip2 - VIRInit;
int VIRaster::RStrip3Offset = VIRStrip3 - VIRInit;
int VIRaster::RStrip4Offset = VIRStrip4 - VIRInit;
int VIRaster::RStrip5Offset = VIRStrip5 - VIRInit;
int VIRaster::RStrip6Offset = VIRStrip6 - VIRInit;
int VIRaster::RFanOffset = VIRFan - VIRInit;

VIEESurfCache SurfCache;
