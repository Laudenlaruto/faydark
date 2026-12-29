// VIEffectVolume: drawing the shafts of light, the fog on the ground and the dust. The classes are partial.
#define VIMATRIX44_CTOR
#include "vimath.h"

extern "C" {
float sinf(float angle);
float atanf(float tangent);
}

#define PI 3.14159265f

class VIColor32F {
public:
    float r, g, b, a;

    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

class VIRaster {
public:
    void SetMaterial(int material);
    void SetSolidFillUIAVGMaterial();
    void BeginTriFan();
    void EndTriFan();
    void Color(const VIColor32F &color);
    void UV(const VIVect2 &uv);
    void Vertex(const VIVect3 &at);
};

class VICamera {
public:
    int unknown0[2];
    VIVect3 direction;          // 0x08
    int unknown14[39];
    VIMatrix44 view;            // 0xB0
};

class VIScene {
public:
    int unknown0[2040];
    float hour;                 // 0x1FE0: of the day
    int unknown1FE4[2797];
    int dictionary;             // 0x4B98
    VIRaster *raster;           // 0x4B9C
};

class VIEffectVolume {
public:
    enum { FOLLOWS_SUN = 2 };

    struct Shaft {
        int alive;              // 0x00
        VIVect3 at;             // 0x04
        float width;            // 0x10: half of it
        float height;           // 0x14
        float age;              // 0x18
        float life;             // 0x1C
    };

    struct Fog {
        int alive;              // 0x00
        VIVect3 at;             // 0x04
        int card;               // 0x10
        float width;            // 0x14
        float height;           // 0x18
        float age;              // 0x1C
        float life;             // 0x20
    };

    struct Dust {
        int alive;              // 0x00
        VIVect3 at;             // 0x04
        int card;               // 0x10
        int unknown14;
        float width;            // 0x18
        float height;           // 0x1C
        float age;              // 0x20
        int unknown24[2];
        float speed;            // 0x2C: 1 / its life
        VIVect3 to;             // 0x30
    };

    int RenderLightShafts(VICamera &camera, VIMatrix44 &world);
    int RenderGroundFog(VICamera &camera, VIMatrix44 &world);
    int RenderDustStorm(VICamera &camera, VIMatrix44 &world);
    VIMatrix44 PrepareBillboardTransform(const VIMatrix44 &view, const VIMatrix44 &world, VIMatrix44 *transform);

    static VIScene *mScene;

