// VIWndMessage::Setup, narrow-title overload.
#include "vistring.h"

class VIVect2I;
enum VIMESSAGEPROMPT { VIMESSAGEPROMPT_0 };

class VIWndMessage {
public:
    void Setup(const char *title, const unsigned short *text, VIMESSAGEPROMPT prompt, const VIVect2I &size, int flags);
    void Setup(const unsigned short *title, const unsigned short *text, VIMESSAGEPROMPT prompt, const VIVect2I &size,
              int flags);
};

void VIWndMessage::Setup(const char *title, const unsigned short *text, VIMESSAGEPROMPT prompt, const VIVect2I &size,
                        int flags)
{
    unsigned short buffer[0x100];
    VIString::str8to16(buffer, 0x200, title);
    Setup(buffer, text, prompt, size, flags);
}
