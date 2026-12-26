// srs/VITimeOfDay.

class VIString {
public:
    static void str8to16(unsigned short *dest, unsigned int size, const char *source);
};

class VITimeOfDay {
public:
    static int GetLocalTime(unsigned short *buffer, int size);
    static int GetLocalTime(char *buffer, int size);
};

int VITimeOfDay::GetLocalTime(unsigned short *buffer, int size)
{
    char text[0x40];
    GetLocalTime(text, sizeof(text));
    VIString::str8to16(buffer, size, text);
    return 0;
}