    int unknown0[10];
    float f28;                  // 0x28
    float density;              // 0x2C
    int unknown30[3];
    unsigned int flags;         // 0x3C
    int unknown40[3];
    int materials[2];           // 0x4C
    int count;                  // 0x54
    void *particles;            // 0x58
    float strength;             // 0x5C
    float f60;                  // 0x60
};

// each corner by the place of its shaft
#define MOVE(corner, by) \
    { \
        VIVect3 &moved = corner; \
        moved.x += by.x; \
        moved.y += by.y; \
        moved.z += by.z; \
    }

extern VIVect3 sFogCard[8][4];
extern VIVect3 sDustCard[60][4];

int VIEffectVolume::RenderLightShafts(VICamera &camera, VIMatrix44 &matrix)
{
    if (strength == 0.0f || f60 == 0.0f)
        return 0;
    float sun = 0.0f;
    float hour = mScene->hour;
    if (flags & FOLLOWS_SUN) {
        if (hour < 9.0f)
            sun = -1.0f;
        else if (hour < 15.0f)
            sun = -1.0f + (hour - 9.0f) / 3.0f;
        else
            sun = 1.0f;
        if (hour < 9.0f)
            strength = 0.0f;
        else if (hour < 10.0f)
            strength = hour - 9.0f;
        else if (hour < 14.0f)
            strength = 1.0f;
        else if (hour < 15.0f)
            strength = 15.0f - hour;
        else
            strength = 0.0f;
        if (strength == 0.0f)
            return 0;
    }
    Shaft *shaft = (Shaft *)particles;
    VIRaster *raster = mScene->raster;
    if (!shaft)
        return -1;
    int number = count;
    if (materials[0] != -1)
        raster->SetMaterial(materials[0]);
    else
        raster->SetSolidFillUIAVGMaterial();
    VIVect3 direction;
    VIMatrix44 transform;
    VIMatrix44 turn;
    direction = camera.direction;
    turn.Identity();
    if (direction.x > 0.0f)
        turn.RotateY(atanf(direction.z / -direction.x) - PI / 2.0f);
    else
        turn.RotateY(atanf(direction.z / -direction.x) + PI / 2.0f);
    VIMatrix44 inverse = PrepareBillboardTransform(turn, matrix, &transform);
    VIVect3 slant;
    if (flags & FOLLOWS_SUN)
        inverse.Mul(VIVect3(sun, 0.0f, 0.0f), slant);
    VIVect3 world[4];
    float alpha = f60 * strength * ((1.0f - density) * 0.5f + 0.5f);
    for (int i = 0; i < number; i++, shaft++) {
        if (shaft->alive) {
            transform.Mul(VIVect3(-shaft->width, 0.0f, 0.0f), world[0]);
            transform.Mul(VIVect3(shaft->width, 0.0f, 0.0f), world[1]);
            transform.Mul(VIVect3(shaft->width, -shaft->height, 0.0f), world[2]);
            transform.Mul(VIVect3(-shaft->width, -shaft->height, 0.0f), world[3]);
            MOVE(world[0], shaft->at)
            MOVE(world[1], shaft->at)
            MOVE(world[2], shaft->at)
            MOVE(world[3], shaft->at)
            if (flags & FOLLOWS_SUN) {
                world[2] += VIVect3(slant.x * shaft->height, slant.y * shaft->height, slant.z * shaft->height);
                world[3] += VIVect3(slant.x * shaft->height, slant.y * shaft->height, slant.z * shaft->height);
            }
            raster->Color(VIColor32F(1.0f, 1.0f, 1.0f, sinf(shaft->age / shaft->life * PI) * alpha));
            raster->BeginTriFan();
            raster->UV(VIVect2(0.0f, 0.0f));
            raster->Vertex(world[0]);
            raster->UV(VIVect2(1.0f, 0.0f));
            raster->Vertex(world[1]);
            raster->UV(VIVect2(1.0f, 1.0f));
            raster->Vertex(world[2]);
            raster->UV(VIVect2(0.0f, 1.0f));
            raster->Vertex(world[3]);
            raster->UV(VIVect2(1.0f, 1.0f));
            raster->Vertex(world[2]);
            raster->UV(VIVect2(1.0f, 0.0f));
            raster->Vertex(world[1]);
            raster->EndTriFan();
        }
    }
    return 0;
}

int VIEffectVolume::RenderGroundFog(VICamera &camera, VIMatrix44 &matrix)
{
    if (strength == 0.0f || f60 == 0.0f)
        return 0;
    Fog *fogs = (Fog *)particles;
    VIRaster *raster = mScene->raster;
    if (!fogs)
        return -1;
    int number = count;
    if (materials[0] != -1)
        raster->SetMaterial(materials[0]);
    else
        raster->SetSolidFillUIAVGMaterial();
    VIMatrix44 transform;
    PrepareBillboardTransform(camera.view, matrix, &transform);
    VIVect3 world[4];
    VIVect3 local[4];
    float thickness = (1.0f - density) * 0.5f + 0.5f;
    for (int i = 0; i < number; i++) {
        Fog &fog = fogs[i];
        if (fog.alive) {
            const VIVect3 *card = sFogCard[fog.card];
            float shade = sinf(fog.age / fog.life * PI) * thickness;
            local[0] = card[0];
            local[1] = card[1];
            local[2] = card[2];
            local[3] = card[3];
            local[0].x *= fog.width;
            local[1].x *= fog.width;
            local[2].x *= fog.width;
            local[3].x *= fog.width;
            local[0].y *= fog.height;
            local[1].y *= fog.height;
            local[2].y *= fog.height;
            local[3].y *= fog.height;
            transform.row[3].x = fog.at.x;
            transform.row[3].y = fog.at.y + shade * 1.5f;
            transform.row[3].z = fog.at.z;
            transform.Mul(local[0], world[0]);
            transform.Mul(local[1], world[1]);
            transform.Mul(local[2], world[2]);
            transform.Mul(local[3], world[3]);
            raster->Color(VIColor32F(1.0f, 1.0f, 1.0f, f28 * f60 * (strength * shade)));
            raster->BeginTriFan();
            raster->UV(VIVect2(0.0f, 0.0f));
            raster->Vertex(world[0]);
            raster->UV(VIVect2(1.0f, 0.0f));
            raster->Vertex(world[1]);
            raster->UV(VIVect2(1.0f, 1.0f));
            raster->Vertex(world[2]);
            raster->UV(VIVect2(0.0f, 1.0f));
            raster->Vertex(world[3]);
            raster->UV(VIVect2(1.0f, 1.0f));
            raster->Vertex(world[2]);
            raster->UV(VIVect2(1.0f, 0.0f));
            raster->Vertex(world[1]);
            raster->EndTriFan();
        }
    }
    return 0;
}

int VIEffectVolume::RenderDustStorm(VICamera &camera, VIMatrix44 &matrix)
{
    if (strength == 0.0f || f60 == 0.0f)
        return 0;
    Dust *dusts = (Dust *)particles;
    VIRaster *raster = mScene->raster;
    if (!dusts)
        return -1;
    int number = count;
    if (materials[0] != -1)
        raster->SetMaterial(materials[0]);
    else
        raster->SetSolidFillUIAVGMaterial();
    VIMatrix44 transform;
    PrepareBillboardTransform(camera.view, matrix, &transform);
    VIVect3 world[4];
    VIVect3 local[4];
    VIVect3 at;
    float thickness = (1.0f - density) * 0.5f + 0.5f;
    for (int i = 0; i < number; i++) {
        Dust &dust = dusts[i];
        if (dust.alive) {
            const VIVect3 *card = sDustCard[dust.card];
            float shade = sinf(dust.age * dust.speed * PI) * thickness;
            at = dust.to;
            at -= dust.at;
            at *= dust.age * dust.speed;
            at += dust.at;
            local[0] = card[0];
            local[1] = card[1];
            local[2] = card[2];
            local[3] = card[3];
            local[0].x *= dust.width;
            local[1].x *= dust.width;
            local[2].x *= dust.width;
            local[3].x *= dust.width;
            local[0].y *= dust.height;
            local[1].y *= dust.height;
            local[2].y *= dust.height;
            local[3].y *= dust.height;
            transform.row[3].x = at.x;
            transform.row[3].y = at.y;
            transform.row[3].z = at.z;
            transform.Mul(local[0], world[0]);
            transform.Mul(local[1], world[1]);
            transform.Mul(local[2], world[2]);
            transform.Mul(local[3], world[3]);
            raster->Color(VIColor32F(1.0f, 1.0f, 1.0f, f28 * f60 * (strength * shade)));
            raster->BeginTriFan();
            raster->UV(VIVect2(0.0f, 0.0f));
            raster->Vertex(world[0]);
            raster->UV(VIVect2(1.0f, 0.0f));
            raster->Vertex(world[1]);
            raster->UV(VIVect2(1.0f, 1.0f));
            raster->Vertex(world[2]);
            raster->UV(VIVect2(0.0f, 1.0f));
            raster->Vertex(world[3]);
            raster->UV(VIVect2(1.0f, 1.0f));
            raster->Vertex(world[2]);
            raster->UV(VIVect2(1.0f, 0.0f));
            raster->Vertex(world[1]);
            raster->EndTriFan();
        }
    }
    return 0;
}
