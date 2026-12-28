// VIWndGenericRenderer: files from the server. The classes are partial.

class VIFlatFile {
public:
    char *GetFileData();
    int GetFileLength();
};

class VIWndGenericRenderer {
public:
    void ParseHostsFile(VIFlatFile *file);
    void ParseConfigFile(VIFlatFile *file);
    void ParseHostsBuffer(const char *text);
    void ParseConfigBuffer(const char *text);
};

void VIWndGenericRenderer::ParseHostsFile(VIFlatFile *file)
{
    if (file) {
        const char *text = file->GetFileData();
        int size = file->GetFileLength();
        if (text && size > 0)
            ParseHostsBuffer(text);
    }
}

void VIWndGenericRenderer::ParseConfigFile(VIFlatFile *file)
{
    if (file) {
        const char *text = file->GetFileData();
        int size = file->GetFileLength();
        if (text && size > 0)
            ParseConfigBuffer(text);
    }
}
