// PhProp::msg_run (main/Prop), with the two constructors of Prop that it has inlined.
#define PHPROP_RUN              // Prop: the bits of f140 with a sign
#include "gameobject.h"
#include "body.h"
#include "objectlists.h"
#include "vec.h"

extern "C" int sprintf(char *, const char *, ...);
extern "C" char *strcpy(char *, const char *);
void objectAddToRunList(GameObject *o);
void matScale(Matrix34 *m, float s);
struct Corner {
    signed char x, y, z;
};
Corner *modelGetCollision(_modelHeader *m, int part);
void fxFlyingFire(Point3 *at, Point3 *way, float size, float strength, bool smoke);

Prop::Prop(Point3 at, _modelHeader *model, _texture *texture, long drawFlags, int props, Matrix34 *mat)
    : GameObject(at, 0, 0)
{
    flags |= 0x5809;
    objectUpdateInGrid(this);
    f140 = props | 1;
    radius = 4.0f;
    f110 = *mat;
    f4C = model;
    f50 = texture;
    fE8 = drawFlags;
    if (f140 & 2) {
        objectAddToRunList(this);
        flags |= 0x4000;
    }
    if (f140 & 4)
        flags |= 0x1000;
}

Prop::Prop(Point3 at, char *lump, char *modelName, char *textureName, long drawFlags, int props, Matrix34 *mat)
    : GameObject(at, 0, 0)
{
    flags |= 0x1809;
    objectUpdateInGrid(this);
    radius = 4.0f;
    f140 = props | 1;
    f110 = *mat;
    strcpy(f54, lump);
    strcpy(f64, modelName);
    strcpy(fA4, textureName);
    f4C = (_modelHeader *)lumpFindResource(f54, f64);
    f50 = (_texture *)lumpFindResource(f54, fA4);
    fE8 = drawFlags;
    if (f140 & 2) {
        objectAddToRunList(this);
        flags |= 0x4000;
    }
    if (f140 & 4)
        flags |= 0x1000;
}

// The next random number of an object, 0 to 65535 (as eRand).
inline int roll(GameObject *o)
{
    o->seed = o->seed * 0x19660D + 0x3C6EF35F;
    return o->seed >> 16;
}

