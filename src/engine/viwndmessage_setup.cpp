// VIWndMessage::Setup, narrow-title overload.

class VIString {
public:
    static void str8to16(unsigned short *out, unsigned int size, const char *in);
};

class VIVect2I;
enum VIMESSAGEPROMPT { VIMESSAGEPROMPT_0 };

class VIWndMessage {
public:
    int Setup(const char *title, const unsigned short *text, VIMESSAGEPROMPT prompt, const VIVect2I &size, int flags);
    int Setup(const unsigned short *title, const unsigned short *text, VIMESSAGEPROMPT prompt, const VIVect2I &size,
              int flags);
};

int VIWndMessage::Setup(const char *title, const unsigned short *text, VIMESSAGEPROMPT prompt, const VIVect2I &size,
                        int flags)
{
    unsigned short buffer[0x100];
    VIString::str8to16(buffer, 0x200, title);
    return Setup(buffer, text, prompt, size, flags);
}
