// Small functions of the system layer.

extern "C" int printf(const char *format, ...);

extern int sFeatureFlags;

int VIGetFeatureFlags()
{
    return sFeatureFlags;
}

extern const char UTF8_charSizeArray[16];

#ifdef NONMATCHING
// The two masks are computed in the other order.
// How many bytes the character has that starts here.
int UTF8_charSize(const char *text)
{
    unsigned char c = *text;
    int size = 1;
    if (c & 0x80)
        size = UTF8_charSizeArray[(c & 0x3C) >> 2];
    return size;
}
#endif

class VITimer {
public:
    static unsigned long GetTime();
};

extern "C" long time(long *result)
{
    long now = (int)((long)VITimer::GetTime() / 1000);
    if (result)
        *result = now;
    return now;
}

class VINetworkStatus {
public:
    VINetworkStatus();
    ~VINetworkStatus();
    int Initialize();
    int CheckNetwork();

    int unknown[28];
};

bool CheckNetwork()
{
    printf("a\n");
    VINetworkStatus status;
    printf("c\n");
    status.Initialize();
    printf("b\n");
    if (status.CheckNetwork())
        return true;
    return false;
}

class VIConsoleKey {
public:
    unsigned char code;
    int unknown;
};

class VIConsolePad {
public:
    char pad0[28];
    float start;                // 0x1C
    char pad20[68 - 32];
    float cross;                // 0x44
    char pad48[96 - 72];
};

class VIKeyboard {
public:
    int Read(VIConsoleKey &key);
};

class VIPad {
public:
    int Read(VIConsolePad &pad);
};

extern VIKeyboard *sKeyboard;
extern VIPad *sPad;

// Whether the player wants the film to stop.
int MovieStopCallback()
{
    VIConsolePad pad;
    VIConsoleKey key;
    if (sKeyboard->Read(key) == 1 && key.code == 27)
        return 1;
    if (sPad->Read(pad) && (pad.cross != 0.0f || pad.start != 0.0f))
        return 1;
    return 0;
}

struct sceDNAS2InitData {
    int type;                   // 0x00
    const char *pass_phrase;    // 0x04
    int pass_phrase_size;       // 0x08
    const void *auth_data;      // 0x0C
    int auth_data_size;         // 0x10
};

extern "C" {
void *memset(void *p, int c, unsigned int size);
int sceDNAS2InitNoHDD(sceDNAS2InitData *data, int priority, int a, int b, int c);
}
extern const char pass_phrase[];
extern const char auth_dat[];

int VIDnasInit()
{
    sceDNAS2InitData data;
    memset(&data, 0, sizeof(data));
    data.type = 1;
    data.auth_data = auth_dat;
    data.auth_data_size = 0x10000;
    data.pass_phrase = pass_phrase;
    data.pass_phrase_size = 8;
    int result = sceDNAS2InitNoHDD(&data, 48, 0, 0, 0);
    printf("rval=%d\n", result);
    return result;
}
