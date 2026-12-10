// Vehicle::doThrottle (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
#ifdef NONMATCHING
struct PadSlot {
    char pad00[8];
    unsigned int buttons;       // 0x8: bit 6 = accelerate, bit 7 = brake
    char pad0C[0x58 - 0xC];
};

struct DriverCreature {
    char pad00[0xC];
    unsigned int flags;         // 0xC: bit 22 = cannot act
};

struct PlayerSlot {
    char pad0000[0x5570];
    DriverCreature *creature;   // 0x5570
    char pad5574[0x5DB0 - 0x5574];
};

struct VEntry {                 // a vtable entry: the delta to add to `this`, then the function
    short delta;
    short index;
    void (*fn)(void *);
};

extern PadSlot pad[];
extern PlayerSlot player[];
extern int gameControlPaused;
extern signed char cutMode;

class Vehicle {
public:
    char pad000[0x48];
    char *vtbl;                 // 0x48
    char pad4C[0x6D - 0x4C];
    signed char cooldown;       // 0x6D
    char pad6E[0x2E4 - 0x6E];
    float throttle;             // 0x2E4
    float differential;         // 0x2E8
    char pad2EC[0x340 - 0x2EC];
    float f340;                 // 0x340
    char pad344[0x348 - 0x344];
    float speed;                // 0x348
    char pad34C[4];
    float stopSpeed;            // 0x350
    char pad354[0x3BC - 0x354];
    int driver;                 // 0x3BC
    char pad3C0[0x40C - 0x3C0];
    int handbrake;              // 0x40C
    int f410;                   // 0x410
    char pad414[0x864 - 0x414];
    int parked;                 // 0x864
    int stopped;                // 0x868
    void doThrottle();
};

// Eases the throttle up while the driver holds accelerate and down otherwise (kicking the engine sound on each end stop);
// a parked vehicle drifts its throttle to match the stop speed.
void Vehicle::doThrottle()
{
    float step = 6.666666031f;
    if (parked) {
        throttle += (stopSpeed / f340 - speed / f340) * 0.5f * 0.01666666567f;
        if (throttle < 0.0f)
            throttle = 0.0f;
        if (throttle > 1.0f)
            throttle = 1.0f;
        return;
    }
    int held;
    int d = driver;
    if (cutMode) {
        held = f410;
    } else {
        held = 0;
        if (d != -1 && handbrake == 0 && gameControlPaused == 0
            && (player[d].creature == 0 || (player[d].creature->flags & 0x400000) == 0)) {
            if (stopped)
                held = pad[d].buttons & 0x80;
            else
                held = pad[d].buttons & 0x40;
        }
    }
    if (cooldown)
        cooldown--;
    if (held) {
        if (cooldown == 0 && throttle == 0.0f) {
            VEntry *e = (VEntry *)(vtbl + 0xB0);
            e->fn((char *)this + e->delta);
            cooldown = 30;
        }
        throttle += step;
    } else {
        if (cooldown == 0 && throttle == 1.0f) {
            VEntry *e = (VEntry *)(vtbl + 0xB8);
            e->fn((char *)this + e->delta);
            cooldown = 30;
        }
        throttle -= step;
    }
    if (throttle < 0.0f)
        throttle = 0.0f;
    if (throttle > 1.0f)
        throttle = 1.0f;
    if (stopped) {
        int dd = driver;
        if (dd == -1)
            stopped = 0;
        if (!held && speed < 1.0f)
            stopped = 0;
        if (handbrake == 0 && gameControlPaused == 0
            && (player[dd].creature == 0 || (player[dd].creature->flags & 0x400000) == 0)
            && (pad[dd].buttons & 0x40)) {
            if (speed < 4.0f)
                stopped = 0;
            else
                differential = 1.0f;
        }
    }
}
#endif
