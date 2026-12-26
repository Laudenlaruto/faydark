// VIFlatFile constructor.
enum VIFlatFileType { VIFLATFILE_0 };
class VIFlatFile {
public:
    int f0, f4, f8;
    VIFlatFileType type;    // 0x0C
    VIFlatFile(VIFlatFileType t);
    virtual ~VIFlatFile();
};

VIFlatFile::VIFlatFile(VIFlatFileType t)
{
    type = t;
    f8 = -1;
    f4 = 0;
    f0 = 0;
}
