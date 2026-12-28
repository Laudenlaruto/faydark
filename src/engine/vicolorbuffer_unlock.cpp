// VIColorBuffer: Unlock. The class is partial.

struct VIColor32;
struct _sceDmaTag;

class VIColorBuffer {
public:
    int Unlock();

    static VIColor32 *pBuildSource;
    static _sceDmaTag *pBuildDMATag;
    static int BuildVQSource;
    static int BuildI;
    static int BuildM;
    static int BuildMLeft;
    static int BuildPLeft;
    static int BuildP;

    int unknown[2];
    int locked;                 // 0x08
};

int VIColorBuffer::Unlock()
{
    if (!locked)
        return -1;
    locked = 0;
    pBuildSource = 0;
    pBuildDMATag = 0;
    BuildVQSource = 0;
    BuildI = 0;
    BuildM = -1;
    BuildMLeft = 0;
    BuildP = -1;
    BuildPLeft = 0;
    return 0;
}
