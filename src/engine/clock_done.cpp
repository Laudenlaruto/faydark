// srs/Clock: the time now, and whether enough of it has gone by. The class is partial.

class VITimer {
public:
    static long GetTime();
};

class Clock {
public:
    static long getCurTime();
    int isDone(unsigned int milliseconds);

    long started;               // 0x00
    unsigned int elapsed;       // 0x08
};

long Clock::getCurTime()
{
    return VITimer::GetTime();
}

inline long smaller(long a, long b)
{
    return a > b ? b : a;
}

int Clock::isDone(unsigned int milliseconds)
{
    if (started == 0)
        return 0;
    return smaller(VITimer::GetTime() - started, 2000000000) + elapsed >= milliseconds;
}
