// VIRaster with the classes that it hands out, and the methods that retail expands in some files and calls in others: a file that has
// them expanded defines the macro of the group before it includes this. Files that only call the renderer take viraster_class.h.
#ifndef VIRASTER_H
#define VIRASTER_H

#include "viraster_class.h"
#include "vimaterial.h"
#include "visurface.h"
#include "viprimbuffer.h"
#include "virfont.h"

#ifdef VIRASTER_INLINE_SET              // viraster.cpp: the setters of the default materials and EnableAllLights()
inline int VIRaster::SetMaterial(int material)
{
    if (AddMaterial(material, &dmaTag) < 0)
        return -1;
    FlushDMABufferIfFull();
    return 0;
}

inline int VIRaster::EnableAmbient(int enable)
{
    *(char *)0x70000220 = enable;
    lightsDirty = 1;
    return 0;
}

inline int VIRaster::EnableSunLight(int enable)
{
    *(char *)0x70000221 = enable;
    lightsDirty = 1;
    return 0;
}

inline int VIRaster::EnableAllPointLights(int enable)
{
    ((char *)0x70000222)[0] = enable;
    lightsDirty = 1;
    return 0;
}
#endif

#ifdef VIRASTER_INLINE_RESOURCES        // viraster_21.cpp, viraster_tesspack.cpp
inline int VIRaster::ShareSurface(int index)
{
    ++surfaces[index]->users;
    return 0;
}

inline VIMaterial *VIRaster::GetMaterialPalEntry(int palette, int i)
{
    i = materialPals[palette]->materials[i];
    return (VIMaterial *)i;
}
#endif

#ifdef VIRASTER_INLINE_DEPTHSORT        // viraster_primbuffer.cpp, viraster_tesspack.cpp
inline int VIRaster::MaterialHasDepthSort(int material)
{
    return ((VIMaterial *)material)->layers[0].blendMode == 0;
}
#endif

#ifdef VIRASTER_INLINE_VERTICES         // viraster_string.cpp, viraster_string3d.cpp
inline int VIRaster::BeginTriFan()
{
    if (microcode != MICRO_RASTER)
        UploadRasterMicro(&dmaTag);
    if (lightsDirty) {
        CalcMatrices();
        UploadMatrices(&dmaTag);
    }
    vertexCount = 0;
    first = (VIQWord *)dmaTag;
    building = 2;
    first++;
    vertex = first + 2;
    return 0;
}

inline int VIRaster::Color(const VIColor32F &newColor)
{
    color = newColor;
    return 0;
}

inline int VIRaster::UV(const VIVect2 &newUV)
{
    uv = newUV;
    return 0;
}
#endif

#endif
