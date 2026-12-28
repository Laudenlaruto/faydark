// srs/VIAtmosphere: what the sky and the weather are to become, lightning, splashes and fireballs. The classes are partial.
#include "vimath.h"

extern "C" int rand(void);

class VILNode {
public:
    VILNode *next, *previous;
    int unknown8[2];
};

class VILList {
public:
    void Init();
    void AddTail(VILNode *node);
    VILNode *RemHead();

    VILNode *head, *tail, *last;
};

class VIParticleEmitter {
public:
    void Destroy();

    char pad0[992];
};

// 0 to 1
inline float VIRandom()
{
    return ((rand() * 131) & 0xFF) * (1.0f / 255.0f);
}

class VIAtmosphere {
public:
    enum WXTYPE { WX_CLEAR };
    enum SKYTYPE { SKY_0, SKY_1, SKY_2 };

    struct SPLASH : public VILNode {
        VIVect3 position;       // 0x10
        float size;             // 0x1C
        int age;                // 0x20
    };
    struct FIREBALL : public VILNode {
        char pad10[64 - 16];
        VIParticleEmitter fire;     // 0x040
        VIParticleEmitter smoke;    // 0x420
    };

    int SetWeather(WXTYPE type, bool now);
    int SetDefaultSky(SKYTYPE type, bool now);
    void ResetLightning();
    void RecomputeLightningPatches();
    void AddSplash(VIVect3 &at);
    void ClearAllSplashes();
    void ClearAllFireballs();

    int f0, f4;
    int splashCapacity;         // 0x0008
    int fC, f10;
    VILList splashes;           // 0x0014
    int splashCount;            // 0x0020
    VILList freeSplashes;       // 0x0024
    SPLASH *splashPool;         // 0x0030
    char pad34[1228 - 52];
    int active;                 // 0x04CC
    int skyModels[3];           // 0x04D0
    char pad4DC[1520 - 1244];
    int stormy;                 // 0x05F0
    int f5F4;
    int nextModel;              // 0x05F8
    int weather;                // 0x05FC
    int nextWeather;            // 0x0600
    int wantedWeather;          // 0x0604
    float blend;                // 0x0608: 0 when nothing changes
    int sky;                    // 0x060C
    int nextSky;                // 0x0610
    int wantedSky;              // 0x0614
    char pad618[4448 - 1560];
    VILList fireballs;          // 0x1160
    int fireballCount;          // 0x116C
    VILList freeFireballs;      // 0x1170
    FIREBALL *fireballPool;     // 0x117C
    char pad1180[4504 - 4480];
    float f1198;
    float f119C;
    float f11A0;
    float f11A4;
    float f11A8;
};

int VIAtmosphere::SetWeather(WXTYPE type, bool now)
{
    if (!active)
        return -1;
    if (blend != 0.0f) {
        wantedWeather = type;
    } else if (weather != type) {
        if (now)
            blend = 1.0f;
        else
            blend = 0.00001f;
        wantedWeather = type;
        nextWeather = type;
        if (type == WX_CLEAR) {
            stormy = sky == SKY_2;
            nextModel = skyModels[sky];
        } else {
            stormy = 1;
            nextModel = skyModels[2];
        }
    }
    return 0;
}

int VIAtmosphere::SetDefaultSky(SKYTYPE type, bool now)
{
    if (!active)
        return -1;
    if (blend != 0.0f) {
        wantedSky = type;
    } else if (sky != type) {
        if (now)
            blend = 1.0f;
        else
            blend = 0.00001f;
        wantedSky = type;
        nextSky = type;
        if (type == SKY_0) {
            if (weather > 0) {
                sky = type;
                blend = 0.0f;
                return 0;
            }
            stormy = 0;
            nextModel = skyModels[0];
        } else if (type == SKY_1) {
            if (weather > 0) {
                sky = type;
                blend = 0.0f;
                return 0;
            }
            stormy = 0;
            nextModel = skyModels[1];
        } else {
            if (weather > 0) {
                sky = type;
                blend = 0.0f;
                return 0;
            }
            stormy = 1;
            nextModel = skyModels[2];
        }
    }
    return 0;
}

void VIAtmosphere::ResetLightning()
{
    float strength = VIRandom();
    f1198 = 8.0f;
    strength = strength >? 0.1f;
    strength = strength <? 0.8f;
    f11A8 = strength;
    f119C = strength * 6.0f;
    f11A4 = VIRandom() * 0.6f + 0.6f;
    RecomputeLightningPatches();
}

void VIAtmosphere::AddSplash(VIVect3 &at)
{
    SPLASH *splash = (SPLASH *)freeSplashes.RemHead();
    if (splash) {
        splashCount++;
        splash->position = at;
        splash->age = 0;
        splash->size = VIRandom() * 0.2f + 0.282f;
        splashes.AddTail(splash);
    }
}

void VIAtmosphere::ClearAllSplashes()
{
    if (active && splashCount && splashPool) {
        splashCount = 0;
        splashes.Init();
        freeSplashes.Init();
        for (int i = 0; i < splashCapacity; i++)
            freeSplashes.AddTail(&splashPool[i]);
    }
}

void VIAtmosphere::ClearAllFireballs()
{
    if (active && fireballCount && fireballPool) {
        FIREBALL *fireball;
        while ((fireball = (FIREBALL *)fireballs.RemHead()) != 0) {
            fireball->fire.Destroy();
            fireball->smoke.Destroy();
        }
        fireballCount = 0;
        fireballs.Init();
        freeFireballs.Init();
        for (int i = 0; i < 32; i++)
            freeFireballs.AddTail(&fireballPool[i]);
    }
}
