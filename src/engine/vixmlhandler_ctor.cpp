// VIXMLHandler constructor.

class VIXMLCallbackData;

template <class T>
class VIList {
public:
    VIList();

    char pad[0xC];
};

class VIXMLHandler {
public:
    VIXMLHandler();

    VIList<void (*)(VIXMLCallbackData)> mCallbacks;
    int fC;
    int f10;
};

VIXMLHandler::VIXMLHandler()
{
    f10 = 0;
    fC = 0;
}
