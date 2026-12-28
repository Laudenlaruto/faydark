// VIList<T> instances.
#include "vicontainers.h"

class VIFlatFile;
class VIGUIObject;
class VIPrimBuffer;
class VIGUIPage;
class VISurface;
struct VIXMLCallbackData;
typedef void (*VIXMLCallback)(VIXMLCallbackData);

template int VIList<VIPrimBuffer *>::Init();
template int VIList<VISurface *>::Init();
template int VIList<VIFlatFile *>::Clear();
template int VIList<VIGUIObject *>::Clear();
template int VIList<VIPrimBuffer *>::Clear();
template int VIList<VIGUIPage *>::Clear();
template int VIList<VISurface *>::Clear();
template int VIList<VIXMLCallback>::Clear();
template int VIList<char *>::Clear();
template int VIList<VIFlatFile *>::Add(VIFlatFile * const &);
template int VIList<VIGUIObject *>::Add(VIGUIObject * const &);
template int VIList<VIPrimBuffer *>::Add(VIPrimBuffer * const &);
template int VIList<VIGUIPage *>::Add(VIGUIPage * const &);
template int VIList<VISurface *>::Add(VISurface * const &);
template int VIList<VIXMLCallback>::Add(VIXMLCallback const &);
template int VIList<char *>::Add(char * const &);
template int VIList<VIXMLCallback>::Erase(int);
