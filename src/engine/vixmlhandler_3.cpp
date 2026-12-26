// srs/VIXMLHandler: the callback stack.

struct VIXMLCallbackData;
typedef void (*VIXMLCallback)(VIXMLCallbackData);

template <class T> class VIList {
public:
    int Begin() const;
    int End() const;
    int Size() const;
    int Erase(int it);
    T &operator[](int it) const { return *(T *)it; }
    char unknown0[0xC];
};

class VIXMLHandler {
public:
    void PopXMLCallbackFunction();
    VIList<VIXMLCallback> callbacks;
    VIXMLCallback current;          // 0x0C
};

void VIXMLHandler::PopXMLCallbackFunction()
{
    if (callbacks.Size()) {
        callbacks.Erase(callbacks.Begin());
        int it = callbacks.Begin();
        if (it != callbacks.End())
            current = callbacks[it];
        else
            current = 0;
    }
}
