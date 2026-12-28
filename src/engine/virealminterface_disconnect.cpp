// VIRealmInterface: connection lost.
extern const char D_011D8E70[];     // "Disconnected from realm interface\n"
extern "C" int printf(const char *fmt, ...);
extern int connected;

class VIRealmInterface {
public:
    void onDisconnect();
};

void VIRealmInterface::onDisconnect()
{
    connected = 0;
    printf(D_011D8E70);
}
