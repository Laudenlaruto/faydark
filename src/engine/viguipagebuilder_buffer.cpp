// VIGUIPageBuilder::BuildPageFromBuffer.

struct VIXMLCallbackData {
    int f[8];
};

typedef void (*VIXMLCallback)(VIXMLCallbackData);

template <class T> class VIList {
public:
    ~VIList();

    char pad[0x20];
};

class VIXMLHandler {
public:
    VIXMLHandler();
    ~VIXMLHandler() {}
    void SetClientData(void *data);
    void PushXMLCallbackFunction(VIXMLCallback callback);
    void Parse(const char *buffer, int length);

    VIList<VIXMLCallback> mCallbacks;
};

void TopLevelXMLHandler(VIXMLCallbackData data);

class VIGUIPage;

class VIGUIPageBuilder {
public:
    VIGUIPage *BuildPageFromBuffer(const char *buffer, int length);

    VIGUIPage *mPage;
};

VIGUIPage *VIGUIPageBuilder::BuildPageFromBuffer(const char *buffer, int length)
{
    if (!buffer || length <= 0) {
        return 0;
    }
    VIXMLHandler handler;
    handler.SetClientData(this);
    handler.PushXMLCallbackFunction(TopLevelXMLHandler);
    handler.Parse(buffer, length);
    return mPage;
}
