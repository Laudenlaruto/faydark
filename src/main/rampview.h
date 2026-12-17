// Volatile view of a skill's ramp fields (0x0E..0x54), for initRamps: retail's store order survives only through volatile stores.
#ifndef RAMPVIEW_H
#define RAMPVIEW_H

struct RampView {
    char p00[0xE];
    volatile short f0E, f10, f12, f14, f16, f18, f1A, f1C, f1E, f20, f22;
    volatile float f24, f28, f2C, f30, f34;
    volatile short f38, f3A, f3C, f3E, f40, f42, f44, f46;
    char p48[4];
    volatile float f4C, f50, f54;
};

#endif
