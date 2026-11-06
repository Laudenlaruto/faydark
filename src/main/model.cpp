// main/modelDrawHalo (model drawing and queries)
#include "model.h"
#include "item.h"
#include "light.h"          // Packet
#include "math3d.h"
#include "animationstate.h"

extern int modelOption;             // bits asked for the next model drawn: 1 no z write, 2 position dither, 4 scissor, ...
extern int scx1;                    // scissor rectangle for the next model
extern int scy1;
extern int scx2;
extern int scy2;
extern Point3 attachmentLightPos;   // where an attachment is lit from (modelOption 0x40)
extern HaloDef defaultHalos[];
extern HaloDef *halos;
extern int nmHalos;
extern char modelDrawFade;
extern float modelShadowScale;
extern float shadowBrightness;
extern float globalShadowBrightness;

// Lights the next attachment as if it stood at `at`.
void modelSetRelightAttachment(Point3 at)
{
    modelOption |= 0x40;
    attachmentLightPos = at;
}

#ifdef NONMATCHING
// 14/20 aligned, same size: retail clamps x2 and y2 in place (movz a2,t0,t2 / movz a3,v0,t1); ours keeps the clamped x2 in
// another register (movn v0,a2,t2) and orders the clamps differently. Ternaries per global are worse (7/20).
// Clips the next model to the rectangle (x in half pixels, 1280 x 448 at most).
void modelSetScissor(int x1, int y1, int x2, int y2)
{
    x1 *= 2;
    x2 *= 2;
    modelOption |= 0x4;
    if (x1 < 0)
        x1 = 0;
    if (y1 < 0)
        y1 = 0;
    if (x2 > 0x4FF)
        x2 = 0x4FF;
    if (y2 > 0x1BF)
        y2 = 0x1BF;
    scx1 = x1;
    scy1 = y1;
    scx2 = x2;
    scy2 = y2;
}
#endif

// Puts the per-model drawing options back to their defaults.
void modelResetOptionalParams(void)
{
    halos = defaultHalos;
    modelShadowScale = 1.0f;
    shadowBrightness = globalShadowBrightness;
    modelDrawFade = 0;
    nmHalos = 0;
    modelOption = 0;
}

// The chunks of the model shown with the chunk sets in `sets` (bit n = set n) turned on or off.
long long modelGetActiveChunks(_modelHeader *m, int sets)
{
    long long chunks = ~m->chunks;
    if ((m->flags & 2) && sets) {
        ModelChunkSet *set = (ModelChunkSet *)((char *)m + m->setsAt * 16);
        unsigned bits = sets;
        do {
            if (bits & 1) {
                chunks |= set->show;
                chunks &= ~set->hide;
            }
            bits >>= 1;
            set++;
        } while (bits);
    }
    return chunks;
}

#ifdef NONMATCHING
// 13/20 aligned, same size: retail reads show through a copy of the set pointer (move v0,a2) and hide through the
// original (ld 8(a2)); ours uses one register and numbers the temporaries differently.
// Whether chunk set `n` changes anything at all.
int modelGetChangePresence(_modelHeader *m, int n)
{
    if (m->flags & 2) {
        char *sets = (char *)m + m->setsAt * 16;
        ModelChunkSet *set = (ModelChunkSet *)(sets + n * 16);
        int present = 0;
        if (set->show || set->hide)
            present = 1;
        return present;
    }
    return 0;
}
#endif

// The box around the parts selected by the bits of `parts`, in model units (an empty selection gives +-100000).
void modelGetBoundingBox(_modelHeader *m, long parts, int *minX, int *minY, int *minZ, int *maxX, int *maxY, int *maxZ)
{
    int x0 = 100000, y0 = 100000, z0 = 100000;
    int x1 = -100000, y1 = -100000, z1 = -100000;
    int n = m->nmParts;
    ModelPart *part = (ModelPart *)((char *)m + 0x28 + m->nmLods * (n * 4 + 4));
    for (int i = n - 1; i >= 0 && parts; i--) {
        int skip = !((int)parts & 1);
        if (!skip) {
            if (part->minX < x0)
                x0 = part->minX;
            if (part->minY < y0)
                y0 = part->minY;
            if (part->minZ < z0)
                z0 = part->minZ;
            if (x1 < part->maxX)
                x1 = part->maxX;
            if (y1 < part->maxY)
                y1 = part->maxY;
            if (z1 < part->maxZ)
                z1 = part->maxZ;
        }
        parts >>= 1;
        part++;
    }
    *minX = x0;
    *minY = y0;
    *minZ = z0;
    *maxX = x1;
    *maxY = y1;
    *maxZ = z1;
}

