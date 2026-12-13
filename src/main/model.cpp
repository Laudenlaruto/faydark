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

// Clips the next model to the rectangle (x in half pixels, 1280 x 448 at most). The doubled x2 is its own variable `w`
// (upstream shape); clamping x2 in place gives another register allocation.
void modelSetScissor(int x1, int y1, int x2, int y2)
{
    x1 <<= 1;
    int w = x2 << 1;
    modelOption |= 0x4;
    if (x1 < 0)
        x1 = 0;
    if (y1 < 0)
        y1 = 0;
    if (w > 0x4FF)
        w = 0x4FF;
    if (y2 > 0x1BF)
        y2 = 0x1BF;
    scx1 = x1;
    scy1 = y1;
    scx2 = w;
    scy2 = y2;
}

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

// The matrix of attachment point `n`: its orientation carried by the bone of the animation state (none: the model
// as it stands), then scaled.
void modelGetAttachmentMatrix(_modelHeader *m, AnimationState *anim, int n, Matrix34 *out, float scale)
{
    Matrix34 bone;
    ModelAttachment *atts = (ModelAttachment *)((char *)m + m->attachAt * 16);
    if (anim) {
        int *boneIndex = &atts[n].bone;
        animGetBoneMatrix(anim, *boneIndex, &bone);
    } else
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
    if (anim) {
        int *boneIndex = &atts[n].bone;
        animGetBoneMatrix(anim, *boneIndex, &bone);
    } else
        matIdent(&bone);
    ModelAttachment *att = &atts[n];
    if (pos)
        matTransform(pos, &bone, (Point3 *)&att->mat.m[9]);
    if (dir)
        matTransform34Vec(dir, &bone, (Point3 *)&att->mat.m[3]);
}

// The matrix of attachment point `n` of a character at `at` facing `heading`: the point's orientation carried by the
// bone, with the scale taken out of the rotation, then placed in the world (scaled by `scale`).
void modelGetCharAttachmentMatrix(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Matrix34 *out,
                                  float scale)
{
    Matrix34 bone;
    ModelAttachment *atts = (ModelAttachment *)((char *)m + m->attachAt * 16);
    if (anim) {
        int *boneIndex = &atts[n].bone;
        animGetBoneMatrix(anim, *boneIndex, &bone);
    } else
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
    if (anim) {
        int *boneIndex = &atts[n].bone;
        animGetBoneMatrix(anim, *boneIndex, &bone);
    } else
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

struct _texture;
struct _drawRecord;
extern unsigned *glistp;            // where the next display list packet goes
extern float worldScrz;
extern const float D_0047FFB8;
extern const float D_0047FFBC;
_drawRecord *drawAddToList(void *list, int a, _texture *tex, _drawRecord *rec, int b);
void modelDrawHalo(Packet *p, _modelHeader *m, char a, HaloDef *halos, int n);
void modelSetupAttachment(Packet *p, _modelHeader *m, _modelHeader *parent, int a);
void modelSetupCharacter(Packet *p, Matrix44 *view, Point3 *at, _modelHeader *m, char a);
void matMakeCharViewMatrix(Matrix44 *m, float a, float b, float screenZ, float c, float d, float nearZ, float farZ);
void animLoadBoneMatricies(Packet *p, AnimationState *anim);

// Ends the packet: the last DMA tag becomes the closing one, or a closing tag is added when it is not a plain `cnt`.
static void modelEndPacket(Packet *p)
{
    unsigned long long *last = (unsigned long long *)p->tag;
    if (((*last >> 28) & 7) == 1) {
        *last = (*last & 0x8FFFFFFF) | 0x60000000;
    } else {
        p->tag = 0;
        unsigned long long *q = (unsigned long long *)p->cur;
        q[0] = 0x60000000;
        q[1] = 0;
        p->cur = (unsigned *)(q + 2);
    }
}

#ifdef NONMATCHING
// Draft, 39/117 aligned, 0xEC bytes short: retail inlines the part loop (modelDrawCharacter, still a NONMATCHING draft),
// so the call here is the whole difference in size. Draws the model `m` as the attachment of `parent`, showing the parts not in `hide` at level of
// detail `lod`; the packet is built at glistp and queued with drawAddToList (a2 is the draw priority, rec the record).
void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec,
                         unsigned long hide, int b, int lod)
{
    Packet p;
    p.cur = glistp;
    if (m) {
        modelSetupAttachment(&p, m, parent, b);
        if ((m->flags & 0x20) && nmHalos > 0)
            modelDrawHalo(&p, m, 1, halos, nmHalos);
        modelDrawCharacter(&p, m, hide, lod);
        modelEndPacket(&p);
        unsigned *list = glistp;
        glistp = p.cur;
        drawAddToList(list, a, tex, rec, 0);
    }
}

