// VIWadFile destructor.

class VIFile {
public:
    ~VIFile();
};

class VIWadFile {
public:
    ~VIWadFile();

    VIFile mMember;
};

VIWadFile::~VIWadFile()
{
}
