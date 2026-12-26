// Small accessors of srs/Clock. The classes are partial: only the members these functions touch.

class VITimer {
public:
    static long GetTime();
};

class Clock {
public:
    void start();
    Clock();
    void reset();
    long getElapsedSinceLastStart();
    void stop();

    long f0;
    int f8;
};

Clock::Clock()
{
    f0 = 0;
    f8 = 0;
}

void Clock::reset()
{
    f0 = 0;
    f8 = 0;
}

void Clock::start()
{
    if (!f0)
        f0 = VITimer::GetTime();
}

long Clock::getElapsedSinceLastStart()
{
    if (f0 == 0)
        return 0;
    long t = VITimer::GetTime() - f0;
    return t > 2000000000 ? 2000000000 : t;
}

void Clock::stop()
{
    if (f0) {
        long t = VITimer::GetTime() - f0;
        f0 = 0;
        f8 += t > 2000000000 ? 2000000000 : t;
    }
}
