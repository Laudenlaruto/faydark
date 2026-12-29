// VICSprite::SetDefaultEntries: an animation that a character does not have is replaced by one it has. The classes are partial.

struct VICSpriteAnimParams {
    float speed;                // 0x00
    int once;                   // 0x04
    int unknown8[2];
    int sound;                  // 0x10
    int soundDelay;             // 0x14

    void NoSound() { soundDelay = -1; sound = -1; }
    void Slow(float s) { speed *= s; }
};

struct VICSpriteAnimEntry {
    int animation;              // 0x00: -1 for none
    int unknown4;
    VICSpriteAnimParams params; // 0x08
    int unknown20[5];
};

class VICSprite {
public:
    int SetDefaultEntries();

    int unknown0[102];
    int kind;                   // 0x198
    int unknown19C[3];
    VICSpriteAnimEntry entries[66]; // 0x1A8
};

#ifdef NONMATCHING
// 383/394: retail computes the addresses of the fields once, speed, sound and soundDelay in another way.
int VICSprite::SetDefaultEntries()
{
    for (int i = 0; i < 66; i++) {
        if (entries[i].animation != -1)
            continue;
        switch (i) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 34:
        case 37:
        case 38:
        case 39:
        case 45:
        case 46:
            entries[i] = entries[0];
            break;
        case 65:
            if (kind == 9) {
                entries[i] = entries[0];
 entries[i].params.once = 1;
            } else if (entries[41].animation != -1) {
                entries[i] = entries[41];
                entries[i].params.speed *= 0.5f;
            } else {
                entries[i] = entries[0];
 entries[i].params.once = 1;
            }
            entries[i].params.NoSound();
            break;
        case 7:
        case 56:
        case 57:
        case 59:
        case 60:
        case 61:
        case 63:
        case 64:
            entries[i] = entries[0];
 entries[i].params.once = 1;
            break;
        case 23:
        case 25:
        case 26:
        case 28:
        case 29:
        case 31:
        case 33:
        case 35:
        case 41:
        case 42:
        case 43:
        case 44:
        case 50:
        case 51:
        case 52:
        case 53:
            if (entries[23].animation != -1)
                entries[i] = entries[23];
            else
                entries[i] = entries[0];
            break;
        case 22:
        case 24:
        case 27:
        case 30:
        case 32:
        case 36:
        case 40:
            if (entries[22].animation != -1)
                entries[i] = entries[22];
            else if (entries[23].animation != -1)
                entries[i] = entries[23];
            else
                entries[i] = entries[0];
            break;
        }
    }
    return 0;
}
#endif
