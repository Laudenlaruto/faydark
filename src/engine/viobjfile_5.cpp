// srs/VIObjFile.

class VIFile {
public:
    VIFile();
};

class VIObjFile : public VIFile {
public:
    VIObjFile();
    void ResetState();
};

VIObjFile::VIObjFile()
{
    ResetState();
}
