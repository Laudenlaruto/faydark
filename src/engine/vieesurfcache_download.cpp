// VIEESurfCache::Download.

class VISurface;
struct _sceDmaTag;

struct VIEESurfCacheInfo {
    char pad0[0x50];
    int key;
};

class VIEESurfCache {
public:
    int Download(VISurface &surface, VIEESurfCacheInfo &info, _sceDmaTag **tag);
    int ConstructDMAPacket(VISurface &surface, VIEESurfCacheInfo &info, _sceDmaTag **tag);

    static int Key[];

    char pad0[0x1C];
    int mDownloads;
};

int VIEESurfCache::Download(VISurface &surface, VIEESurfCacheInfo &info, _sceDmaTag **tag)
{
    if (ConstructDMAPacket(surface, info, tag) < 0) {
        return -1;
    }
    info.key = Key[0]++;
    mDownloads++;
    return 0;
}
