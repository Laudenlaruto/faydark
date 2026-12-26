// srs/VIWadFile.

class VIFile {
public:
    VIFile();
    char unknown0[0xC0];
};

class VIWadFile : public VIFile {
public:
    VIWadFile();
    int fC0;
    int fC4;
};

VIWadFile::VIWadFile()
{
    fC0 = 0;
    fC4 = 0;
}
