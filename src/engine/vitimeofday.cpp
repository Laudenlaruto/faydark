// srs/VITimeOfDay.

class VITimer {
public:
    static long GetTime();

    static long SystemTime;
};

long VITimer::GetTime()
{
    return SystemTime;
}
