// libxml2, xlink.c: the default handler and detection routine.

struct _xlinkHandler;
typedef _xlinkHandler *xlinkHandlerPtr;
typedef void (*xlinkNodeDetectFunc)(void *ctx, void *node);

extern "C" {
extern xlinkHandlerPtr xlinkDefaultHandler;
extern xlinkNodeDetectFunc xlinkDefaultDetect;

xlinkNodeDetectFunc xlinkGetDefaultDetect(void)
{
    return xlinkDefaultDetect;
}

void xlinkSetDefaultDetect(xlinkNodeDetectFunc func)
{
    xlinkDefaultDetect = func;
}

xlinkHandlerPtr xlinkGetDefaultHandler(void)
{
    return xlinkDefaultHandler;
}

void xlinkSetDefaultHandler(xlinkHandlerPtr handler)
{
    xlinkDefaultHandler = handler;
}
}