// Draft, 46/147 aligned, 0xF8 bytes short (the part loop is a call here, inline in retail). The model drawn with a view matrix of its own (no camera): a character view matrix placed by
// `mat`, the model set up with it (and the bones of `anim` when there are some), all its parts at the first level of
// detail.
void modelDrawNoCamera(_modelHeader *m, _texture *tex, int a, Point3 at, Matrix34 *mat, AnimationState *anim)
{
    Packet p;
    p.cur = glistp;
    Matrix44 view;
    matMakeCharViewMatrix(&view, 1.0f, D_0047FFB8, worldScrz, 1.0f, D_0047FFBC, 18.0f, 1800.0f);
    matMul(&view, mat, &view);
    modelSetupCharacter(&p, &view, &at, m, 0);
    unsigned long long word = 0x1400001E;
    if (anim) {
        animLoadBoneMatricies(&p, anim);
        word = 0x1400000C;
    }
    p.tag = p.cur;
    unsigned long long *q = (unsigned long long *)p.cur;
    q[0] = 0x10000000;
    q[1] = word;
    p.cur = (unsigned *)(q + 2);
    modelDrawCharacter(&p, m, 0, 0);
    modelEndPacket(&p);
    unsigned *list = glistp;
    glistp = p.cur;
    drawAddToList(list, a, tex, 0, 0);
}

// Draft, 16/134 aligned, 0x24 bytes short. Opens a DMA packet holding a GIF block (A+D writes: the model's register word
// at 0x18 and fixed GS settings) and a VU block with the 4x4 `view` matrix, both aligned the way the DMA wants them
// (qword boundary after the 12 byte header); p->tag, p->gif and p->cur are set up, and the DMA size is patched into the
// tag word. As for the other packet builders of the display-list units (see _textureDrawColor in cacheclear.cpp),
// retail seems to write the words strictly in source order where this compiler schedules the stores freely; no upstream
// C exists for this function to confirm it.
void modelSetupCharacterWorld(Packet *p, Matrix44 *view, _modelHeader *m)
{
    char *t = (char *)p->cur;
    ((unsigned *)t)[2] = 0x11000000;
    char *a = t + 12;
    p->tag = (unsigned *)t;
    p->cur = (unsigned *)a;
    while (((int)a & 0xF) != 0xC)
        *a++ = 0;
    char *b = a;
    char *gif = b + 4;
    ((float *)b)[0x5C / 4] = view->m[0];
    *(unsigned long long *)(b + 4) = ((unsigned long long)0x10000000 << 32) | 0x8000;
    ((float *)b)[0x60 / 4] = view->m[1];
    *(unsigned long long *)(b + 0xC) = 0xE;
    *(unsigned long long *)(b + 0x1C) = 0x3F;
    ((float *)b)[0x64 / 4] = view->m[2];
    *(unsigned long long *)(b + 0x14) = 0;
    *(unsigned long long *)(b + 0x2C) = 6;
    ((float *)b)[0x68 / 4] = view->m[3];
    *(unsigned long long *)(b + 0x24) = 0;
    ((float *)b)[0x6C / 4] = view->m[4];
    *(unsigned long long *)(b + 0x3C) = 0x42;
    *(unsigned long long *)(b + 0x34) = *(unsigned long long *)((char *)m + 0x18);
    ((float *)b)[0x70 / 4] = view->m[5];
    *(unsigned long long *)(b + 0x4C) = 0x47;
    *(unsigned long long *)(b + 0x44) = 0x507F5;
    ((float *)b)[0x74 / 4] = view->m[6];
    *(unsigned *)b = 0x50000005;
    ((float *)b)[0x78 / 4] = view->m[7];
    *(unsigned *)(b + 0x54) = 0x04000001;
    *(unsigned long long *)(b + 4) |= ((((b + 0x54) - gif) >> 3) - 2) >> 1;
    *(unsigned *)(b + 0x58) = 0x6C04C000;
    p->gif = (unsigned *)gif;
    ((float *)b)[0x7C / 4] = view->m[8];
    *(unsigned *)(b + 0x9C) = 0x14000016;
    *(unsigned *)(b + 0xA0) = 0x04000001;
    ((float *)b)[0x80 / 4] = view->m[9];
    *(unsigned *)(b + 0xA4) = 0x14000034;
    *(unsigned *)(b + 0xA8) = 0x30000000;
    ((float *)b)[0x84 / 4] = view->m[10];
    *(unsigned *)(b + 0xAC) = 0;
    *(unsigned *)(b + 0xB0) = 0;
    ((float *)b)[0x88 / 4] = view->m[11];
    *(unsigned *)(b + 0xB4) = 0;
    *(unsigned *)(b + 0xB8) = 0;
    ((float *)b)[0x8C / 4] = view->m[12];
    char *e = b + 0xBC;
    p->cur = (unsigned *)e;
    ((float *)b)[0x90 / 4] = view->m[13];
    ((float *)b)[0x94 / 4] = view->m[14];
    ((float *)b)[0x98 / 4] = view->m[15];
    while ((int)e & 0xF)
        *e++ = 0;
    unsigned long long *tag = (unsigned long long *)p->tag;
    p->cur = (unsigned *)e;
    *tag = ((((e - (char *)tag) >> 3) - 2) >> 1) | 0x10000000;
}

