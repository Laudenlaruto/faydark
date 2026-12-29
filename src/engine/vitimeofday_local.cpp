// VITimeOfDay::GetLocalTime: the clock of the console as text. The classes are partial.

struct sceCdCLOCK {
    unsigned char stat;         // 0x00
    unsigned char second;       // 0x01: this and the others as two decimal digits
    unsigned char minute;       // 0x02
    unsigned char hour;         // 0x03
    unsigned char pad;          // 0x04
    unsigned char day;          // 0x05
    unsigned char month;        // 0x06
    unsigned char year;         // 0x07
};

extern "C" {
int sceCdReadClock(sceCdCLOCK *clock);
void sceScfGetLocalTimefromRTC(sceCdCLOCK *clock);
}

class VIString {
public:
    static int snprintf(char *to, int size, const char *format, ...);
};

class VITimeOfDay {
public:
    static const char *GetMonth(int month);
    static const char *GetDayOfWeek(int month, int day, int year);
    static int GetLocalTime(char *text, int size);
};

#define FROM_BCD(value) (((value) >> 4) * 10 + ((value) & 15))

#ifdef NONMATCHING
// 85/91: one argument is moved into its register earlier in retail.
int VITimeOfDay::GetLocalTime(char *text, int size)
{
    sceCdCLOCK clock;
    sceCdReadClock(&clock);
    sceScfGetLocalTimefromRTC(&clock);
    int month = FROM_BCD(clock.month);
    int day = FROM_BCD(clock.day);
    int year = FROM_BCD(clock.year);
    int hour = FROM_BCD(clock.hour);
    int minute = FROM_BCD(clock.minute);
    int second = FROM_BCD(clock.second);
    VIString::snprintf(text, size, "%s %s %d %02d:%02d:%02d 20%02d", GetDayOfWeek(month, day, year), GetMonth(month), day, hour, minute, second, year);
    return 0;
}
#endif
