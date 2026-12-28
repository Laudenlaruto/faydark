// VISplashFxReset.

extern "C" int rand();

class VITimer {
public:
    static long GetTime();
};

extern long sLastAnimTime;
extern int sNextFlockDelay;
extern int sNextBoltDelay;
extern int sGlowStep;
extern int sGlowDir;

void VISplashFxReset()
{
    sLastAnimTime = VITimer::GetTime();
    sNextFlockDelay = 0;
    sNextBoltDelay = (rand() & 0xFF) + 0x96;
    sGlowStep = 0;
    sGlowDir = 1;
}