void lightSetupForCharacter(Packet *p, Point3 at);
extern char modelClippingOn;

// Draft, 51/176 aligned, 0x80 bytes short (the same store-scheduling problem as modelSetupCharacterWorld; retail also
// unrolls the matrix copy as separate loads). Same packet layout as modelSetupCharacterWorld, plus the GS fade/alpha words. Opens the DMA
// packet of a character: GIF block with the model's register word at 0x18 (or, when `fade` is set, the fade as alpha),
// the glow word at 0x20 for a glowing model (flag 0x10), the 4x4 `view` matrix for the VU, the clipping flag and the
// lights of the character standing at `at`.
void modelSetupCharacter(Packet *p, Matrix44 *view, Point3 *at, _modelHeader *m, char fade)
{
    char *t = (char *)p->cur;
    ((unsigned *)t)[2] = 0x11000000;
    char *a = t + 12;
    p->tag = (unsigned *)t;
    p->cur = (unsigned *)a;
    while (((int)a & 0xF) != 0xC)
        *a++ = 0;
    unsigned flags = m->flags;
    *(unsigned *)a = (((flags & 0x10) != 0) + 5) | 0x50000000;
    char *gif = a + 4;
    *(unsigned long long *)(a + 4) = ((unsigned long long)0x10000000 << 32) | 0x8000;
    *(unsigned long long *)(a + 0xC) = 0xE;
    p->gif = (unsigned *)gif;
    *(unsigned long long *)(a + 0x14) = 0;
    *(unsigned long long *)(a + 0x1C) = 0x3F;
    *(unsigned long long *)(a + 0x24) = 0;
    *(unsigned long long *)(a + 0x2C) = 6;
    if (fade) {
        *(unsigned long long *)(a + 0x3C) = 0x42;
        *(unsigned long long *)(a + 0x34) = ((unsigned long long)(0x80 - fade) << 32) | 0x64;
    } else {
        *(unsigned long long *)(a + 0x3C) = 0x42;
        *(unsigned long long *)(a + 0x34) = *(unsigned long long *)((char *)m + 0x18);
    }
    p->cur = (unsigned *)(a + 0x44);
    if (flags & 0x10) {
        char *q = (char *)p->cur;
        *(unsigned long long *)q = ((unsigned long long)*(int *)((char *)m + 0x20) << 32) | 0x64;
        *(unsigned long long *)(q + 8) = 0x43;
        p->cur = (unsigned *)(q + 0x10);
    }
    char *q = (char *)p->cur;
    unsigned *gifTag = p->gif;
    for (int i = 0; i < 16; i++)
        ((float *)(q + 0x14))[i] = view->m[i];
    *(unsigned long long *)(q + 8) = 0x47;
    *(unsigned long long *)q = 0x507F5;
    *(unsigned *)(q + 0x10) = 0x6C04C000;
    *(unsigned long long *)gifTag |= ((((q + 0x10) - (char *)gifTag) >> 3) - 2) >> 1;
    *(unsigned *)(q + 0x54) = modelClippingOn | 0x04000000;
    *(unsigned *)(q + 0x58) = 0x14000002;
    p->cur = (unsigned *)(q + 0x5C);
    lightSetupForCharacter(p, *at);
    char *e = (char *)p->cur;
    while ((int)e & 0xF)
        *e++ = 0;
    unsigned long long *tag = (unsigned long long *)p->tag;
    p->cur = (unsigned *)e;
    *tag = ((((e - (char *)tag) >> 3) - 2) >> 1) | 0x10000000;
}

extern int modelOption;
extern Point3 attachmentLightPos;

