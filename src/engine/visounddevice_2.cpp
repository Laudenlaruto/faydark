// srs/VISoundDevice.

class VILNode {
public:
    VILNode();
    void Remove();
    char unknown0[0x10];
};

class VILList {
public:
    VILList();
    void AddTail(VILNode *node);
    char unknown0[0xC];
};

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
