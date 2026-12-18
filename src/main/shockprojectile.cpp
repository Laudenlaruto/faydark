// ShockProjectile (main/ShockProjectile).
#include "creature.h"
#include "innoruuk.h"


// A grey flare that fades over its last 300 frames and wobbles with the frame counter.
void ShockProjectile::msg_draw()
{
    float fade = (endFrame - frameNm + 300) * 0.033333332f;
    if (fade > 1.0f)
        fade = 1.0f;
    float wobble = isin(frameNm % 0x8000 * 0x1DD7);
    float size = fade * 15152.0f;
    int a = (int)(size * 0.195006f);
    P_FaceSprite(pos, 0.0f, (float)(int)(size + wobble * (float)a), 0x80, 0x80, 0x80, (int)(fade * 128.0f),
                 haloTexture5, (short)(frameNm << 10), 1);
}

// Whether obj is already one of the targets this bolt has chained to.
int ShockProjectile::alreadyChained(GameObject *obj)
{
    ShockChainLink *node = (ShockChainLink *)list54.first;
    int result = 0;
    if (node) {
        do {
            result = 1;
            if (node->target == obj)
                return result;
            node = node->next;
        } while (node);
    }
    return 0;
}

ShockProjectile::~ShockProjectile() {}

#ifdef NONMATCHING
// NONMATCHING: matches by itself (tools/match.py OK), but declaring buildShockChainList in gameobject.h changes the code of
// Player::msg_hurt (unrelated file), so the declaration and this definition stay out of the build.
#include "list.h"
#include "vec.h"

extern char D_00486108[];       // lump name
extern char D_00477868[];       // sound sequence name
float sqrtf(float x);
struct ShockSkillPad { char pad[0x60]; };
struct ShockSkill : ShockSkillPad {   // the Skill, seen from here: only its vtable slot 0x70 is called
    virtual void s08();
    virtual void s10();
    virtual void s18();
    virtual void s20();
    virtual void s28();
    virtual void s30();
    virtual void s38();
    virtual void s40();
    virtual void s48();
    virtual void s50();
    virtual void s58();
    virtual void s60();
    virtual void s68();
    virtual short chainCount(int index, int rank, ListHead *list);
};
void objectAddToRunList(GameObject *o);

// NONMATCHING: 98/166 aligned, size 0x28c vs 0x2a0: retail keeps a float zero in $f22 for the two zero stores (mine uses
// $zero) and gives the skill and rank the lower saved registers, `this` the one after them.
// Lights up in blue-green, hums, and works out how many targets the skill lets it chain through.
ShockProjectile::ShockProjectile(Point3 at, short heading, GameObject *caster, Skill *skill, int rank) : GameObject(at, 0, 0)
{
    ListHead *chain = &list194;
    list50.first = 0;
    list54.first = 0;
    Light *l = &light;
    l->castsFloorLight = 0;
    Point3 where = at;
    *(Point3 *)&l->x = where;
    l->worldDirZ = 4.109138536e-05f;
    l->intensity = 4.109138536e-05f;
    l->worldRadius = 156.0f;
    l->radius = 156.0f;
    l->colR = 0;
    l->colG = 0xE1;
    l->colB = 0x140;
    l->f10 = -0x20;
    l->worldCol[0] = 0;
    l->worldCol[1] = 0xE1;
    l->worldCol[2] = 0x140;
    l->worldCol[3] = -0x20;
    l->worldDirW = 0.0f;
    l->mode = 0;
    lightAdd(l);
    chain->first = 0;
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486108, D_00477868), caster, 1.0f);
    flags |= 1;
    this->heading = heading;
    endFrame = frameNm;
    this->skill = skill;
    this->rank = rank;
    radius = 12.0f;
    if (caster)
        listOnewayLink(chain,(ListHead *)caster, caster);
    depth0 = 0;
    range = 341.0f;
    float c = icos(this->heading);
    float s = isin(this->heading);
    float inv = 1.0f / sqrtf(c * c + s * s);
    Point3 *d = &dir;
    d->z = 0.0f;
    d->y = s * inv;
    d->x = c * inv;
    d->x *= range * 0.01666666567f;
    d->y *= range * 0.01666666567f;
    maxDepth = ((ShockSkill *)skill)->chainCount(1, rank, chain) + 1;
    objectAddToRunList(this);
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486108, D_00477868), this, 1.0f);
}

// Picks the nearest unchained object of the list at 0x50 within range and links it, then goes on from there until the depth is spent.
void ShockProjectile::buildShockChainList(Point3 *from)
{
    if (depth != maxDepth) {
        ListNode *n = list50.first;
        float best = 99980000.0f;
        GameObject *pick = 0;
        while (n) {
            GameObject *o = (GameObject *)n->object;
            if (o && !(o->flags & 8)) {
                Point3 *p = &o->pos;
                float dx = p->x - from->x;
                float dy = p->y - from->y;
                float d = dx * dx + dy * dy;
                if (d < rangeSq && d < best && !alreadyChained(o)) {
                    best = d;
                    pick = o;
                }
            }
            n = n->next;
        }
        if (pick) {
            listOnewayLink(&list54, (ListHead *)pick, pick);
            if (maxDepth) {
                depth++;
                buildShockChainList(&pick->pos);
                buildShockChainList(from);
            }
        }
    }
}
#endif