// Draft, 63/194 aligned, 0x78 bytes short (store scheduling as in modelSetupCharacterWorld; byte 0x13 of the header is
// taken from pad13 until it has a name). The packet layout of modelSetupCharacter, 4 words shorter. Opens the packet of an
// attachment `m` hung on `parent`: GIF block as for a character, then (when the model has a bone, byte 0x13, or `bone`
// names one) the VU block that places it: the attachment point's 3x4 matrix of the parent, mirrored in x when
// modelOption has 0x80; lit as the character at attachmentLightPos when modelOption has 0x40.
void modelSetupAttachment(Packet *p, _modelHeader *m, _modelHeader *parent, int bone)
{
    char *t = (char *)p->cur;
    ((unsigned *)t)[2] = 0x11000000;
    char *a = t + 12;
    p->tag = (unsigned *)t;
    p->cur = (unsigned *)a;
    while (((int)a & 0xF) != 0xC)
        *a++ = 0;
    char *gif = a + 4;
    *(unsigned long long *)(a + 4) = ((unsigned long long)0x10000000 << 32) | 0x8000;
    *(unsigned long long *)(a + 0xC) = 0xE;
    int glow = m->flags & 0x10;
    *(unsigned long long *)(a + 0x1C) = 0x3F;
    *(unsigned long long *)(a + 0x14) = 0;
    *(unsigned long long *)(a + 0x2C) = 6;
    *(unsigned long long *)(a + 0x24) = 0;
    *(unsigned *)a = ((glow != 0) + 4) | 0x50000000;
    *(unsigned long long *)(a + 0x3C) = 0x42;
    p->gif = (unsigned *)gif;
    *(unsigned long long *)(a + 0x34) = *(unsigned long long *)((char *)m + 0x18);
    p->cur = (unsigned *)(a + 0x44);
    if (glow) {
        *(unsigned long long *)(a + 0x4C) = 0x43;
        p->cur = (unsigned *)(a + 0x54);
        *(unsigned long long *)(a + 0x44) = ((unsigned long long)*(int *)((char *)m + 0x20) << 32) | 0x64;
    }
    unsigned *gifTag = p->gif;
    char *q = (char *)p->cur;
    *(unsigned long long *)gifTag |= ((((q - (char *)gifTag) >> 3) - 2) >> 1);
    int part = m->weaponAttach;
    if (part != -1) {
        *(unsigned *)q = 0x6001C000;
        if (bone != -1)
            part = bone;
        ModelAttachment *att = (ModelAttachment *)((char *)parent + parent->attachAt * 16) + part;
        p->cur = (unsigned *)(q + 0xC);
        *(unsigned *)(q + 8) = 0x6C03C001;
        *(int *)(q + 4) = att->bone * 4;
        float *r = (float *)(q + 0xC);
        float *s = att->mat.m;
        float sign = (modelOption & 0x80) ? -1.0f : 1.0f;
        p->cur = (unsigned *)(q + 0x3C);
        r[0] = s[0] * sign;
        r[1] = s[3];
        r[2] = s[6];
        r[3] = s[9];
        r[4] = s[1] * sign;
        r[5] = s[4];
        r[6] = s[7];
        r[7] = s[10];
        r[8] = s[2] * sign;
        r[9] = s[5];
        r[10] = s[8];
        r[11] = s[11];
        char *w = (char *)p->cur;
        *(unsigned *)w = 0x1400001A;
        p->cur = (unsigned *)(w + 4);
    }
    if (modelOption & 0x40)
        lightSetupForCharacter(p, attachmentLightPos);
    char *e = (char *)p->cur;
    while ((int)e & 0xF)
        *e++ = 0;
    unsigned long long *tag = (unsigned long long *)p->tag;
    p->cur = (unsigned *)e;
    *tag = ((((e - (char *)tag) >> 3) - 2) >> 1) | 0x10000000;
}

