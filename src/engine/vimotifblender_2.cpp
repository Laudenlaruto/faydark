// srs/VIParticleEmitter.
#include "vilist.h"

class VIMotifBlender : public VILNode {
public:
    VIMotifBlender();
    int f10;
    int f14;
    int f18;
};

VIMotifBlender::VIMotifBlender()
{
    f10 = 0;
    f14 = 0;
    f18 = 1;
}
