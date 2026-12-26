// VISplashFxReset.

extern "C" int rand();

class VITimer {
public:
    static long GetTime();
};

extern long sLastAnimTime[];
extern int sNextFlockDelay[];
extern int sNextBoltDelay[];
extern int sGlowStep[];
extern int sGlowDir[];

#ifdef NONMATCHING
// not yet matching: retail keeps the bolt delay address in a saved register
void VISplashFxReset()
{
    sLastAnimTime[0] = VITimer::GetTime();
    sNextFlockDelay[0] = 0;
    sNextBoltDelay[0] = (rand() & 0xFF) + 0x96;
    sGlowStep[0] = 0;
    sGlowDir[0] = 1;
}
#endif