#ifdef NONMATCHING
// 28/48 aligned, same size: the logic and the loop are retail's (the part test is the same `!(x & 1)` flag as above;
// indexing ranges[i] keeps the counter up like retail), only the register numbering is left: retail multiplies the
// level into a3 in place, moves the packet to t0 early and keeps the 0x30000000 tag bits in a3. modelDrawAttachment
// inlines this function (same loop, `Packet` on its own stack), so it is probably an inline in the original.
// Adds the DMA tags that send the parts of the model (level of detail `lod`) that are not in `hide` to the GS; parts
// that follow each other are sent as one block.
void modelDrawCharacter(Packet *p, _modelHeader *m, long hide, int lod)
{
    int last = m->nmLods - 1;
    int n = m->nmParts;
    if (lod < 0)
        lod = 0;
    if (lod > last)
        lod = last;
    hide &= ~(1LL << n);
    int *ranges = (int *)((char *)m->tables + lod * (n * 4 + 4));
    int start = ranges[0];
    for (int i = 0; i <= n; i++) {
        int send = !((int)hide & 1);
        hide >>= 1;
        if (send) {
            int end = ranges[i];
            if (start != end) {
                long long tag = (long long)start << 32 | (end - start) >> 4 | 0x30000000;
                unsigned *q = p->cur;
                p->cur = q + 4;
                *(long long *)q = tag;
                *(long long *)(q + 2) = 0;
                p->tag = q;
            }
            start = ranges[i + 1];
        }
    }
}
#endif

void matIdent(Matrix34 *m);
void matScale(Matrix34 *m, float s);
void animGetBoneMatrix(AnimationState *a, int bone, Matrix34 *out);

#ifdef NONMATCHING
// 56/57 aligned, same size: the only difference is the operand order of the first `base + n * 52` (retail adds base
// first: addu v0,s2,v0); the same in modelGetAttachmentPos below (52/53).
// The matrix of attachment point `n`: its orientation carried by the bone of the animation state (none: the model
// as it stands), then scaled.
void modelGetAttachmentMatrix(_modelHeader *m, AnimationState *anim, int n, Matrix34 *out, float scale)
{
    Matrix34 bone;
    ModelAttachment *atts = (ModelAttachment *)((char *)m + m->attachAt * 16);
    if (anim)
        animGetBoneMatrix(anim, atts[n].bone, &bone);
    else
        matIdent(&bone);
    matMul(out, &atts[n].mat, &bone);
    Matrix34 scaling;
    matIdent(&scaling);
    matScale(&scaling, scale);
    matMul(out, out, &scaling);
}

// The position of attachment point `n` (and its direction) in the space of the animation state's bone.
void modelGetAttachmentPos(_modelHeader *m, AnimationState *anim, int n, Point3 *pos, Point3 *dir)
{
    Matrix34 bone;
    ModelAttachment *atts = (ModelAttachment *)((char *)m + m->attachAt * 16);
    if (anim)
        animGetBoneMatrix(anim, atts[n].bone, &bone);
    else
        matIdent(&bone);
    ModelAttachment *att = &atts[n];
    if (pos)
        matTransform(pos, &bone, (Point3 *)&att->mat.m[9]);
    if (dir)
        matTransform34Vec(dir, &bone, (Point3 *)&att->mat.m[3]);
}
#endif

#ifdef NONMATCHING
// 89/90 aligned, same size: only the operand order of the first `base + n * 52` (as in modelGetAttachmentMatrix).
// The matrix of attachment point `n` of a character at `at` facing `heading`: the point's orientation carried by the
// bone, with the scale taken out of the rotation, then placed in the world (scaled by `scale`).
void modelGetCharAttachmentMatrix(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Matrix34 *out,
                                  float scale)
{
    Matrix34 bone;
    ModelAttachment *atts = (ModelAttachment *)((char *)m + m->attachAt * 16);
    if (anim)
        animGetBoneMatrix(anim, atts[n].bone, &bone);
    else
        matIdent(&bone);
    matMul(out, &atts[n].mat, &bone);
    float inv = 1.0f / scale;
    for (int i = 0; i < 3; i++) {
        out->m[i * 3] *= inv;
        out->m[i * 3 + 1] *= inv;
        out->m[i * 3 + 2] *= inv;
    }
    Matrix34 world;
    matMakeTransYawScale(&world, at, heading + 0x4000, scale);
    matMul(out, out, &world);
}
#endif