// A thing that flies and falls (an item that was dropped, a piece of a barrel): it stands on the corners of its model's boxes, slides along walls, and
// when it has come to rest it becomes a prop, or an item to take.
void PhProp::msg_run()
{
    if (!f239 && !(frameNm & 7) && worldCheckForWater(world, pos, 12.0f, 0)) {
        f239 = 1;
        char name[64];
        seed = seed * 0x19660D + 0x3C6EF35F;
        sprintf(name, "foly_wtrsplash_sml%d.anm", 1);
        soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", name), this, 0.2f);
        worldPerturbWater(world, pos, 700.0f, 24.0f);
    }
    if (levelFlags & 0x100)
        body.vel.z -= 0.053999991f / body.invMass;
    else
        body.vel.z -= 0.17999997f / body.invMass;
    int down = 0;
    float floor = f228 + 2.0f;
    Point3 force(0.0f, 0.0f, 0.0f);
    Point3 torque(0.0f, 0.0f, 0.0f);
    f230 = 0;
    unsigned long parts = fE8;
    for (int i = 0; parts; i++, parts >>= 1) {
        if (!(parts & 1))
            continue;
        Corner *box = modelGetCollision(f4C, i);
        for (int k = 0; k < 8; k++) {
            Point3 corner(box[k].x - fF0.x, box[k].y - fF0.y, box[k].z - fF0.z);
            if (corner.x * body.orient[6] + corner.y * body.orient[7] + corner.z * body.orient[8] + body.pos.z >= floor)
                continue;
            matUntransform(&corner, (Matrix33 *)&body.orient, &corner);
            corner += body.pos;
            if (f234) {
                f234--;
                continue;
            }
            if (corner.z < floor) {
                Point3 up(0.0f, 0.0f, 1.0f);
                Point3 vel;
                down = 1;
                bodyGetVelocity((_body *)&body, &corner, &vel);
                float rise = vel.z;
                if (rise < -1.0f && !f239) {
                    char sound[64];
                    int known = 1;
                    if (glows) {
                        if (contents.entry->category == 0) {
                            if (contents.flags & 0x800000)
                                strcpy(sound, "inv_drop_mdwp_wd.anm");
                            else if (contents.flags & 0x40000)
                                strcpy(sound, "inv_drop_mdwp_mtl.anm");
                            else
                                known = 0;
                        } else if (contents.entry->armorKind == 3) {
                            if (contents.flags & 0x800000)
                                strcpy(sound, "inv_drop_sm_shield.anm");
                            else if (contents.flags & 0x40000)
                                strcpy(sound, "inv_drop_sm_shield.anm");
                            else
                                known = 0;
                        } else {
                            if (contents.flags & 0x800000)
                                strcpy(sound, "inv_drop_mdwp_wd.anm");
                            else if (contents.flags & 0x200000)
                                strcpy(sound, "inv_drop_chain.anm");
                            else if (contents.flags & 0x40000)
                                strcpy(sound, "inv_drop_mwdp_mtl.anm");
                            else if (contents.flags & 0x100000)
                                strcpy(sound, "inv_drop_leather.anm");
                            else if (contents.flags & 0x80000)
                                strcpy(sound, "inv_drop_cloth.anm");
                            else if (contents.flags & 0x1000000)
                                strcpy(sound, "inv_drop_potion.anm");
                            else if (contents.flags & 0x4000000)
                                strcpy(sound, "inv_drop_jewelry.anm");
                            else if (contents.flags & 0x2000000)
                                strcpy(sound, "inv_drop_jewelry.anm");
                            else if (contents.flags & 0x10000000)
                                strcpy(sound, "inv_drop_jewelry.anm");
                            else
                                known = 0;
                        }
                    } else {
                        if (f140 & 8)
                            strcpy(sound, "inv_drop_mdwp_wd.anm");
                        else if (f140 & 0x10)
                            strcpy(sound, "inv_drop_mdwp_mtl.anm");
                        else
                            known = 0;
                    }
                    if (known)
                        soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", sound), this, 1.0f);
                }
                if (rise < 0.0f) {
                    bodyApplyImpulse((_body *)&body, corner, up, f23C);
                    f230 = 1;
                }
                float depth = floor - corner.z;
                if (depth > 1.0f)
                    depth = 1.0f;
                float lift = depth * 0.006f;
                if (lift > 0.0f) {
                    Point3 push(0.0f, 0.0f, lift);
                    bodyAddForce((_body *)&body, &corner, &push, &force, &torque);
                }
            }
        }
    }
    if (f140 & 0x20) {
        float limit = 0.05f;
        if (body.angMom.x * body.invInertia[0] > limit)
            body.angMom.x = limit / body.invInertia[0];
        if (body.angMom.x * body.invInertia[0] < -limit)
            body.angMom.x = -limit / body.invInertia[0];
        if (body.angMom.y * body.invInertia[1] > limit)
            body.angMom.y = limit / body.invInertia[1];
        if (body.angMom.y * body.invInertia[1] < -limit)
            body.angMom.y = -limit / body.invInertia[1];
        if (body.angMom.z * body.invInertia[2] > limit)
            body.angMom.z = limit / body.invInertia[2];
        if (body.angMom.z * body.invInertia[2] < -limit)
            body.angMom.z = -limit / body.invInertia[2];
    }
    bodyApplyForce((_body *)&body, force, torque, 1.0f);
    if (down) {
        body.vel.x *= 0.95f;
        body.vel.y *= 0.95f;
    }
    body.angMom.x *= 0.95f;
    body.angMom.y *= 0.95f;
    body.angMom.z *= 0.95f;
    pos = body.pos;
    Point3 way(body.vel.x * body.invMass, body.vel.y * body.invMass, 0.0f);
    body.pos.z += body.vel.z * body.invMass;
    float ground = worldFindStandHeight(world, pos, radius);
    f228 = ground;
    if (pos.z - 0.01f <= ground)
        pos.z = ground;
    if (way.x * way.x + way.y * way.y > 0.001f) {
        Point3 normal;
        float part = worldClipMotion(world, pos, way, radius, 1, &normal);
        way *= part;
        pos += way;
        objectUpdateInGrid(this);
        if (part < 1.0f) {
            float into = 0.001f - (normal.x * body.vel.x + normal.y * body.vel.y);
            if (into > 0.0f) {
                body.vel.x += normal.x * into * 1.5f;
                body.vel.y += normal.y * into * 1.5f;
            }
        }
        if (f23A) {
            Point3 vel;
            bodyGetVelocity((_body *)&body, &pos, &vel);
            fxFlyingFire(&body.pos, &vel, (unsigned char)c28 * 0.8f, 1.0f, false);
        }
    }
    body.pos.x = pos.x;
    body.pos.y = pos.y;
    objectUpdateInGrid(this);
    if (f23A == 1 && fabsf(pos.z - ground) < 12.0f && fabsf(body.angMom.x) < 0.8f && fabsf(body.angMom.y) < 0.8f && fabsf(body.angMom.z) < 0.8f
        && fabsf(body.vel.x) < 0.8f && fabsf(body.vel.y) < 0.8f && fabsf(body.vel.z) < 0.8f) {
        f23A = 2;
        new (blockAlloc(sizeof(StaticFire))) StaticFire(pos, 240.0f, (unsigned)roll(this) % 40 * 60 + 480, 0.5f);
    }
    if (f10E < -220 || (f10E-- <= 0 && fabsf(body.angMom.x) < 0.2f && fabsf(body.angMom.y) < 0.2f && fabsf(body.angMom.z) < 0.2f
        && fabsf(body.vel.x) < 0.2f && fabsf(body.vel.y) < 0.2f && fabsf(body.vel.z) < 0.2f)) {
        for (int i = 0; i < 3; i++) {
            for (int k = 0; k < 3; k++)
                f110.m[i * 3 + k] = body.orient[k * 3 + i];
        }
        f110.m[9] = body.pos.x;
        f110.m[10] = body.pos.y;
        f110.m[11] = body.pos.z;
        matScale(&f110, scale);
        matTrans(&f110, -fF0.x, -fF0.y, -fF0.z);
        if (glows)
            new (blockAlloc(sizeof(ItemProp))) ItemProp(pos, &contents, &f110);
        else if (f54[0])
            new (blockAlloc(sizeof(Prop))) Prop(pos, f54, f64, fA4, fE8, f140, &f110);
        else
            new (blockAlloc(sizeof(Prop))) Prop(pos, f4C, f50, fE8, f140, &f110);
        objectAddToDeleteList(this);
    }
}
