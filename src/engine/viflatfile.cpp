// Small accessors of srs/VIFlatFile. The classes are partial: only the members these functions touch.

class VIFlatFile {
public:
    int GetFileData();
    int GetFileLength();
    int GetFileType();
    int GetFileName();

    int f0;
    int f4;
    int f8;
    int fC;
};

int VIFlatFile::GetFileData()
{
    return f4;
}

int VIFlatFile::GetFileLength()
{
    return f8;
}

int VIFlatFile::GetFileType()
{
    return fC;
}

int VIFlatFile::GetFileName()
{
    return f0;
}
