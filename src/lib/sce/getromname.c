/* main/GetRomName: Sony SDK libscf, the console's configuration (language, video, clock settings) and the
   conversion of the real-time clock's time. */

typedef unsigned char u_char;
typedef unsigned int u_int;

extern int sceOpen(const char *name, int flags, ...);
extern int sceRead(int fd, void *buf, int n);
extern int sceClose(int fd);

/* the configuration a development tool (T10000) is given by hand: it has no OSD settings */
typedef struct {
    short timezone;         /* 0x00: minutes east of GMT */
    u_char aspect;          /* 0x02 */
    u_char dateNotation;    /* 0x03 */
    u_char language;        /* 0x04 */
    u_char spdif;           /* 0x05 */
    u_char summerTime;      /* 0x06 */
    u_char timeNotation;    /* 0x07 */
} sceScfT10kConfig;

/* what the kernel's GetOsdConfigParam returns */
typedef struct {
    u_int spdifMode : 1;
    u_int screenType : 2;
    u_int videoOutput : 1;
    u_int japLanguage : 1;
    u_int ps1drvConfig : 8;
    u_int version : 3;
    u_int language : 5;
    int timezoneOffset : 11;
} ConfigParam;

/* and GetOsdConfigParam2 */
typedef struct {
    u_char format : 4;
    u_char daylightSaving : 1;
    u_char timeFormat : 1;
    u_char dateFormat : 2;
} Config2Param;

/* the real-time clock's time (libcdvd's sceCdCLOCK), BCD */
typedef struct {
    u_char stat;
    u_char second;
    u_char minute;
    u_char hour;
    u_char pad;
    u_char day;
    u_char month;
    u_char year;
} sceCdCLOCK;

u_char frombcd(u_char v);
void adddate(sceCdCLOCK *t);
void subdate(sceCdCLOCK *t);
void AdjustTime(sceCdCLOCK *t, int minutes);
extern void GetOsdConfigParam(ConfigParam *config);
extern void GetOsdConfigParam2(Config2Param *config, int size, int offset);

static sceScfT10kConfig gConfig = { 540 };
static char gRomName[15];

char *GetRomName(void)
{
    int fd;

    if (gRomName[0] == 0) {
        fd = sceOpen("rom0:ROMVER", 1);
        if (fd >= 0) {
            sceRead(fd, gRomName, 14);
            sceClose(fd);
        }
    }
    return gRomName;
}

int IsT10K(void)
{
    if (gRomName[0] == 0)
        GetRomName();
    return gRomName[4] == 'T';
}

#ifdef NONMATCHING
/* Draft: 22/24: retail loads gConfig's address into v0, we get v1. */
int sceScfGetLanguage(void)
{
    ConfigParam config;

    GetOsdConfigParam(&config);
    if (IsT10K())
        return gConfig.language;
    GetOsdConfigParam(&config);
    if (config.version == 0)
        return config.japLanguage;
    return config.language;
}
#endif

void sceScfSetT10kConfig(sceScfT10kConfig *config)
{
    gConfig = *config;
}

int sceScfGetAspect(void)
{
    ConfigParam config;

    if (IsT10K())
        return gConfig.aspect;
    GetOsdConfigParam(&config);
    return config.screenType;
}

int sceScfGetSpdif(void)
{
    ConfigParam config;

    if (IsT10K())
        return gConfig.spdif;
    GetOsdConfigParam(&config);
    return config.spdifMode;
}

#ifdef NONMATCHING
/* Draft: 17/19: the same register. */
int sceScfGetTimeZone(void)
{
    ConfigParam config;

    if (IsT10K())
        return gConfig.timezone;
    GetOsdConfigParam(&config);
    return config.version ? config.timezoneOffset : 540;
}
#endif

#ifdef NONMATCHING
/* Draft: 21/25. */
int sceScfGetDateNotation(void)
{
    ConfigParam config;
    Config2Param config2;

    if (IsT10K())
        return gConfig.dateNotation;
    GetOsdConfigParam(&config);
    if (config.version == 0)
        return 0;
    GetOsdConfigParam2(&config2, 1, 1);
    return config2.dateFormat;
}
#endif

