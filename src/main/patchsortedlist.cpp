// patchSortedListWithLocalTime (unit main/convertPointersToIndicies): converts each sortedDir entry's two RTC stamps to local time.
struct RtcClock {
    unsigned char stat, second, minute, hour, pad, day, month, year;
};

struct SortedStamp {
    unsigned char b[0x40];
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

#ifdef NONMATCHING
// NONMATCHING: 118/120 identical; the two prologue luis (sortedDir/sortedTimes bases) come out in the opposite order and
// register assignment (v0/v1 swapped). Left for the permuter.
void patchSortedListWithLocalTime(void)
{
    int i = 0;
    unsigned char *e;
    RtcClock (*out)[2];
    if (i >= sortedDirCount)
        return;
    out = sortedTimes;
    e = sortedDir[0].b;
    do {
        RtcClock c;
        c.stat = 0;
        c.second = 0;
        c.minute = bcd(e[0xA]);
        c.hour = bcd(e[0xB]);
        c.day = bcd(e[0xC]);
        c.month = bcd(e[0xD]);
        c.year = bcdYear(*(unsigned short *)(e + 0xE) % 100);
        sceScfGetLocalTimefromRTC(&c);
        (*out)[0] = c;
        c.stat = 0;
        c.second = 0;
        c.minute = bcd(e[2]);
        c.hour = bcd(e[3]);
        c.day = bcd(e[4]);
        c.month = bcd(e[5]);
        c.year = bcdYear(*(unsigned short *)(e + 6) % 100);
        sceScfGetLocalTimefromRTC(&c);
        (*out)[1] = c;
        i++;
        e += 0x40;
        out++;
    } while (i < sortedDirCount);
}
#endif