// Draft, 20/289 aligned, 0xDC bytes short (retail inlines the part loop, here a modelDrawCharacter call; store
// scheduling as in the other packet builders). Adds the halo passes of a glowing model (flag 0x20) to the packet: a state packet (GS
// settings for the halo blend, `flag` choosing the alpha test), then for each of the `n` halos (8 bytes each: RGBA
// colour, then the float size) a packet with its colour and size followed by the parts of the model at the first level
// of detail, and a closing state packet that puts the settings back.
void modelDrawHalo(Packet *p, _modelHeader *m, char flag, HaloDef *halos, int n)
{
    if (!(m->flags & 0x20))
        return;
    char *t = (char *)p->cur;
    char *a = t + 8;
    p->tag = (unsigned *)t;
    p->cur = (unsigned *)a;
    while (((int)a & 0xF) != 0xC)
        *a++ = 0;
    char *gif = a + 4;
    *(unsigned long long *)(a + 4) = ((unsigned long long)0x10000000 << 32) | 0x8000;
    *(unsigned long long *)(a + 0xC) = 0xE;
    *(unsigned *)a = 0x50000000;
    *(unsigned long long *)(a + 0x1C) = 0x1A;
    *(unsigned long long *)(a + 0x14) = 0;
    p->gif = (unsigned *)gif;
    *(unsigned long long *)(a + 0x2C) = 0x1B;
    p->vif = (unsigned *)a;
    *(unsigned long long *)(a + 0x24) = 0x48;
    if (flag) {
        *(unsigned long long *)(a + 0x3C) = 0x42;
        *(unsigned long long *)(a + 0x34) = 0x48;
    } else {
        *(unsigned long long *)(a + 0x34) = 0x44;
        *(unsigned long long *)(a + 0x3C) = 0x42;
    }
    char *q = a + 0x44;
    p->cur = (unsigned *)q;
    *(unsigned long long *)(q + 8) = 0x47;
    *(unsigned long long *)q = 0x71001;
    q += 0x10;
    *(unsigned long long *)gif |= (((q - gif) >> 3) - 2) >> 1;
    *(unsigned *)a |= (q - a - 4) >> 4;
    *(unsigned long long *)t = ((((q - t) >> 3) - 2) >> 1) | 0x10000000;
    p->cur = (unsigned *)q;
    char *h = (char *)halos;
    for (int i = 0; i < n; i++) {
        char *r = (char *)p->cur;
        p->cur = (unsigned *)(r + 0x1C);
        *(float *)(r + 0x14) = *(float *)(h + 4);
        p->tag = (unsigned *)r;
        *(unsigned *)(r + 8) = 0x13000000;
        *(unsigned *)(r + 0xC) = 0x6002C000;
        *(unsigned *)(r + 0x10) = 1;
        *(unsigned *)(r + 0x18) = 0x6E01C002;
        r[0x1C] = h[0];
        r[0x1D] = h[1];
        r[0x1E] = h[2];
        r[0x1F] = h[3];
        *(unsigned *)(r + 0x20) = 0x1400002A;
        char *e = r + 0x24;
        p->cur = (unsigned *)e;
        while ((int)e & 0xF)
            *e++ = 0;
        p->cur = (unsigned *)e;
        *(unsigned long long *)p->tag = ((((e - (char *)p->tag) >> 3) - 2) >> 1) | 0x10000000;
        modelDrawCharacter(p, m, 0, 0);
        h += 8;
    }
    char *r = (char *)p->cur;
    *(unsigned *)(r + 8) = 0x13000000;
    *(unsigned *)(r + 0xC) = 0x6001C000;
    *(unsigned *)(r + 0x14) = 0x1400002A;
    p->tag = (unsigned *)r;
    *(unsigned *)(r + 0x10) = 0;
    char *b = r + 0x18;
    p->cur = (unsigned *)b;
    while (((int)b & 0xF) != 0xC)
        *b++ = 0;
    gif = b + 4;
    *(unsigned long long *)(b + 4) = ((unsigned long long)0x10000000 << 32) | 0x8000;
    *(unsigned long long *)(b + 0xC) = 0xE;
    *(unsigned long long *)(b + 0x14) = 1;
    *(unsigned long long *)(b + 0x1C) = 0x1A;
    *(unsigned long long *)(b + 0x2C) = 0x42;
    *(unsigned long long *)(b + 0x24) = *(unsigned long long *)((char *)m + 0x18);
    *(unsigned long long *)(b + 0x3C) = 0x47;
    *(unsigned long long *)(b + 0x34) = 0x507F5;
    char *e = b + 0x44;
    *(unsigned long long *)(b + 4) |= (((e - gif) >> 3) - 2) >> 1;
    *(unsigned *)b = ((e - b - 4) >> 4) | 0x50000000;
    p->vif = (unsigned *)b;
    p->gif = (unsigned *)gif;
    p->cur = (unsigned *)e;
    while ((int)e & 0xF)
        *e++ = 0;
    unsigned long long *tag = (unsigned long long *)p->tag;
    p->cur = (unsigned *)e;
    *tag = ((((e - (char *)tag) >> 3) - 2) >> 1) | 0x10000000;
}

extern const float D_0047FFE8;
extern const float D_0047FFEC;
extern const float D_0047FFF0;

