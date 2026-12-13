// Unit main/Torch.
#include "gameobject.h"
#include "creature.h"

// Reads whether it is lit (f8A) and sets the flag that goes with it: 0x200 when lit, 1 when not.
int Torch::msg_load(char *buf)
{
    char *start = buf;
    buf += 4;
    int v = *(int *)(buf - 4);
    f8A = v;
    flags &= ~0x201;
    if ((v << 24) != 0)
        flags |= 0x200;
    else
        flags |= 1;
    return buf - start;
}

void objectAddToRunList(GameObject *o);

Candle2::Candle2(Point3 pos) : GameObject(pos, 0, 0)
{
    c28 = -16;
    flags |= 1;
    f4C = 0;
    f4D = 0;
    objectAddToRunList(this);
}

void lightAdd(Light *l);

Lamp::Lamp(Point3 pos) : GameObject(pos, 0, 0)
{
    Light *l = &light;
    l->castsFloorLight = 0;
    Point3 p = pos;
    *(Point3 *)&light.x = p;
    l->radius = 240.0f;
    l->intensity = 1.736111e-05f;
    l->worldRadius = 240.0f;
    l->worldDirZ = 1.736111e-05f;
    l->worldDirW = 1.0f;
    l->colR = 200;
    l->colG = 150;
    l->colB = 50;
    l->worldCol[0] = 200;
    l->worldCol[1] = 150;
    l->worldCol[2] = 50;
    l->f10 = 0;
    l->worldCol[3] = 0;
    l->mode = 0;
    lightAdd(l);
    light.castsFloorLight = 1;
    flags |= 1;
    c28 = -16;
    light.worldCol[0] = 0x33;
    light.worldCol[1] = 0x27;
    light.worldCol[2] = 0x12;
    f88 = 0;
    f89 = 0;
    light.worldCol[3] = 0;
    objectAddToRunList(this);
}

Candle::Candle(Point3 pos, int kind) : GameObject(pos, 0, 0)
{
    Light *l = &light;
    l->castsFloorLight = 0;
    Point3 p = pos;
    *(Point3 *)&light.x = p;
    l->radius = 240.0f;
    l->intensity = 1.736111e-05f;
    l->worldRadius = 240.0f;
    l->worldDirZ = 1.736111e-05f;
    l->worldDirW = 1.0f;
    l->colR = 200;
    l->colG = 150;
    l->colB = 50;
    l->worldCol[0] = 200;
    l->worldCol[1] = 150;
    l->worldCol[2] = 50;
    l->f10 = 0;
    l->worldCol[3] = 0;
    l->mode = 0;
    lightAdd(l);
    light.castsFloorLight = 1;
    flags |= 1;
    c28 = -16;
    f90 = kind;
    light.worldCol[0] = 0x33;
    light.worldCol[1] = 0x27;
    light.worldCol[2] = 0x12;
    f88 = 0;
    f8C = 0;
    f8D = 0;
    light.worldCol[3] = 0;
    objectAddToRunList(this);
}

struct _texture;
extern _texture *haloTexture5;
void P_FaceSprite(Point3 at, float size, float spin, int r, int g, int b, int a, _texture *tex, short blend, int mode);

extern _texture *haloTexture4;
float ef1Noise(int seed);

extern char levelName[];
extern char D_004857D8[];
char *strstr(const char *s, const char *sub);
void objectRemoveFromRunList(GameObject *o);

// Flickers the radius of its light; in the levels the string names, the light is not used for world lighting. Leaves the
// run list once its counter passes 30.
void Lantern::msg_run()
{
    float n = ef1Noise((int)this * 0x19660D + frameNm * 16 + 0x7EFE41);
    float r = (float)((int)(n * 22.0f) + 0xA0);
    Light *l = &light;
    l->radius = r;
    l->worldRadius = r;
    float inv = 1.0f / (r * r);
    l->intensity = inv;
    l->worldDirZ = inv;
    if (strstr(levelName + 0x51, D_004857D8))
        light.worldRadius = 0;
    if (f95 > 30) {
        objectRemoveFromRunList(this);
        f94 = 0;
    }
    f95++;
}

// An orange halo that flickers; the first time it is drawn the lantern also goes on the run list.
void Lantern::msg_draw()
{
    float n = ef1Noise((int)this * 0x19660D + frameNm * 16 + 0x7EFE41);
    P_FaceSprite(f88, 10.0f, (float)(((int)(n * 22.0f) << 5) + 0x65E4), 0xFA, 0x96, 0, 0x28, haloTexture4, 0, 2);
    f95 = 0;
    if (!f94) {
        objectAddToRunList(this);
        f94 = 1;
    }
}

