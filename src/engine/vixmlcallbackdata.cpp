// Small accessors of srs/VIXMLCallbackData. The classes are partial: only the members these functions touch.
enum VIXMLCallbackType { VIXMLCallbackType_0 };

struct VIXMLTag {
    char unknown0[8];
    const char *name;
};

class VIXMLCallbackData {
public:
    const char *GetTagName();
    VIXMLCallbackType GetCallbackType();
    char const *GetValue();
    int GetXMLHandler();
    void SetCallbackType(VIXMLCallbackType a0);
    int GetClientData();
    void SetValue(char const * a0);

    VIXMLCallbackType f0;
    int f4;
    VIXMLTag *tag;
    char const *fC;
    int f10;
};

class VIXMLHandler {
public:
    void *GetClientData();
    void SetClientData(void * a0);

    char pad0[0x10 - 0x0];
    void *f10;
};

int VIXMLCallbackData::GetXMLHandler()
{
    return f10;
}

void VIXMLCallbackData::SetCallbackType(VIXMLCallbackType a0)
{
    f0 = a0;
}

int VIXMLCallbackData::GetClientData()
{
    return f4;
}

void VIXMLCallbackData::SetValue(char const * a0)
{
    fC = a0;
}

void VIXMLHandler::SetClientData(void * a0)
{
    f10 = a0;
}

VIXMLCallbackType VIXMLCallbackData::GetCallbackType()
{
    return f0;
}

char const *VIXMLCallbackData::GetValue()
{
    return fC;
}

void *VIXMLHandler::GetClientData()
{
    return f10;
}

const char *VIXMLCallbackData::GetTagName()
{
    return tag ? tag->name : 0;
}
