/* main/InitAlarm: Sony SDK libkernl, timer alarms. */

typedef unsigned int u_int;
typedef unsigned long u_long;

typedef struct Alarm {
    struct Alarm *next;                                     /* 0x00: free list */
    volatile int timer;                                     /* 0x04: its timer counter, 0 while free (the timer's interrupt frees alarms) */
    u_long (*func)(int id, u_long count, u_long now, void *arg);   /* 0x08 */
    void *arg;                                              /* 0x0C */
} Alarm;

extern int DIntr(void);
extern int EIntr(void);
extern int AllocTimerCounter(void);
extern int SetTimerHandler(int timer, u_long count, void *handler, void *arg);
extern int StartTimerCounter(int timer);

static Alarm g_AlarmBuf[64];
static Alarm *g_pFreeAlarm;

int _InitAlarm(void)
{
    int i;

    g_pFreeAlarm = g_AlarmBuf;
    for (i = 63; i >= 0; i--)
        g_AlarmBuf[i].next = &g_AlarmBuf[i + 1];
    g_AlarmBuf[63].next = 0;
    return 0;
}

static inline Alarm *AllocAlarm(void)
{
    Alarm *alarm = g_pFreeAlarm;

    if (alarm)
        g_pFreeAlarm = alarm->next;
    return alarm;
}

static inline void FreeAlarm(Alarm *alarm)
{
    alarm->next = g_pFreeAlarm;
    g_pFreeAlarm = alarm;
    alarm->timer = 0;
}

/* an alarm's id: its address and its timer */
#define ALARM_ID(alarm, timer) (((u_int)(alarm) << 4) | ((timer) & 0xfe) | 1)

/* the timer's handler: calls the alarm's function and frees the alarm when it returns 0 */
u_long AlarmHandler(int timer, u_long count, u_long now, Alarm *alarm)
{
    u_long ret;

    ret = alarm->func(ALARM_ID(alarm, timer), count, now, alarm->arg);
    if (ret == 0) {
        FreeAlarm(alarm);
        return -1;
    }
    return ret;
}

int SetTimerAlarm(u_long clock, u_long (*func)(int, u_long, u_long, void *), void *arg)
{
    Alarm *alarm;
    int intr;
    int timer;

    if (func == 0)
        return 0x80000016;
    intr = DIntr();
    alarm = AllocAlarm();
    if (alarm == 0) {
        if (intr)
            EIntr();
        return 0x80008005;
    }
    timer = AllocTimerCounter();
    if (timer < 0) {
        FreeAlarm(alarm);
        if (intr)
            EIntr();
        return timer;
    }
    alarm->func = func;
    alarm->arg = arg;
    alarm->timer = timer;
    SetTimerHandler(timer, clock, AlarmHandler, alarm);
    StartTimerCounter(timer);
    if (intr)
        EIntr();
    return ALARM_ID(alarm, timer);
}

extern int iAllocTimerCounter(void);
extern int iSetTimerHandler(int timer, u_long count, void *handler, void *arg);
extern int iStartTimerCounter(int timer);
extern int FreeTimerCounter(int timer);
extern int iFreeTimerCounter(int timer);

/* the same from an interrupt handler */
int iSetTimerAlarm(u_long clock, u_long (*func)(int, u_long, u_long, void *), void *arg)
{
    Alarm *alarm;
    int timer;

    if (func == 0)
        return 0x80000016;
    alarm = AllocAlarm();
    if (alarm == 0)
        return 0x80008005;
    timer = iAllocTimerCounter();
    if (timer < 0) {
        FreeAlarm(alarm);
        return timer;
    }
    alarm->func = func;
    alarm->arg = arg;
    alarm->timer = timer;
    iSetTimerHandler(timer, clock, AlarmHandler, alarm);
    iStartTimerCounter(timer);
    return ALARM_ID(alarm, timer);
}

/* the alarm of an id, and whether the id is still its */
#define ALARM_OF(id) ((Alarm *)(((u_int)(id) >> 8) << 4))

int ReleaseTimerAlarm(int id)
{
    Alarm *alarm = ALARM_OF(id);
    int intr;

    intr = DIntr();
    if (id < 0 || ((id ^ alarm->timer) & 0xff)) {
        if (intr)
            EIntr();
        return 0x80008002;
    }
    FreeTimerCounter(alarm->timer);
    FreeAlarm(alarm);
    if (intr)
        EIntr();
    return 0;
}

int iReleaseTimerAlarm(int id)
{
    Alarm *alarm = ALARM_OF(id);
    int ret;

    if (id < 0 || ((id ^ alarm->timer) & 0xff))
        return 0x80008002;
    ret = iFreeTimerCounter(alarm->timer);
    if (ret == 0)
        FreeAlarm(alarm);
    return ret;
}
