// World water and door globals (unit main/worldInitWorld).
#ifndef WORLD_H
#define WORLD_H

#include "item.h"
#include "math3d.h"

extern Matrix34 worldCameraMatrix;      // the camera's orientation; the view direction is the third column
extern Point3 worldCameraPos;
extern Point3 worldViewCenter;          // 600 units ahead of the camera

void worldSetViewCenter();

struct WaterPatch {
    char pad[0x12B0];
};

extern WaterPatch *waterPatch;      // the pool of water patches, allocated by worldAllocateWaterPatches
extern int nmWaterPatches;

void waterInit();
void worldAllocateWaterPatches(int n);

#endif
