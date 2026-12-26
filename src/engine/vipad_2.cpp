// srs/VIPad.

extern "C" int scePadPortClose(int port, int slot);

class VIPad {
public:
    void Close();
    int port;
    int slot;
    char unknown8[0x34 - 8];
    int open;
};

void VIPad::Close()
{
    if (open) {
        open = 0;
        scePadPortClose(port, slot);
    }
}
