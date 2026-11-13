/* main/InitAlarm: Sony SDK libkernl, timer alarms. */

typedef unsigned int u_int;
typedef unsigned long u_long;

typedef struct Alarm {
    struct Alarm *next;                                     /* 0x00: free list */
    int timer;                                              /* 0x04: its timer counter */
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

#ifdef NONMATCHING
/* Drafts. AlarmHandler is 18/23 and SetTimerAlarm 37/75 (73/75 aligned): the code is retail's, the way the
   exit paths share the epilogue is not (retail repeats `ld ra` and sets the return value in a delay slot). */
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
#endif
