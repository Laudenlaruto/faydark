// Small accessors of srs/Clock. The classes are partial: only the members these functions touch.

class Clock {
public:
    Clock();
    void reset();

    long long f0;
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
