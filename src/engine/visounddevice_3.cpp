// srs/VISoundDevice.

class VILNode;

class VILList {
public:
    VILNode *RemHead();
    void AddTail(VILNode *node);
    char unknown0[0xC];
};

class VISoundDevice {
public:
    VILNode *NewPlayback();
    char unknown0[0xCD4];
    VILList used;
    VILList free;
};

VILNode *VISoundDevice::NewPlayback()
{
    VILNode *node = free.RemHead();
    if (node)
        used.AddTail(node);
    return node;
}
