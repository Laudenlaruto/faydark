// patchSortedListWithLocalTime (unit main/convertPointersToIndicies): converts each sortedDir entry's two RTC stamps to local time.
struct RtcClock {
    unsigned char stat, second, minute, hour, pad, day, month, year;
};

// A directory entry of the memory card library: its first two fields are the stamps, their numbers plain (not BCD).
struct DirStamp {
    unsigned char pad, second, minute, hour, day, month;
    unsigned short year;
};

struct SortedStamp {
    DirStamp created;                       // 0x00
    DirStamp modified;                      // 0x08
    char rest[0x30];
};

extern SortedStamp sortedDir[];
extern RtcClock sortedTimes[][2];
extern int sortedDirCount;
extern "C" void sceScfGetLocalTimefromRTC(RtcClock *rtc);

static inline unsigned char bcd(unsigned int v)
{
    return (v / 10 << 4) | v % 10;
}

// the year byte is built remainder-first in retail
static inline unsigned char bcdYear(unsigned int v)
{
    return v % 10 | (v / 10 << 4);
}

void patchSortedListWithLocalTime(void)
{
    int i = 0;
    if (i >= sortedDirCount)
        return;
    SortedStamp *dir = sortedDir;
    for (; i < sortedDirCount; i++) {
        SortedStamp *e = &dir[i];
        RtcClock c;
        c.stat = 0;
        c.second = 0;
        c.minute = bcd(e->modified.minute);
        c.hour = bcd(e->modified.hour);
        c.day = bcd(e->modified.day);
        c.month = bcd(e->modified.month);
        c.year = bcdYear(e->modified.year % 100);
        sceScfGetLocalTimefromRTC(&c);
        sortedTimes[i][0] = c;
        c.stat = 0;
        c.second = 0;
        c.minute = bcd(e->created.minute);
        c.hour = bcd(e->created.hour);
        c.day = bcd(e->created.day);
        c.month = bcd(e->created.month);
        c.year = bcdYear(e->created.year % 100);
        sceScfGetLocalTimefromRTC(&c);
        sortedTimes[i][1] = c;
    }
}
