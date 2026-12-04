// Vehicles and their wheels (unit main/Vehicle).
#pragma once

class Vehicle {
public:
    char pad000[0x2A4];
    float wheelLoad[4];         // 0x2A4: per wheel, nonzero while it carries weight
    char pad2B4[0x400 - 0x2B4];
    int hold;                   // 0x400
    char pad404[0x66C - 0x404];
    float wheelAxis[4][3];      // 0x66C: per wheel (12 bytes each)
    char pad69C[0x72C - 0x69C];
    float wheelVelocity[4][3];  // 0x72C: per wheel (12 bytes each)

    void SetHold(int v);
};

class Wheel {
public:
    char pad000[0x168];
    float f168;                 // 0x168
    float rpm;                  // 0x16C
    float f170;                 // 0x170
    char pad174[4];
    float f178;                 // 0x178
    float radius;               // 0x17C
    int index;                  // 0x180: this wheel's slot in its vehicle
    int f184;                   // 0x184
    int f188;                   // 0x188
    Vehicle *vehicle;           // 0x18C

    void ModifyRPM(float v);
    void Reset();
    void SetNaturalRPM();
};
