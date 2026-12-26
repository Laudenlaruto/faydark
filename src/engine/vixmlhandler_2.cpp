// srs/VIXMLHandler.

struct VIXMLCallbackData;
typedef void (*VIXMLCallback)(VIXMLCallbackData);

template <class T> class VIList {
public:
    int Begin() const;
    int Insert(const T &value, int where);
    char unknown0[0xC];
};

class VIXMLHandler {
public:
    void PushXMLCallbackFunction(VIXMLCallback callback);
    VIList<VIXMLCallback> callbacks;
    VIXMLCallback current;
};

void VIXMLHandler::PushXMLCallbackFunction(VIXMLCallback callback)
{
    if (callback) {
        callbacks.Insert(callback, callbacks.Begin());
        current = callback;
    }
}