// A halo sprite; the first time it is drawn the lamp also goes on the run list.
void Lamp::msg_draw()
{
    P_FaceSprite(pos, 13.0f, 7963.0f, 0x80, 0x64, 0x5A, 0x73, haloTexture5, 0, 2);
    f89 = 0;
    if (!f88) {
        objectAddToRunList(this);
        f88 = 1;
    }
}

extern _texture *haloTexture2;

// Lit torches (lit != 0) start in the 0x200 state, unlit ones in state 1.
Torch::Torch(Point3 pos, char **tags, int lit) : GameObject(pos, 0, tags)
{
    Light *l = &light;
    l->castsFloorLight = 0;
    Point3 p = pos;
    *(Point3 *)&light.x = p;
    l->radius = 240.0f;
    l->intensity = 0.00001736111f;
    l->worldRadius = 240.0f;
    l->worldDirZ = 0.00001736111f;
    l->worldDirW = 1.0f;
    l->colR = 200;
    l->colG = 150;
    l->colB = 50;
    l->worldCol[0] = 200;
    l->worldCol[1] = 150;
    l->worldCol[2] = 50;
    l->f10 = 0;
    l->worldCol[3] = 0;
    l->mode = 0;
    lightAdd(l);
    f8A = lit;
    light.castsFloorLight = 1;
    if ((char)lit)
        flags |= 0x200;
    else
        flags |= 1;
    c28 = -16;
    light.worldCol[0] = 0x33;
    light.worldCol[1] = 0x27;
    light.worldCol[2] = 0x12;
    light.worldCol[3] = 0;
    f88 = 0;
    f89 = 0;
    flags |= 0x10008;
}

#ifdef NONMATCHING
extern const float D_0048198C;

// Draft (82/86 aligned, size equal): f88 copies this->pos, not the parameter. Left: retail loads 51 before -16 for the
// worldCol[0]/c28 stores (li order only); rasolve finds no register change.
Lantern::Lantern(Point3 pos) : GameObject(pos, 0, 0)
{
    Light *l = &light;
    l->castsFloorLight = 0;
    Point3 p = pos;
    *(Point3 *)&light.x = p;
    l->radius = 240.0f;
    l->intensity = 0.00001736111f;
    l->worldRadius = 240.0f;
    l->worldDirZ = 0.00001736111f;
    l->worldDirW = 1.0f;
    l->colR = 200;
    l->colG = 150;
    l->colB = 50;
    l->worldCol[0] = 200;
    l->worldCol[1] = 150;
    l->worldCol[2] = 50;
    l->f10 = 0;
    l->worldCol[3] = 0;
    l->mode = 0;
    lightAdd(l);
    light.castsFloorLight = 1;
    flags |= 0x10001;
    f88 = this->pos;
    light.worldCol[0] = 0x33;
    c28 = -16;
    light.worldCol[1] = 0x27;
    light.worldCol[2] = 0x12;
    f94 = 0;
    f95 = 0;
    light.worldCol[3] = 0;
    objectAddToRunList(this);
}
#endif

extern ParticleDef lampParticle;

// Flickers the radius of its light and throws two sparks every frame (random direction, normalized, speed 2.846).
// Leaves the run list once its counter passes 30.
void Lamp::msg_run()
{
    float n = ef1Noise((int)this * 0x19660D + frameNm * 16 + 0x7EFE41);
    Light *l = &light;
    float r = (float)((int)(n * 22.0f) + 0xD8);
    l->radius = r;
    l->worldRadius = r;
    float inv = 1.0f / (r * r);
    l->intensity = inv;
    l->worldDirZ = inv;
    Point3 v;
    Point3 w;
    for (int i = 0; i < 2; i++) {
        do {
            w.x = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
            w.y = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
            w.z = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
        } while (w.x * w.x + w.y * w.y + w.z * w.z > 1.0f);
        v = w;
        float k = 1.0f / sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
        v.x = v.x * k * 2.846f;
        v.y = v.y * k * 2.846f;
        v.z = v.z * k * 2.846f;
        P_AddParticle(&lampParticle, &pos, &v, 0.0f);
    }
    if ((signed char)f89 > 30) {
        objectRemoveFromRunList(this);
        f88 = 0;
    }
    f89++;
}

#ifdef NONMATCHING
extern ParticleDef candle2Particle;

