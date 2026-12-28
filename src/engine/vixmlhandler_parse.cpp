// srs/VIXMLHandler: walks through a document and names its elements to the callback. The class is partial.

struct _xmlDoc;
class VIXMLHandler;

struct _xmlNode {
    void *_private;             // 0x00
    int type;                   // 0x04
    const char *name;           // 0x08
    _xmlNode *children;         // 0x0C
    _xmlNode *last;             // 0x10
    _xmlNode *parent;           // 0x14
    _xmlNode *next;             // 0x18
    _xmlNode *prev;             // 0x1C
    _xmlDoc *doc;               // 0x20
    void *ns;                   // 0x24
    const char *content;        // 0x28
};

extern "C" {
int strcmp(const char *a, const char *b);
_xmlDoc *xmlParseMemory(const char *text, int size);
_xmlNode *xmlDocGetRootElement(_xmlDoc *document);
void xmlFreeDoc(_xmlDoc *document);
}

enum VIXMLCallbackType { VIXML_START, VIXML_END };

class VIXMLCallbackData {
public:
    VIXMLCallbackData(VIXMLHandler *newHandler, VIXMLCallbackType newType, void *newContext, _xmlNode *newNode, char *newText);
    void SetCallbackType(VIXMLCallbackType newType);
    void SetValue(const char *value);

    VIXMLCallbackType type;     // 0x00
    void *context;              // 0x04
    _xmlNode *node;             // 0x08
    const char *text;           // 0x0C
    VIXMLHandler *handler;      // 0x10
};

inline VIXMLCallbackData::VIXMLCallbackData(VIXMLHandler *newHandler, VIXMLCallbackType newType, void *newContext, _xmlNode *newNode, char *newText)
{
    handler = newHandler;
    SetCallbackType(newType);
    context = newContext;
    node = newNode;
    text = newText;
}

inline void VIXMLCallbackData::SetCallbackType(VIXMLCallbackType newType)
{
    type = newType;
}

inline void VIXMLCallbackData::SetValue(const char *value)
{
    text = value;
}

typedef void (*VIXMLCallback)(VIXMLCallbackData);

class VIXMLHandler {
public:
    void ParseChild(_xmlNode *node);
    int Parse(const char *text, int size);

    int callbacks[3];
    VIXMLCallback current;      // 0x0C
    void *context;              // 0x10
};

void VIXMLHandler::ParseChild(_xmlNode *node)
{
    if (current) {
        _xmlNode *child = node->children;
        VIXMLCallbackData data(this, VIXML_START, context, node, 0);
        current(data);
        while (child) {
            if (child->name) {
                if (strcmp(child->name, "text") != 0)
                    ParseChild(child);
                else
                    data.SetValue(child->content);
            }
            child = child->next;
        }
        data.SetCallbackType(VIXML_END);
        current(data);
    }
}

int VIXMLHandler::Parse(const char *text, int size)
{
    _xmlDoc *document = xmlParseMemory(text, size);
    if (document) {
        _xmlNode *root = xmlDocGetRootElement(document);
        if (root)
            ParseChild(root);
        xmlFreeDoc(document);
        return 0;
    }
    return 1;
}
