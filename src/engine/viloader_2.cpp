// srs/VILoader.

class VIESFParse {
public:
    void SetProgressCallback(void (*callback)(void *), void *data);
    char unknown0[0x6B0 - 0x258];
};

class VILoader {
public:
    void SetProgressCallback(void (*callback)(void *), void *data);
    char unknown0[0x258];
    VIESFParse parser;
    void (*progressCallback)(void *);
    void *progressData;
};

void VILoader::SetProgressCallback(void (*callback)(void *), void *data)
{
    parser.SetProgressCallback(callback, data);
    progressCallback = callback;
    progressData = data;
}