// For each glow point facing the camera the position is brought to world space (nothing is done with it yet).
void modelProcessGlows(_modelHeader *m, AnimationState *anim, Matrix34 *world)
{
    Matrix34 bone;
    if (m->flags & 0x40) {
        ModelGlow *g = (ModelGlow *)((char *)m + m->glowAt * 16);
        matIdent(&bone);
        for (; g->kind != -1; g++) {
            Point3 dir;
            Point3 *pd = &dir;
            pd->x = g->dx * 0.0078125f;
            dir.y = g->dy * 0.0078125f;
            dir.z = g->dz * 0.0078125f;
            if (anim) {
                animGetBoneMatrix(anim, g->bone, &bone);
                matTransform34Vec(&dir, &bone, &dir);
            }
            matTransform34Vec(&dir, world, &dir);
            if (dir.x * worldCameraMatrix.m[2] + dir.y * worldCameraMatrix.m[5] + dir.z * worldCameraMatrix.m[8] < 0.0f)
                continue;
            Point3 pos;
            Point3 *pp = &pos;
            pp->x = g->px * 0.0625f;
            pos.y = g->py * 0.0625f;
            pos.z = g->pz * 0.0625f;
            if (anim)
                matTransform(&pos, &bone, &pos);
            matTransform(&pos, world, &pos);
        }
    }
}

#ifdef NONMATCHING
// 81/116 aligned, same size: retail numbers pos/n/dir as s1/s2/s3 (ours n/pos), plus the operand order of the first
// `base + n * 52` (as in modelGetAttachmentMatrix); the arithmetic is right.
// The position (and direction) of attachment point `n` of a character at `at` facing `heading`, scaled by `scale`.
void modelGetCharAttachmentPos(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Point3 *pos,
                               Point3 *dir, float scale)
{
    Matrix34 bone;
    ModelAttachment *atts = (ModelAttachment *)((char *)m + m->attachAt * 16);
    if (anim)
        animGetBoneMatrix(anim, atts[n].bone, &bone);
    else
        matIdent(&bone);
    ModelAttachment *att = &atts[n];
    if (pos)
        matTransform(pos, &bone, (Point3 *)&att->mat.m[9]);
    if (dir)
        matTransform34Vec(dir, &bone, (Point3 *)&att->mat.m[3]);
    int angle = heading - 0x4000;
    float c = icos(angle);
    float s = isin(angle);
    if (pos) {
        float x = -(pos->x * scale);
        float y = pos->y * scale;
        float z = pos->z * scale;
        pos->x = x * c + y * s + at.x;
        pos->y = x * s - y * c + at.y;
        pos->z = z + at.z;
    }
    if (dir) {
        float x = -dir->x;
        float y = dir->y;
        dir->x = x * c + y * s;
        dir->y = x * s - y * c;
    }
}
#endif

// Turns the table offsets of a freshly loaded model into pointers.
void modelInitModel(void *p)
{
    _modelHeader *m = (_modelHeader *)p;
    int *table = m->tables;
    int n = m->nmParts;
    if (m->nmLods <= 0)
        m->nmLods = 1;
    n++;
    for (int i = 0; i < m->nmLods * n; i++)
        table[i] += (int)m;
}

// The two ends of the weapon's trail; a model without them gets a default pair. Returns whether the model had its own.
int modelGetWeaponTrailPos(_modelHeader *m, Point3 *a, Point3 *b)
{
    if (!m->trailAt) {
        *a = Point3(0.0f, 4.5f, 0.0f);
        *b = Point3(0.0f, 38.0f, 0.0f);
        return 0;
    }
    Point3 *trail = (Point3 *)((char *)m + m->trailAt * 16);
    *a = trail[0];
    *b = *(Point3 *)((char *)trail + 12);
    return 1;
}

// The number of triangles in the parts selected by the bits of `parts` (of the first level of detail, after all the
// others' tables).
int modelGetNmTri(_modelHeader *m, long parts)
{
    int total = 0;
    int n = m->nmParts;
    ModelPart *part = (ModelPart *)((char *)m + 0x28 + m->nmLods * (n * 4 + 4));
    for (int i = n - 1; i >= 0 && parts; i--) {
        int skip = !((int)parts & 1);
        parts >>= 1;
        if (!skip)
            total += part->nmTris;
        part++;
    }
    return total;
}
