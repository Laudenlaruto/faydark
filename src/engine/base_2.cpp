// Small accessors of srs/Base_2. The classes are partial: only the members these functions touch.

class Base {
public:

    class CTimer {
    public:
        CTimer();

        int f0;
    };
};

Base::CTimer::CTimer()
{
    f0 = 0;
}
