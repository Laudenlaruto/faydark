// Controller state (unit main/padInit).
#ifndef PAD_H
#define PAD_H

struct pad {
    char pad00[8];
    int buttons;          // 0x08 digital button bits
    char pad0C[0x1C];
    float analogRight;    // 0x28 pressure of each button (0.0 .. 1.0)
    float analogLeft;     // 0x2C
    float analogUp;       // 0x30
    float analogDown;     // 0x34
    float analogL1;       // 0x38
    float analogR1;       // 0x3C
    float analogTriangle; // 0x40
    float analogCircle;   // 0x44
    float analogCross;    // 0x48
    float analogSquare;   // 0x4C
    float analogL2;       // 0x50
    float analogR2;       // 0x54
};

float padGetAnalogButton(pad *p, int button);

#endif
