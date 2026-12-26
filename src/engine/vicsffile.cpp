// Small accessors of srs/VICSFFile. The classes are partial: only the members these functions touch.

class VICSFFile {
public:
    VICSFFile();
    void SetProgressCallback(void (*a0)(void *), void *a1);

    int f0;
    int f4;
};

VICSFFile::VICSFFile()
{
    f0 = 0;
    f4 = 0;
}

void VICSFFile::SetProgressCallback(void (*a0)(void *), void *a1)
{
    f0 = (int)a0;
    f4 = (int)a1;
}
