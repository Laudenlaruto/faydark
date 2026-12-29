// srs/VISoundDevice.
#include "vilist.h"

class VIPlayback : public VILNode {
};

class VISoundDevice {
public:
    void DeletePlayback(VIPlayback *playback);
    char unknown0[0xCE0];
    VILList freePlaybacks;
};

void VISoundDevice::DeletePlayback(VIPlayback *playback)
{
    playback->Remove();
    freePlaybacks.AddTail(playback);
}