// Draft, 25/313 aligned, 0x19C bytes short (retail inlines the part loop; store scheduling as in the other packet
// builders; the three small VU tables are as the m2c output shows them). The model drawn with the 4x4 matrix `mat` (a scale of `scale` for the effect tables), showing the parts not in
// `hide`; the setup packet is built here, the bones of `anim` are loaded unless a draw record is given.
void modelDrawMatrix(_modelHeader *m, _texture *tex, int a, Point3 at, Matrix44 *mat, float scale, AnimationState *anim,
                     unsigned long hide, _drawRecord *rec)
{
    Packet p;
    unsigned *list = glistp;
    p.cur = list;
    p.tag = list;
    ((unsigned *)list)[2] = 0x11000000;
    char *b = (char *)list + 12;
    p.cur = (unsigned *)b;
    while (((int)b & 0xF) != 0xC)
        *b++ = 0;
    char *Q = b + 4;
    p.cur = (unsigned *)Q;
    char *gif = Q;
    *(unsigned long long *)Q = ((unsigned long long)0x10000000 << 32) | 0x8000;
    *(unsigned long long *)(Q + 8) = 0xE;
    *(unsigned long long *)(Q + 0x18) = 0x3F;
    *(unsigned long long *)(Q + 0x10) = 0;
    *(unsigned long long *)(Q + 0x20) = 0;
    *(unsigned long long *)(Q + 0x28) = 6;
    *(unsigned long long *)(Q + 0x38) = 0x42;
    *(unsigned long long *)(Q + 0x30) = *(unsigned long long *)((char *)m + 0x18);
    *(unsigned long long *)(Q + 0x48) = 0x47;
    *(unsigned long long *)(Q + 0x40) = 0x507F5;
    *(unsigned *)b = 0x50000005;
    *(unsigned long long *)gif |= (((Q + 0x50 - gif) >> 3) - 2) >> 1;
    *(unsigned *)(Q + 0x50) = 0x6C04C000;
    for (int i = 0; i < 16; i++)
        ((float *)(Q + 0x54))[i] = mat->m[i];
    *(unsigned *)(Q + 0x94) = 0x04000000;
    *(unsigned *)(Q + 0x98) = 0x14000002;
    *(unsigned *)(Q + 0x9C) = 0x6C03C000;
    *(unsigned *)(Q + 0xD0) = 0x14000010;
    *(unsigned *)(Q + 0xD4) = 0x6D058000;
    *(unsigned *)(Q + 0x100) = 0x14000024;
    p.cur = (unsigned *)(Q + 0x104);
    short *s = (short *)(Q + 0xD8);
    s[0] = (short)(scale * 35.0f);
    s[1] = (short)(scale * 30.0f);
    s[2] = 0;
    s[3] = 0;
    float *f = (float *)(Q + 0xA0);
    f[0] = D_0047FFEC;
    f[4] = D_0047FFE8;
    f[8] = D_0047FFF0;
    for (int i = 0; i < 3; i++) {
        short *e = (short *)(Q + 0xE0) + i * 4;
        e[0] = 0;
        e[1] = 0;
        e[2] = 0;
        e[3] = 0;
        f[1 + i] = 0;
        f[5 + i] = 0;
        f[9 + i] = 0;
    }
    s = (short *)(Q + 0xF8);
    s[0] = 0;
    s[1] = 0;
    s[2] = 0;
    s[3] = 0;
    char *e = (char *)p.cur;
    while ((int)e & 0xF)
        *e++ = 0;
    p.cur = (unsigned *)e;
    *(unsigned long long *)p.tag = ((((e - (char *)p.tag) >> 3) - 2) >> 1) | 0x10000000;
    p.tag = (unsigned *)e;
    unsigned long long word = 0x1400001E;
    if (anim) {
        if (!rec)
            animLoadBoneMatricies(&p, anim);
        p.tag = p.cur;
        word = 0x1400000C;
    } else {
        p.tag = p.cur;
    }
    unsigned long long *q = (unsigned long long *)p.cur;
    q[0] = 0x10000000;
    q[1] = word;
    p.cur = (unsigned *)(q + 2);
    modelDrawCharacter(&p, m, hide, 0);
    modelEndPacket(&p);
    glistp = p.cur;
    drawAddToList(list, a, tex, rec, 0);
}

// Draft, 23/331 aligned, 0x1C0 bytes short (retail inlines the part loop; store scheduling as in the other packet
// builders). The model drawn as an effect: its
// matrix `mat` (times the character view matrix, with the translation pushed along the depth row by `scale`), the ambient
// light only, the parts not in `hide`, and a last small GIF packet that restores the state.
void modelDrawEffect(_modelHeader *m, _texture *tex, int a, Matrix34 *mat, float scale, AnimationState *anim,
                     unsigned long hide)
{
    Packet p;
    unsigned *list = glistp;
    p.cur = list;
    Matrix44 vm;
    matMul(&vm, mat, (Matrix44 *)worldCharViewMatrix);
    p.tag = list;
    vm.m[2] += vm.m[3] * scale * 4.3980465e12f;
    vm.m[6] += vm.m[7] * scale * 4.3980465e12f;
    vm.m[10] += vm.m[11] * scale * 4.3980465e12f;
    vm.m[14] += vm.m[15] * scale * 4.3980465e12f;
    ((unsigned *)list)[2] = 0x11000000;
    char *b = (char *)list + 12;
    p.cur = (unsigned *)b;
    while (((int)b & 0xF) != 0xC)
        *b++ = 0;
    char *Q = b + 4;
    p.cur = (unsigned *)Q;
    char *gif = Q;
    *(unsigned long long *)Q = ((unsigned long long)0x10000000 << 32) | 0x8000;
    *(unsigned long long *)(Q + 8) = 0xE;
    *(unsigned long long *)(Q + 0x18) = 0x3F;
    *(unsigned long long *)(Q + 0x10) = 0;
    *(unsigned long long *)(Q + 0x28) = 6;
    *(unsigned long long *)(Q + 0x20) = 0;
    *(unsigned long long *)(Q + 0x38) = 0x42;
    *(unsigned long long *)(Q + 0x30) = *(unsigned long long *)((char *)m + 0x18);
    *(unsigned long long *)(Q + 0x48) = 0x47;
    *(unsigned long long *)(Q + 0x40) = 0x51001;
    *(unsigned long long *)(Q + 0x58) = 0x45;
    *(unsigned long long *)(Q + 0x50) = 0;
    *(unsigned *)b = 0x50000006;
    *(unsigned long long *)gif |= (((Q + 0x60 - gif) >> 3) - 2) >> 1;
    *(unsigned *)(Q + 0x60) = 0x6C04C000;
    for (int i = 0; i < 16; i++)
        ((float *)(Q + 0x64))[i] = vm.m[i];
    *(unsigned *)(Q + 0xA4) = 0x14000002;
    p.cur = (unsigned *)(Q + 0xA8);
    lightSetupAmbientOnly(&p);
    char *e = (char *)p.cur;
    while ((int)e & 0xF)
        *e++ = 0;
    p.cur = (unsigned *)e;
    *(unsigned long long *)p.tag = ((((e - (char *)p.tag) >> 3) - 2) >> 1) | 0x10000000;
    unsigned long long word = 0x1400001E;
    if (anim) {
        animLoadBoneMatricies(&p, anim);
        word = 0x1400000C;
    }
    p.tag = p.cur;
    unsigned long long *q = (unsigned long long *)p.cur;
    q[0] = 0x10000000;
    q[1] = word;
    p.cur = (unsigned *)(q + 2);
    modelDrawCharacter(&p, m, hide, 0);
    char *t = (char *)p.cur;
    p.tag = (unsigned *)t;
    char *c = t + 8;
    p.cur = (unsigned *)c;
    while (((int)c & 0xF) != 0xC)
        *c++ = 0;
    char *Q2 = c + 4;
    p.cur = (unsigned *)Q2;
    gif = Q2;
    *(unsigned long long *)(Q2 + 8) = 0xE;
    *(unsigned long long *)Q2 = ((unsigned long long)0x10000000 << 32) | 0x8000;
    char *end = Q2 + 0x20;
    p.cur = (unsigned *)end;
    *(unsigned long long *)(Q2 + 0x18) = 0x45;
    *(unsigned long long *)(Q2 + 0x10) = 1;
    *(unsigned long long *)gif |= (((end - gif) >> 3) - 2) >> 1;
    *(unsigned *)c = 0x50000002;
    *(unsigned long long *)t = ((((end - t) >> 3) - 2) >> 1) | 0x10000000;
    modelEndPacket(&p);
    glistp = p.cur;
    drawAddToList(list, a, tex, 0, 0);
}

