// Small accessors of srs/VICSFFile. The classes are partial: only the members these functions touch.

class VICSFFile {
public:
    VICSFFile();

    int f0;
    int f4;
};

VICSFFile::VICSFFile()
{
    f0 = 0;
    f4 = 0;
}
