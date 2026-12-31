// VIXMLHandler: walks through an XML text (libxml2) and calls a function at the start and the end of each tag.
#ifndef VIXMLHANDLER_H
#define VIXMLHANDLER_H

#include "vicontainers.h"

struct _xmlNode;
class VIXMLHandler;
class VIXMLCallbackData;

typedef void (*VIXMLCallback)(VIXMLCallbackData);
enum VIXMLCallbackType { XML_BEGIN, XML_END };

class VIXMLCallbackData {
public:
    VIXMLCallbackData(VIXMLHandler *newHandler, VIXMLCallbackType newType, void *newContext, _xmlNode *newNode, char *newText);
    VIXMLHandler *GetXMLHandler();
    void SetCallbackType(VIXMLCallbackType newType);
    VIXMLCallbackType GetCallbackType();
    void *GetClientData();
    const char *GetTagName();
    void SetValue(const char *newText);
    const char *GetValue();
    char *GetAttribute(const char *name);
    int GetIntegerAttribute(const char *name, int missing);

    VIXMLCallbackType type;     // 0x00
    void *context;              // 0x04
    _xmlNode *node;             // 0x08
    const char *text;           // 0x0C
    VIXMLHandler *handler;      // 0x10
};

class VIXMLHandler {
public:
    VIXMLHandler();
    int Parse(const char *text, int size);
    void ParseChild(_xmlNode *node);
    void PushXMLCallbackFunction(VIXMLCallback callback);
    void PopXMLCallbackFunction();
    void SetClientData(void *data);
    void *GetClientData();

    VIList<VIXMLCallback> callbacks;    // 0x00
    VIXMLCallback current;      // 0x0C
    void *context;              // 0x10
};

#endif
