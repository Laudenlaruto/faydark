// VIXMLCallbackData: what the parser hands to a handler.

class VIXMLHandler;
struct _xmlNode;
enum VIXMLCallbackType {};

class VIXMLCallbackData {
public:
    VIXMLCallbackData(VIXMLHandler *newHandler, VIXMLCallbackType newType, void *newData, _xmlNode *newNode, char *newText);
    void SetCallbackType(VIXMLCallbackType newType);

    VIXMLCallbackType type;     // 0x00
    void *data;                 // 0x04
    _xmlNode *node;             // 0x08
    char *text;                 // 0x0C
    VIXMLHandler *handler;      // 0x10
};

VIXMLCallbackData::VIXMLCallbackData(VIXMLHandler *newHandler, VIXMLCallbackType newType, void *newData, _xmlNode *newNode, char *newText)
{
    handler = newHandler;
    SetCallbackType(newType);
    data = newData;
    node = newNode;
    text = newText;
}
