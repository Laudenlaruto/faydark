// Vehicle::doBrakes (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
struct PadSlot {
    char pad00[8];
    unsigned int buttons;       // 0x8: bit 7 = the brake button is held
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

extern PadSlot pad[];
extern PlayerSlot player[];
extern int gameControlPaused;

class Vehicle {
public:
    char pad000[0x2E8];
    float differential;         // 0x2E8: the brake level, 0 (off) to 1
    char pad2EC[0x348 - 0x2EC];
    float speed;                // 0x348
    char pad34C[4];
    float stopSpeed;            // 0x350
    char pad354[0x3BC - 0x354];
    int driver;                 // 0x3BC: who sits at the wheel, -1 for nobody
    char pad3C0[0x40C - 0x3C0];
    int handbrake;              // 0x40C
    char pad410[0x864 - 0x410];
    int parked;                 // 0x864
    int stopped;                // 0x868
    void doBrakes();
};

// Eases the brake on and off: on while the driver holds the button (or the game is paused or the driver is stunned), off
// otherwise; a parked vehicle is fully braked until it slows below its stop speed.
void Vehicle::doBrakes()
{
    if (parked) {
        if (speed > stopSpeed)
            differential = 1.0f;
        else
            differential = 0.0f;
        return;
    }
    if (stopped)
        return;
    int d = driver;
    if (d == -1
        || !((pad[d].buttons & 0x80) == 0 || gameControlPaused != 0
             || (player[d].creature != 0 && (player[d].creature->flags & 0x400000) != 0))
        || handbrake != 0) {
        differential += 0.03333333135f;
        if (d != -1 && speed < 2.0f) {
            differential = 0.0f;
            stopped = 1;
        }
    } else {
        differential -= 0.1333333254f;
    }
    if (differential < 0.0f)
        differential = 0.0f;
    if (differential > 1.0f)
        differential = 1.0f;
}
