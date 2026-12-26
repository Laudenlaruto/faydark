// srs/VIFile.

class VIFile {
public:
    int Flush();
    int BufferFlush();
    int Eof();
    int handle;
    int unknown4;
    int eof;
    char unknownC[0x30 - 0xC];
    int f30;
    int f34;
    int f38;
};

int VIFile::Flush()
{
    if (handle >= 0)
        BufferFlush();
    return 0;
}

int VIFile::Eof()
{
    if (handle >= 0 || f30 || f38)
        return eof;
    return -1;
}