// Random point in the unit sphere, by rejection.
static inline void randSphere(GameObject *o, Point3 *p)
{
    do {
        p->x = 2.0f * ((float)(int)o->eRand() * (1.0f / 65536.0f)) - 1.0f;
        p->y = 2.0f * ((float)(int)o->eRand() * (1.0f / 65536.0f)) - 1.0f;
        p->z = 2.0f * ((float)(int)o->eRand() * (1.0f / 65536.0f)) - 1.0f;
    } while (p->x * p->x + p->y * p->y + p->z * p->z > 1.0f);
}

// Draft (133/159 aligned, size 0x27c vs retail 0x270): same shape as Candle::msg_run, using the randSphere helper; retail
// hoists the float constants and keeps a pointer into the stack temporaries live, so the prologue differs.
// Throws a spark every frame (a random direction doubled, and flipped upwards); leaves the run list once its counter
// passes 30.
void Candle2::msg_run()
{
    float k = 0.29999998f;
    Point3 v;
    Point3 w;
    for (int n = 0; n >= 0; n--) {
        randSphere(this, &v);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = v.z * k + 3.5f;
        randSphere(this, &w);
        w.z *= 2.0f;
        w.x *= 2.0f;
        w.y *= 2.0f;
        if (w.z < 0.0f)
            w.z = -w.z;
        w.y = pos.y;
        w.x = pos.x;
        w.z = w.z + pos.z + 5.0f;
        P_AddParticle(&candle2Particle, &w, &v, 0.0f);
    }
    if ((signed char)f4D > 30) {
        objectRemoveFromRunList(this);
        f4C = 0;
    }
    f4D++;
}

extern ParticleDef candleParticle asm("candleParticle_007D7CE0");

// Draft (118/196 aligned, size 0x318 vs retail 0x2fc, frame equal): the structure is right (randSphere helper), but retail
// hoists the sphere constants differently and the spark loop counter lives in a different register.
// Throws a spark every frame; every fifth frame the light radius flickers (bigger when f90 is 1). Leaves the run list
// once its counter passes 30.
void Candle::msg_run()
{
    float k = 0.29999998f;
    Point3 v;
    Point3 w;
    for (int n = 0; n >= 0; n--) {
        randSphere(this, &v);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = v.z * k + 3.5f;
        randSphere(this, &w);
        if (w.z < 0.0f)
            w.z = -w.z;
        w.x = pos.x;
        w.y = pos.y;
        if (f90 == 1)
            w.z = w.z + pos.z + 8.0f;
        else
            w.z = w.z + pos.z - 4.0f;
        P_AddParticle(&candleParticle, &w, &v, 0.0f);
    }
    if (++f88 == 5) {
        f88 = 0;
        int r;
        if (f90 == 1)
            r = ((eRand() - 8) & 0xF) + 0x54;
        else
            r = ((eRand() - 8) & 0xF) + 0x30;
        Light *l = &light;
        float f = (float)r;
        l->radius = f;
        l->worldRadius = f;
        float inv = 1.0f / (f * f);
        l->intensity = inv;
        l->worldDirZ = inv;
    }
    if (f8D > 30) {
        objectRemoveFromRunList(this);
        f8C = 0;
    }
    f8D++;
}
#endif

// A flickering halo (two looks depending on the state in f8A); the first time it is drawn the torch also goes on the
// run list.
void Torch::msg_draw()
{
    Point3 p;
    p.x = pos.x;
    p.y = pos.y;
    p.z = pos.z - 6.0f;
    float n = ef1Noise((int)this * 0x19660D + frameNm * 16 + 0x7EFE41);
    int v = (int)(n * 22.0f);
    if ((unsigned)(f8A - 3) < 2)
        p.z += 12.0f;
    f89 = 0;
    if (!f88) {
        objectAddToRunList(this);
        f88 = 1;
    }
    if ((unsigned)(f8A - 2) < 2)
        P_FaceSprite(pos, 26.0f, (float)((v << 6) + 0x4E20), 0x7C, 0x51, 0x3E, 0x7D, haloTexture2, 0, 0);
    else
        P_FaceSprite(p, 25.0f, (float)((v << 6) + 0x36AC), 0xFA, 0x96, 0, 0x28, haloTexture2, 0, 2);
}

// Sets the attribute of that type (or takes the first free slot) of a description.
static inline void setAttribute(item::description *d, int type, int v2, int value, int v1)
{
    int n = 0;
    do {
        item::attribute *a = &d->attributes[n];
        if (a->type == -1 || (n++, a->type == type)) {
            a->type = type;
            a->v2 = v2;
            a->value = value;
            a->v1 = v1;
            break;
        }
    } while (n < 4);
}

