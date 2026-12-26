// VIFile CD drive readiness.

extern "C" int sceCdDiskReady(int mode);

class VIFile {
public:
    static int sIopStream;
    int CDDiskReady(int mode);
};

#ifdef NONMATCHING
// matches only with -G0 (retail engine uses no gp-relative access)
int VIFile::CDDiskReady(int mode)
{
    if (!sIopStream) {
        return sceCdDiskReady(mode);
    }
    return 2;
}
#endif
