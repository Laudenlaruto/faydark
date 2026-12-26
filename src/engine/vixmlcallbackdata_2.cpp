// srs/VIXMLHandler: integer attributes. A partial class.

struct _xmlNode;
extern "C" char *xmlGetProp(_xmlNode *node, const char *name);
extern "C" int atoi(const char *s);
extern "C" void __wrap_free(void *p);

class VIXMLCallbackData {
public:
    int GetIntegerAttribute(const char *name, int value);

    int unknown0[2];
    _xmlNode *node;                 // 0x08
};

int VIXMLCallbackData::GetIntegerAttribute(const char *name, int value)
{
    char *s;
    if (!node || !name)
        s = 0;
    else
        s = xmlGetProp(node, name);
    if (s) {
        value = atoi(s);
        __wrap_free(s);
    }
    return value;
}
