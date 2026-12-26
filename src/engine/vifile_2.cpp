// Small accessors of srs/VIFile_2. The classes are partial: only the members these functions touch.

class VIFile {
public:
    ~VIFile();
    void Close();
    long long Tell();
    int AsynchAlignment();
    static void EnableIopStreaming(int enable);
    static int IsIopStreamingEnabled();

    static int sIopStream;

    char pad0[0x10 - 0x0];
    long long f10;
};

long long VIFile::Tell()
{
    return f10;
}

int VIFile::AsynchAlignment()
{
    return 2048;
}

VIFile::~VIFile()
{
    Close();
}

void VIFile::EnableIopStreaming(int enable)
{
    sIopStream = enable;
}

int VIFile::IsIopStreamingEnabled()
{
    return sIopStream;
}
