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