#ifdef NONMATCHING
/* Draft: 21/26. */
int sceScfGetSummerTime(void)
{
    ConfigParam config;
    Config2Param config2;

    if (IsT10K())
        return gConfig.summerTime;
    GetOsdConfigParam(&config);
    if (config.version == 0)
        return 0;
    GetOsdConfigParam2(&config2, 1, 1);
    return config2.daylightSaving;
}
#endif

#ifdef NONMATCHING
/* Draft: 21/26. */
int sceScfGetTimeNotation(void)
{
    ConfigParam config;
    Config2Param config2;

    if (IsT10K())
        return gConfig.timeNotation;
    GetOsdConfigParam(&config);
    if (config.version == 0)
        return 0;
    GetOsdConfigParam2(&config2, 1, 1);
    return config2.timeFormat;
}
#endif

u_char tobcd(u_char v)
{
    return v + (v / 10) * 6;
}

#ifdef NONMATCHING
/* Draft: retail multiplies with `mult v1,a0; mflo v1`, we get the three-operand `mult v1,v1,a0`. */
u_char frombcd(u_char v)
{
    u_char hi = v >> 4;

    return v - hi * 6;
}
#endif

void convertfrombcd(sceCdCLOCK *t)
{
    t->year = frombcd(t->year);
    t->month = frombcd(t->month);
    t->day = frombcd(t->day);
    t->hour = frombcd(t->hour);
    t->minute = frombcd(t->minute);
    t->second = frombcd(t->second);
}

void converttobcd(sceCdCLOCK *t)
{
    t->year = tobcd(t->year);
    t->month = tobcd(t->month);
    t->day = tobcd(t->day);
    t->hour = tobcd(t->hour);
    t->minute = tobcd(t->minute);
    t->second = tobcd(t->second);
}

#ifdef NONMATCHING
/* Draft: retail reads t->year again after the days[] copy, we keep it in a register. */
void adddate(sceCdCLOCK *t)
{
    char days[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    t->day++;
    if ((t->year & 3) == 0)
        days[1] = 29;
    if (days[t->month - 1] < t->day) {
        t->day = 1;
        t->month++;
        if (t->month == 13) {
            if (t->year == 99)
                t->year = 0;
            else
                t->year++;
            t->month = 1;
        }
    }
}
#endif

#ifdef NONMATCHING
/* Draft: as adddate. */
void subdate(sceCdCLOCK *t)
{
    char days[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    t->day--;
    if ((t->year & 3) == 0)
        days[1] = 29;
    if (t->day == 0) {
        t->month--;
        if (t->month == 0) {
            if (t->year == 0)
                t->year = 99;
            else
                t->year--;
            t->month = 12;
        }
        t->day = days[t->month - 1];
    }
}
#endif

void addhour(sceCdCLOCK *t)
{
    t->hour++;
    if (t->hour == 24) {
        t->hour = 0;
        adddate(t);
    }
}

void subhour(sceCdCLOCK *t)
{
    if (t->hour == 0) {
        t->hour = 23;
        subdate(t);
    } else {
        t->hour--;
    }
}

/* shift a BCD clock time by a number of minutes */
#ifdef NONMATCHING
/* Draft: the two loops come out in the other order. */
void AdjustTime(sceCdCLOCK *t, int minutes)
{
    convertfrombcd(t);
    minutes = t->minute + minutes;
    if (minutes < 0) {
        while (minutes < 0) {
            minutes += 60;
            subhour(t);
        }
    } else {
        while (minutes >= 60) {
            addhour(t);
            minutes -= 60;
        }
    }
    t->minute = minutes;
    converttobcd(t);
}
#endif

/* the console clock runs in JST: GMT is 9 hours earlier */
void sceScfGetGMTfromRTC(sceCdCLOCK *rtc)
{
    AdjustTime(rtc, -9 * 60);
}

#ifdef NONMATCHING
/* Draft: rtc and the time zone get each other's saved register. */
void sceScfGetLocalTimefromRTC(sceCdCLOCK *rtc)
{
    AdjustTime(rtc, sceScfGetTimeZone() + (sceScfGetSummerTime() * 60 - 9 * 60));
}
#endif

