// srs/VISetup.

extern "C" int printf(const char *format, ...);

class VISetup {
public:
    int OnError(int code, const char *message);
};

int VISetup::OnError(int code, const char *message)
{
    printf("ERROR CODE %d / '%s'\n", message);
    return 1;
}
