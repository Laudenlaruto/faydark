// VIList<T>::Erase instances; retail inlined End() into them.
#define VILIST_INLINE_END
#include "vicontainers.h"

class VIFlatFile;
class VIGUIObject;
class VIPrimBuffer;
class VIGUIPage;
class VISurface;
struct VIXMLCallbackData;
typedef void (*VIXMLCallback)(VIXMLCallbackData);

template int VIList<VIFlatFile *>::Erase(int);
template int VIList<VIGUIObject *>::Erase(int);
template int VIList<VIPrimBuffer *>::Erase(int);
template int VIList<VIGUIPage *>::Erase(int);
template int VIList<VISurface *>::Erase(int);
template int VIList<char *>::Erase(int);
