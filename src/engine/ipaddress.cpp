// IPAddress: an address of the network library.

extern "C" int sprintf(char *text, const char *format, ...);

struct sceInetAddress { int reserved; char data[12]; };

class IPAddress {
public:
    IPAddress(sceInetAddress newAddress);
    char *GetAddress(char *text) const;

    sceInetAddress address;
};

IPAddress::IPAddress(sceInetAddress newAddress)
{
    address = newAddress;
}

char *IPAddress::GetAddress(char *text) const
{
    sprintf(text, "UNSUPPORTED");
    return text;
}
