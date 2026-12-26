// srs/VIFile.

class VIFile {
public:
    int IsAsynchComplete();
    int CDSync(int mode);
    int handle;
    char unknown4[0x30 - 4];
    int f30;
};

int VIFile::IsAsynchComplete()
{
    if (handle >= 0)
        return CDSync(1) == 0;
    return f30 ? 1 : -1;
}
