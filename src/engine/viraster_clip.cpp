// VIRaster::CalcClipToScreen: from the corners of the view (-1 to 1) to the points of the picture. The class is partial.
#include "vimath.h"

// In the scratchpad.
#define SPR_CLIP_TO_SCREEN ((VIMatrix44 *)0x700000C0)
#define SPR_CLIP(i, j) (*(float *)(0x700000C0 + 16 * (i) + 4 * (j)))

class VIRaster {
public:
    int CalcClipToScreen();

    char pad0[0x4488];
    float zBias;                // 0x4488
    char pad448C[0x4534 - 0x448C];
    int viewX;                  // 0x4534
    int viewY;                  // 0x4538
    int viewWidth;              // 0x453C
    int viewHeight;             // 0x4540
    float middleX;              // 0x4544
    float middleY;              // 0x4548
    float scaleX;               // 0x454C
    float scaleY;               // 0x4550
    int width;                  // 0x4554
    int height;                 // 0x4558
    char pad455C[0x456C - 0x455C];
    float nearZ;                // 0x456C: what the depth buffer holds for the nearest and the farthest
    float farZ;                 // 0x4570
};

int VIRaster::CalcClipToScreen()
{
    SPR_CLIP_TO_SCREEN->Identity();
    SPR_CLIP(0, 0) = viewWidth * 0.5f;
    SPR_CLIP(1, 1) = -(float)viewHeight * 0.5f;
    SPR_CLIP(3, 0) = 2048.0f - width * 0.5f + viewWidth * 0.5f + viewX;
    SPR_CLIP(3, 1) = 2048.0f - height * 0.5f + viewHeight * 0.5f + viewY;
    SPR_CLIP(2, 2) = (nearZ - farZ) * 0.5f;
    SPR_CLIP(3, 2) = (farZ - nearZ) * 0.5f + nearZ + zBias;
    return 0;
}
