// VIRaster: projections, the viewport and the fog. The class is partial.
#include "vimath.h"

struct VIColor32F {
    float r, g, b, a;
};

class VIRaster {
public:
    void Frustum(VIMatrix44 &m, float left, float right, float top, float bottom, float near, float far);
    void Orthographic(VIMatrix44 &m, float left, float right, float top, float bottom, float near, float far);
    int Viewport(int left, int top, int right, int bottom);
    int SetFog(int mode, float start, float end, const VIColor32F &color);
    int CalcClipToScreen();
    int SetGSScissoring();
    int SetFogRegisters();

    char pad0[0x448C];
    int fogMode;                // 0x448C
    float fogStart;             // 0x4490
    float fogEnd;               // 0x4494
    VIColor32F fogColor;        // 0x4498
    char pad44A8[0x4534 - 0x44A8];
    int viewX;                  // 0x4534
    int viewY;                  // 0x4538
    int viewWidth;              // 0x453C
    int viewHeight;             // 0x4540
    float middleX;              // 0x4544
    float middleY;              // 0x4548
    float scaleX;               // 0x454C
    float scaleY;               // 0x4550
    int unknown4554[2];
    float f455C;                // 0x455C
    float f4560;                // 0x4560
    int unknown4564[4];
    float f4574;                // 0x4574
    float f4578;                // 0x4578
    char pad457C[0x45E0 - 0x457C];
    int lightsDirty;            // 0x45E0
    int matrixDirty;            // 0x45E4
};

void VIRaster::Frustum(VIMatrix44 &m, float left, float right, float top, float bottom, float near, float far)
{
    m.row[0].x = (near + near) / (right - left);
    m.row[0].y = 0.0f;
    m.row[0].z = 0.0f;
    m.row[0].w = 0.0f;
    m.row[1].x = 0.0f;
    m.row[1].y = (near + near) / (top - bottom);
    m.row[1].z = 0.0f;
    m.row[1].w = 0.0f;
    m.row[2].x = (right + left) / (right - left);
    m.row[2].y = (top + bottom) / (top - bottom);
    m.row[2].z = (far + near) / (far - near);
    m.row[2].w = 1.0f;
    m.row[3].x = 0.0f;
    m.row[3].y = 0.0f;
    m.row[3].z = far * -2.0f * near / (far - near);
    m.row[3].w = 0.0f;
}

void VIRaster::Orthographic(VIMatrix44 &m, float left, float right, float top, float bottom, float near, float far)
{
    m.row[0].x = 2.0f / (right - left);
    m.row[0].y = 0.0f;
    m.row[0].z = 0.0f;
    m.row[0].w = 0.0f;
    m.row[1].x = 0.0f;
    m.row[1].y = 2.0f / (top - bottom);
    m.row[1].z = 0.0f;
    m.row[1].w = 0.0f;
    m.row[2].x = 0.0f;
    m.row[2].y = 0.0f;
    m.row[2].z = -2.0f / (far - near);
    m.row[2].w = 0.0f;
    m.row[3].x = -(right + left) / (right - left);
    m.row[3].y = -(top + bottom) / (top - bottom);
    m.row[3].z = -(far + near) / (far - near);
    m.row[3].w = 1.0f;
}

int VIRaster::Viewport(int left, int top, int right, int bottom)
{
    viewX = left;
    viewY = top;
    viewWidth = right - left + 1;
    viewHeight = bottom - top + 1;
    middleX = viewWidth * 0.5f;
    middleY = viewHeight * 0.5f;
    scaleX = 1.0f / middleX;
    scaleY = 1.0f / middleY;
    f4574 = 2048.0f - (f455C - (left + middleX));
    f4578 = 2048.0f - (f4560 - (top + middleY));
    CalcClipToScreen();
    SetGSScissoring();
    lightsDirty = 1;
    matrixDirty = 1;
    return 0;
}

int VIRaster::SetFog(int mode, float start, float end, const VIColor32F &color)
{
    fogMode = mode;
    fogStart = start;
    fogEnd = end;
    *(float *)0x700001F8 = 0.0f;
    *(float *)0x700001FC = 255.0f;
    fogColor = color;
    *(float *)0x700001F0 = (*(float *)0x700001F8 - *(float *)0x700001FC) / (fogEnd - fogStart);
    *(float *)0x700001F4 = (*(float *)0x700001FC * fogEnd - *(float *)0x700001F8 * fogStart) / (fogEnd - fogStart);
    SetFogRegisters();
    lightsDirty = 1;
    return 0;
}