extern long long zwritesOff;        // the GS register word that turns z writes off
extern long long zwritesOn;
extern int engineScissory1;
extern int engineScissory2;

// Draft, 61/479 aligned, 0x1EC bytes short (retail inlines the part loop; store scheduling as in the other packet
// builders; the packets that set the GS state for modelOption and put it back are the two blocks before and after the
// parts, as read from the m2c output). The general model drawing: the model at `at` placed by `mat` (times
// the character view matrix), its halos and glow points, then the parts not in `hide` at level of detail `lod`; the
// per-model GS options in modelOption (1 no z writes, 2 position dither, 4 scissor rectangle, 8 and 0x20 alpha
// blending modes, 0x10 a flag word) are set around it.
_drawRecord *modelDraw(_modelHeader *m, _texture *tex, int a, Point3 at, Matrix34 *mat, AnimationState *anim,
                       unsigned long hide, _drawRecord *rec, int lod)
{
    Packet p;
    unsigned *list = glistp;
    p.cur = list;
    Matrix44 view;
    matMul(&view, mat, (Matrix44 *)worldCharViewMatrix);
    modelSetupCharacter(&p, &view, &at, m, 0);
    if (modelOption) {
        char *t = (char *)p.cur;
        p.tag = (unsigned *)t;
        char *c = t + 8;
        p.cur = (unsigned *)c;
        while (((int)c & 0xF) != 0xC)
            *c++ = 0;
        char *gif = c + 4;
        p.cur = (unsigned *)gif;
        p.gif = (unsigned *)gif;
        *(unsigned *)c = 0x50000000;
        *(unsigned long long *)(c + 4) = ((unsigned long long)0x10000000 << 32) | 0x8000;
        *(unsigned long long *)(c + 0xC) = 0xE;
        p.vif = (unsigned *)c;
        char *q = gif + 0x10;
        p.cur = (unsigned *)q;
        if (modelOption & 1) {
            *(unsigned long long *)(q + 8) = 0x4E;
            *(long long *)q = zwritesOff;
            *(unsigned long long *)(q + 0x18) = 0x4F;
            *(long long *)(q + 0x10) = zwritesOff;
            q += 0x20;
            p.cur = (unsigned *)q;
        }
        if (modelOption & 0x28) {
            int blend = 1;
            int mode = 0;
            if (modelOption & 8) {
                blend = 0;
                mode = 2;
            }
            unsigned long long v = (blend * 2) | 0x10 | 0x10000;
            v |= (((modelOption & 0x20) ? 1 : 2) << 0x11) | 1 | (mode << 12);
            *(unsigned long long *)(q + 8) = 0x47;
            *(unsigned long long *)q = v;
            *(unsigned long long *)(q + 0x18) = 0x48;
            *(unsigned long long *)(q + 0x10) = v;
            q += 0x20;
            p.cur = (unsigned *)q;
        }
        if (modelOption & 2) {
            *(unsigned long long *)q = 0x1212303012123030ULL;
            *(unsigned long long *)(q + 8) = 0x44;
            q += 0x10;
            p.cur = (unsigned *)q;
        }
        if (modelOption & 4) {
            unsigned long long v = (unsigned)scx1 | ((unsigned long long)scy2 << 0x30) |
                                   ((unsigned long long)scy1 << 0x20) | ((unsigned long long)scx2 << 0x10);
            *(unsigned long long *)(q + 8) = 0x40;
            *(unsigned long long *)q = v;
            *(unsigned long long *)(q + 0x18) = 0x41;
            *(unsigned long long *)(q + 0x10) = v;
            q += 0x20;
            p.cur = (unsigned *)q;
        }
        if (modelOption & 0x10) {
            *(unsigned long long *)(q + 8) = 0x1A;
            *(unsigned long long *)q = 0;
            *(unsigned long long *)(q + 0x18) = 0x1B;
            *(unsigned long long *)(q + 0x10) = 0x80;
            q += 0x20;
            p.cur = (unsigned *)q;
        }
        *(unsigned long long *)gif |= (((q - gif) >> 3) - 2) >> 1;
        *(unsigned *)c |= (q - c - 4) >> 4;
        *(unsigned long long *)t = ((((q - t) >> 3) - 2) >> 1) | 0x10000000;
    }
    unsigned long long word = 0x1400001E;
    if (anim) {
        if (!rec)
            animLoadBoneMatricies(&p, anim);
        word = 0x1400000C;
    }
    p.tag = p.cur;
    unsigned long long *w = (unsigned long long *)p.cur;
    w[0] = 0x10000000;
    w[1] = word;
    p.cur = (unsigned *)(w + 2);
    if (m->flags & 0x20) {
        if (nmHalos > 0)
            modelDrawHalo(&p, m, 1, halos, nmHalos);
    }
    if (m->flags & 0x40)
        modelProcessGlows(m, anim, mat);
    modelDrawCharacter(&p, m, hide, lod);
    if (modelOption) {
        char *t = (char *)p.cur;
        p.tag = (unsigned *)t;
        ((unsigned *)t)[2] = 0x11000000;
        char *c = t + 12;
        p.cur = (unsigned *)c;
        while (((int)c & 0xF) != 0xC)
            *c++ = 0;
        char *gif = c + 4;
        p.cur = (unsigned *)gif;
        *(unsigned *)c = 0x50000000;
        p.gif = (unsigned *)gif;
        *(unsigned long long *)(c + 4) = ((unsigned long long)0x10000000 << 32) | 0x8000;
        *(unsigned long long *)(c + 0xC) = 0xE;
        p.vif = (unsigned *)c;
        char *q = gif + 0x10;
        p.cur = (unsigned *)q;
        if (modelOption & 1) {
            *(unsigned long long *)(q + 8) = 0x4E;
            *(long long *)q = zwritesOn;
            *(unsigned long long *)(q + 0x18) = 0x4F;
            *(long long *)(q + 0x10) = zwritesOn;
            q += 0x20;
            p.cur = (unsigned *)q;
        }
        if (modelOption & 0x28) {
            *(unsigned long long *)q = 0x50013;
            *(unsigned long long *)(q + 8) = 0x48;
            q += 0x10;
            p.cur = (unsigned *)q;
        }
        if (modelOption & 2) {
            *(unsigned long long *)q = 0x3131757531317575ULL;
            *(unsigned long long *)(q + 8) = 0x44;
            q += 0x10;
            p.cur = (unsigned *)q;
        }
        if (modelOption & 4) {
            unsigned long long v = ((unsigned long long)engineScissory2 << 0x30) |
                                   ((unsigned long long)engineScissory1 << 0x20) | 0x04FF0000;
            *(unsigned long long *)(q + 8) = 0x40;
            *(unsigned long long *)q = v;
            *(unsigned long long *)(q + 0x18) = 0x41;
            *(unsigned long long *)(q + 0x10) = v;
            q += 0x20;
            p.cur = (unsigned *)q;
        }
        if (modelOption & 0x10) {
            *(unsigned long long *)q = 1;
            *(unsigned long long *)(q + 8) = 0x1A;
            q += 0x10;
            p.cur = (unsigned *)q;
        }
        *(unsigned long long *)gif |= (((q - gif) >> 3) - 2) >> 1;
        *(unsigned *)c |= (q - c - 4) >> 4;
        *(unsigned long long *)t = ((((q - t) >> 3) - 2) >> 1) | 0x10000000;
    }
    modelEndPacket(&p);
    glistp = p.cur;
    return drawAddToList(list, a, tex, rec, 0);
}
#endif
