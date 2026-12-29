// VISoundDevice destructor.
#include "vilist.h"

class VISoundDevice {
public:
    ~VISoundDevice();

    char pad0[0xCD4];
    VILList mList0;
    VILList mList1;
    char padCEC[4];
    VILList mList2;
    VILList mList3;
    char padD08[4];
    VILList mList4;
    VILList mList5;
};

VISoundDevice::~VISoundDevice()
{
}
