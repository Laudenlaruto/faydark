// Lighting (main/Light).
#include "light.h"

void lightSetColorScale(float r, float g, float b)
{
    charScaleR = r;
    charScaleG = g;
    charScaleB = b;
    charAmbient[0] = (int)(charAmbient[0] * r);
    charAmbient[1] = (int)(charAmbient[1] * g);
    charAmbient[2] = (int)(charAmbient[2] * b);
    charDirect[0] = (int)(charDirect[0] * r);
    charDirect[1] = (int)(charDirect[1] * g);
    charDirect[2] = (int)(charDirect[2] * b);
    charDirect2[0] = (int)(charDirect2[0] * r);
    charDirect2[1] = (int)(charDirect2[1] * g);
    charDirect2[2] = (int)(charDirect2[2] * b);
}

void lightResetOptionalParams()
{
    float k = D_0047FCB8;
    charAmbient[0] = scene.colB[0];
    charAmbient[1] = scene.colB[1];
    charAmbient[2] = scene.colB[2];
    charAmbient[3] = scene.colB[3];
    charDirect[0] = scene.colA[0];
    charDirect[1] = scene.colA[1];
    charDirect[2] = scene.colA[2];
    charDirect[3] = scene.colA[3];
    charDirect2[0] = (int)(scene.ambient[0] * k);
    charDirect2[1] = (int)(scene.ambient[1] * k);
    charDirect2[2] = (int)(scene.ambient[2] * k);
    charDirect2[3] = scene.colA[3];
    charScaleB = 1.0f;
    charScaleG = 1.0f;
    charScaleR = 1.0f;
    if (interfaceMode >= 10)
        interfaceMode -= 10;
    charDirectDir = scene.dirA;
    charDirectDir2 = scene.dirB;
    ambientOnly = 0;
    disableVolumetricLighting = 0;
}

static inline void lightUnlink(Light *l)
{
    if (l->prev)
        l->prev->next = l->next;
    if (l->next)
        l->next->prev = l->prev;
}

static inline void lightLink(Light *l)
{
    int cx = ((int)l->x + 0x2D00) >> 8;
    int cy = ((int)l->y + 0x2D00) >> 8;
    Light *slot;
    if ((unsigned)cx < 0x5A && cy >= 0 && cy < 0x5A)
        slot = (Light *)&lightGrid[cy * 0x5A + cx];
    else
        slot = (Light *)&offTheGrid_00486848;
    l->next = slot->next;
    l->prev = slot;
    slot->next = l;
    if (l->next)
        l->next->prev = l;
}

void lightAdd(Light *l)
{
    lightUnlink(l);
    int cx = ((int)l->x + 0x2D00) >> 8;
    int cy = ((int)l->y + 0x2D00) >> 8;
    l->prev = 0;
    l->next = 0;
    Light *slot;
    if ((unsigned)cx < 0x5A && cy >= 0 && cy < 0x5A)
        slot = (Light *)&lightGrid[cy * 0x5A + cx];
    else
        slot = (Light *)&offTheGrid_00486848;
    l->next = slot->next;
    l->prev = slot;
    slot->next = l;
    if (l->next)
        l->next->prev = l;
}

void lightActivate(Light *l)
{
    lightUnlink(l);
    int cx = ((int)l->x + 0x2D00) >> 8;
    int cy = ((int)l->y + 0x2D00) >> 8;
    l->prev = 0;
    l->next = 0;
    Light *slot;
    if ((unsigned)cx < 0x5A && cy >= 0 && cy < 0x5A)
        slot = (Light *)&lightGrid[cy * 0x5A + cx];
    else
        slot = (Light *)&offTheGrid_00486848;
    l->next = slot->next;
    l->prev = slot;
    slot->next = l;
    if (l->next)
        l->next->prev = l;
}

void lightDeactivate(Light *l)
{
    lightUnlink(l);
    l->prev = 0;
    l->next = 0;
}

void lightUpdatePosition(Light *l)
{
    if (l->prev) {
        lightUnlink(l);
        lightLink(l);
    }
}

void lightGetAmbient(short *out)
{
    out[0] = scene.ambient[0];
    out[1] = scene.ambient[1];
    out[2] = scene.ambient[2];
    out[3] = scene.ambient[3];
}

void lightSetCharLightBoost(float)
{
}

void lightDisableVolumetricLighting()
{
    disableVolumetricLighting = 1;
}

void lightSetAmbientOffset(short *offset)
{
    charAmbient[0] = maxInt(scene.ambient[0] + offset[0], 0);
    charAmbient[1] = maxInt(scene.ambient[1] + offset[1], 0);
    charAmbient[2] = maxInt(scene.ambient[2] + offset[2], 0);
    charAmbient[3] = maxInt(scene.ambient[3] + offset[3], 0);
}

void lightSetAmbientColor(short *color)
{
    charAmbient[0] = color[0];
    charAmbient[1] = color[1];
    charAmbient[2] = color[2];
    charAmbient[3] = color[3];
}

#ifdef NONMATCHING
// 5/13: same stores, but the emission order differs; with the base at charDirect[0] (retail) the source
// order that rotates into retail's D0,E0,A,D3,D2,D1,E3,E2,E1 moves the base to element 3 instead.
void lightSetAmbientOnly()
{
    charDirect[0] = 0;
    charDirect2[0] = 0;
    ambientOnly = 1;
    charDirect[1] = 0;
    charDirect[2] = 0;
    charDirect[3] = 0;
    charDirect2[1] = 0;
    charDirect2[2] = 0;
    charDirect2[3] = 0;
}
#endif

void lightClear()
{
    interfaceMode = 0;
    lightGlobalCharLightScale(1.0f);
}

void lightPopSceneLights()
{
    if (interfaceMode > 0) {
        interfaceMode--;
        scene = savedScene;
        transformSceneLightTask();
    }
}

void lightSetPrimaryDirectional(Point3 dir, short *color)
{
    charDirect[0] = color[0];
    charDirect[1] = color[1];
    charDirect[2] = color[2];
    charDirect[3] = color[3];
    matTransform34Vec(&charDirectDir, &worldCameraMatrix, &dir);
    charDirectDir.z = -charDirectDir.z;
}

void lightSetSecondaryDirectional(Point3 dir, short *color)
{
    charDirect2[0] = color[0];
    charDirect2[1] = color[1];
    charDirect2[2] = color[2];
    charDirect2[3] = color[3];
    matTransform34Vec(&charDirectDir2, &worldCameraMatrix, &dir);
    charDirectDir2.z = -charDirectDir2.z;
}

void lightDisableLocalLights()
{
    interfaceMode += 10;
}

void lightGlobalCharLightScale(float scale)
{
    globalCharLightScale = scale;
}
