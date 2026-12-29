// VIESFParse: a material with its layers. VIMaterial is partial.
#include "viesfparse.h"

enum VIMaterialFillType { VIMATERIALFILL_NONE, VIMATERIALFILL_TEXTURE };
enum VIMaterialWrapMode {};
enum VIAlphaBlendMode {};

class VIMaterial {
public:
    int Init(int layers);
    int SetTessellate(int on);
    int SetEmissiveColor(const VIColor32 &color);
    int SetLayerFillType(int layer, VIMaterialFillType type);
    int SetLayerUVSet(int layer, int set);
    int SetLayerTexture(int layer, int surface, VIRaster &raster, VIDictionary &dictionary);
    int SetLayerWrapMode(int layer, VIMaterialWrapMode mode);
    int SetLayerBlendMode(int layer, VIAlphaBlendMode mode);
    int SetLayerColor(int layer, const VIColor32 &color);
    int SetLayerUVTransform(int layer, const VIMatrix33 &transform);
    int SetLayerTextureLODBias(int layer, float bias);
    int SetLayerUVRate(int layer, const VIVect2 &rate);
};

int VIESFParse::ParseMaterial(VIMaterial *material)
{
    int layers;
    unsigned int flags;
    int wrap;
    int blend;
    VIColor32 color;
    unsigned int id;
    int surface;
    VIMatrix33 transform;
    VIVect2 rate;
    float bias;
    if (progress)
        progress(progressData);
    file->Read(layers);
    if (material->Init(layers) < 0)
        return -1;
    if (file->ObjectVersion() >= 2) {
        file->Read(flags);
        if (flags & 1)
            material->SetTessellate(1);
    }
    if (file->ObjectVersion() >= 3) {
        file->Read(color.r);
        file->Read(color.g);
        file->Read(color.b);
        file->Read(color.a);
        material->SetEmissiveColor(color);
    }
    for (int i = 0; i < layers; i++) {
        file->Read(flags);
        if (!(flags & 1))
            material->SetLayerFillType(i, VIMATERIALFILL_NONE);
        else
            material->SetLayerFillType(i, VIMATERIALFILL_TEXTURE);
        if (!(flags & 2))
            material->SetLayerUVSet(i, 0);
        else
            material->SetLayerUVSet(i, 1);
        file->Read(id);
        if (id) {
            if (dictionary->FindTyped(id, VIRESOURCE_SURFACE, surface))
                material->SetLayerTexture(i, surface, *raster, *dictionary);
            else
                return -1;
        }
        file->Read(wrap);
        material->SetLayerWrapMode(i, (VIMaterialWrapMode)wrap);
        file->Read(blend);
        material->SetLayerBlendMode(i, (VIAlphaBlendMode)blend);
        file->Read(color.r);
        file->Read(color.g);
        file->Read(color.b);
        file->Read(color.a);
        material->SetLayerColor(i, color);
        file->Read(transform.row[0].x);
        file->Read(transform.row[0].y);
        file->Read(transform.row[0].z);
        file->Read(transform.row[1].x);
        file->Read(transform.row[1].y);
        file->Read(transform.row[1].z);
        file->Read(transform.row[2].x);
        file->Read(transform.row[2].y);
        file->Read(transform.row[2].z);
        material->SetLayerUVTransform(i, transform);
        if (file->ObjectVersion() == 0) {
            file->Read(bias);
            bias = 0.8f;
        } else {
            file->Read(bias);
        }
        material->SetLayerTextureLODBias(i, bias);
        file->Read(rate.x);
        file->Read(rate.y);
        material->SetLayerUVRate(i, rate);
    }
    if (file->ReadEnd() < 0)
        return -1;
    return 0;
}
