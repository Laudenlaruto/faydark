// srs/VIXMLHandler.

struct _xmlNode;
extern "C" char *xmlGetProp(_xmlNode *node, const char *name);

class VIXMLCallbackData {
public:
    char *GetAttribute(const char *name);
    char unknown0[8];
    _xmlNode *node;
};

char *VIXMLCallbackData::GetAttribute(const char *name)
{
    if (!node || !name)
        return 0;
    return xmlGetProp(node, name);
}
