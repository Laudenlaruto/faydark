// VIFile CD drive readiness.

extern "C" int sceCdDiskReady(int mode);

class VIFile {
public:
    static int sIopStream;
    int CDDiskReady(int mode);
};

int VIFile::CDDiskReady(int mode)
{
    if (!sIopStream) {
        return sceCdDiskReady(mode);
    }
    return 2;
}