#ifdef NONMATCHING
// Draft (55/79 aligned, 52 identical, size equal): retail walks two pointers (&type and &v2, 8 apart) and the call-site
// constants take a3/a2/t0-t3 in a different order; rasolve finds no exact allocation (best 63/79), so the loop shape differs.
// A creature touching the burning torch (f8A not 2 or 3) is burned every 12th frame.
void Torch::msg_collision(GameObject *other)
{
    if ((other->flags & 0x40) && (signed char)f8A != 2 && (signed char)f8A != 3) {
        if (frameNm % 12 == 0) {
            item::description d;
            setAttribute(&d, 0x15, 0, 1, 1);
            gameAttackResolver(other, this, 0.0f, 0.0f, 10000000, 0, 0, 0x100C040, &d, false);
        }
    }
}
#endif

#ifdef NONMATCHING
extern ParticleDef torchParticle asm("torchParticle_007D7BA0");
extern ParticleDef heatParticle asm("heatParticle_007D7C40");
extern ParticleDef fireSparkParticle;

// Draft: the structure follows the m2c output (spark count and spread depend on the state in f8A; every 8th frame it also
// throws a heat particle; random flicker of the light and a rare fire spark).
// Draft (122/504 aligned, size 0x790 vs retail 0x7e8, frame 208 vs 272): retail keeps more stack temporaries and the
// sphere constants hoisted into callee-saved float registers.
void Torch::msg_run()
{
    int count;
    switch (f8A) {
    case 2: count = 3; break;
    case 4: count = 4; break;
    case 5: count = 3; break;
    default: count = 1; break;
    }
    Point3 v;
    Point3 w;
    Point3 u;
    Point3 c1;
    Point3 t;
    Point3 d;
    Point3 c2;
    Point3 s;
    for (int n = count; n > 0; n--) {
        randSphere(this, &v);
        v.x *= 2.0f;
        v.y *= 2.0f;
        v.z = 2.0f * v.z + 4.8f;
        randSphere(this, &w);
        switch (f8A) {
        case 2:
        case 5:
            w.x *= 10.0f; w.y *= 10.0f; w.z += 5.0f;
            break;
        case 3:
            w.x *= 5.0f; w.y *= 5.0f; w.z += 10.0f;
            break;
        case 4:
            w.x *= 15.0f; w.y *= 15.0f; w.z += 10.0f;
            break;
        case 1:
            w.x *= 10.0f; w.y *= 10.0f;
            break;
        default:
            w.x *= 4.0f; w.y *= 4.0f; w.z *= 4.0f;
            break;
        }
        if (w.z < 0.0f)
            w.z = -w.z;
        w.x += pos.x;
        w.y += pos.y;
        w.z = w.z + pos.z - 12.0f;
        if (f8A == 3)
            P_AddParticle(&torchParticle, &w, &v, 0.25f);
        else
            P_AddParticle(&torchParticle, &w, &v, 0.0f);
        if (!(frameNm & 7) && (unsigned)(f8A - 4) >= 2) {
            v.z += (float)(int)eRand() * (1.0f / 65536.0f) * 20.0f;
            randSphere(this, &t);
            c1 = t;
            u.x = c1.x * 10.0f;
            u.y = c1.y * 10.0f;
            u.z = c1.z * 10.0f;
            w = u;
            if (w.z < 0.0f)
                w.z = -w.z;
            w.x += pos.x;
            w.y += pos.y;
            w.z += pos.z;
            P_AddParticle(&heatParticle, &w, &v, 0.0f);
        }
    }
    float nz = ef1Noise((int)this * 0x19660D + frameNm * 16 + 0x7EFE41);
    float r = (float)((int)(nz * 22.0f) + 0xA0);
    Light *l = &light;
    l->radius = r;
    l->worldRadius = r;
    float inv = 1.0f / (r * r);
    l->worldDirZ = inv;
    l->intensity = inv;
    l->x = pos.x + ef1Noise(frameNm * 2 + (int)this * 0x19660D) * 8.0f;
    l->y = pos.y + ef1Noise((int)this * 0x19660D + frameNm * 2 + 0x19660D) * 8.0f;
    l->z = pos.z + ef1Noise((int)this * 0x19660D + frameNm * 2 + 0x32CC1A) * 8.0f;
    if (f8A != 0 && f8A != 4 && eRand() < 0x31A) {
        randSphere(this, &s);
        c2 = s;
        d.x = c2.x * 30.36f;
        d.y = c2.y * 30.36f;
        d.z = c2.z * 30.36f + 12.65f;
        P_AddParticle(&fireSparkParticle, &pos, &d, 0.0f);
    }
    if ((signed char)f89 > 30) {
        objectRemoveFromRunList(this);
        f88 = 0;
    }
    f89++;
}
#endif
