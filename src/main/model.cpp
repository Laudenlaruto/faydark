// main/modelDrawHalo (model drawing and queries)
#define MODEL_DRAWING          // model.h
#define PACKET_BUILDER         // Packet's member functions (light.h)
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
        char *sets = (char *)m + m->setsAt * 16; int present = 0; if (((ModelChunkSet *)(sets + n * 16))->show || ((ModelChunkSet *)(sets + n * 16))->hide) present = 1; return present;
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

// Adds the DMA tags that send the parts of the model (level of detail `lod`) that are not in `hide` to the GS; parts
// that follow each other are sent as one block.
void modelDrawCharacter(Packet *p, _modelHeader *m, long hide, int lod)
{
    if (lod < 0)
        lod = 0;
    if (lod > m->nmLods - 1)
        lod = m->nmLods - 1;
    int n = m->nmParts;
    hide &= ~(1L << n);
    int *ranges = m->tables; ranges += lod * (n + 1);
    int start = ranges[0];
    for (int i = 0; i <= n; i++) {
        int send = !((int)hide & 1);
        hide >>= 1;
        if (send) {
            int end = ranges[i];
            if (start != end) {
                p->ref((void *)start, (end - start) >> 4);
            }
            start = ranges[i + 1];
        }
    }
}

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

void matPostRot(Matrix33 *m, int axis, short angle);
float icos(int a);
float isin(int a);

inline Point3 &operator*=(Point3 &a, float s)
{
    a.x *= s;
    a.y *= s;
    a.z *= s;
    return a;
}

inline Point3 &operator+=(Point3 &a, const Point3 &b)
{
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
    return a;
}

// Turns a point by the angle of `c` and `s`, a model facing the other way than a character.
static inline void turnAbout(Point3 *p, float c, float s)
{
    float x = -p->x;
    float y = p->y;
    p->x = x * c + y * s;
    p->y = x * s - y * c;
}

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
        *pos *= scale;
        turnAbout(pos, c, s);
        *pos += at;
    }
    if (dir)
        turnAbout(dir, c, s);
}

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
_drawRecord *drawAddToList(void *list, int a, _texture *tex, _drawRecord *rec, int b);
void modelDrawHalo(Packet *p, _modelHeader *m, char a, HaloDef *halos, int n);
void modelSetupAttachment(Packet *p, _modelHeader *m, _modelHeader *parent, int a);
void modelSetupCharacter(Packet *p, Matrix44 *view, Point3 *at, _modelHeader *m, char a);
void matMakeCharViewMatrix(Matrix44 *m, float a, float b, float screenZ, float c, float d, float nearZ, float farZ);
void animLoadBoneMatricies(Packet *p, AnimationState *anim);

// Retail expands modelDrawCharacter in all the functions below: the file needs -finline-functions (config/cflags.txt).
// Draws the model `m` as the attachment of `parent`, showing the parts not in `hide` at level of
// detail `lod`; the packet is built at glistp and queued with drawAddToList (a2 is the draw priority, rec the record).
void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec,
                         unsigned long hide, int b, int lod)
{
    Packet pk(glistp);
    if (m) {
        modelSetupAttachment(&pk, m, parent, b);
        if ((m->flags & 0x20) && nmHalos > 0)
            modelDrawHalo(&pk, m, 1, halos, nmHalos);
        modelDrawCharacter(&pk, m, hide, lod);
        pk.endDma();
        void *list = glistp;
        glistp = pk.end();
        drawAddToList(list, a, tex, rec, 0);
    }
}

// The model drawn with a view matrix of its own (no camera): a character view matrix placed by
// `mat`, the model set up with it (and the bones of `anim` when there are some), all its parts at the first level of
// detail.
void modelDrawNoCamera(_modelHeader *m, _texture *tex, int a, Point3 at, Matrix34 *mat, AnimationState *anim)
{
    Matrix44 view;
    Packet pk(glistp);
    matMakeCharViewMatrix(&view, 1.0f, 0.46666664f, worldScrz, 1.0f, 4095.9375f, 18.0f, 1800.0f);
    matMul(&view, mat, &view);
    modelSetupCharacter(&pk, &view, &at, m, 0);
    if (!anim) {
        pk.mscal(0x1400001E);
    } else {
        animLoadBoneMatricies(&pk, anim);
        pk.mscal(0x1400000C);
    }
    modelDrawCharacter(&pk, m, -1, 0);
    pk.endDma();
    void *list = glistp;
    glistp = pk.end();
    drawAddToList(list, a, tex, 0, 0);
}

// Opens a DMA packet holding a GIF block (the model's blend mode and fixed GS settings) and a VU block with the 4x4 `view` matrix.
void modelSetupCharacterWorld(Packet *p, Matrix44 *view, _modelHeader *m)
{
    p->openDma();
    p->alignDirect();
    p->direct(5);
    p->openGif(0, 1);
    p->setReg(GS_TEXFLUSH, 0);
    p->setReg(GS_TEX0, 0);
    p->setReg(GS_ALPHA, m->alpha);
    p->setReg(GS_TEST, 0x507F5);
    p->closeGif();
    p->put(0x04000001);
    p->put(0x6C04C000);
    p->putMatrix(view->m);
    p->put(0x14000016);
    p->put(0x04000001);
    p->put(0x14000034);
    p->put(0x30000000);
    p->put(0);
    p->put(0);
    p->put(0);
    p->put(0);
    p->align();
    p->closeCnt();
}

void lightSetupForCharacter(Packet *p, Point3 at);
extern char modelClippingOn;

// Opens the DMA
// packet of a character: GIF block with the model's register word at 0x18 (or, when `fade` is set, the fade as alpha),
// the glow word at 0x20 for a glowing model (flag 0x10), the 4x4 `view` matrix for the VU, the clipping flag and the
// lights of the character standing at `at`.
void modelSetupCharacter(Packet *p, Matrix44 *view, Point3 *at, _modelHeader *m, char fade)
{
    p->openDma();
    p->alignDirect();
    
    p->direct(5 + ((m->flags & 0x10) >> 4));
    p->openGif(0, 1);
    p->setReg(GS_TEXFLUSH, 0);
    p->setReg(GS_TEX0, 0);
    if (fade)
        p->setReg(GS_ALPHA, ((long)(0x80 - fade) << 32) | 0x64);
    else
        p->setReg(GS_ALPHA, m->alpha);
    if (m->flags & 0x10)
        p->setReg(GS_ALPHA_2, ((long)m->glowAlpha << 32) | 0x64);
    p->setReg(GS_TEST, 0x507F5);
    p->closeGif();
    p->put(0x6C04C000);
    p->putMatrix(view->m);
    p->put(modelClippingOn | 0x04000000);
    p->put(0x14000002);
    lightSetupForCharacter(p, *at);
    p->align();
    p->closeCnt();
}

extern int modelOption;
extern Point3 attachmentLightPos;

// Opens the packet of an
// attachment `m` hung on `parent`: GIF block as for a character, then (when the model has a bone, byte 0x13, or `bone`
// names one) the VU block that places it: the attachment point's 3x4 matrix of the parent, mirrored in x when
// modelOption has 0x80; lit as the character at attachmentLightPos when modelOption has 0x40.
void modelSetupAttachment(Packet *p, _modelHeader *m, _modelHeader *parent, int bone)
{
    p->openDma();
    p->alignDirect();
    
    p->direct(4 + ((m->flags & 0x10) >> 4));
    p->openGif(0, 1);
    p->setReg(GS_TEXFLUSH, 0);
    p->setReg(GS_TEX0, 0);
    p->setReg(GS_ALPHA, m->alpha);
    if (m->flags & 0x10)
        p->setReg(GS_ALPHA_2, ((long)m->glowAlpha << 32) | 0x64);
    p->closeGif();
    if (m->weaponAttach != -1) {
        int part = m->weaponAttach;
        if (bone != -1)
            part = bone;
        ModelAttachment *atts = (ModelAttachment *)((char *)parent + parent->attachAt * 16);
        ModelAttachment *att = &atts[part];
        p->put(0x6001C000);
        p->put(att->bone * 4);
        p->put(0x6C03C001);
        float *s = att->mat.m;
        if (modelOption & 0x80) {
            p->putFloat(-s[0]);
            p->putFloat(s[3]);
            p->putFloat(s[6]);
            p->putFloat(s[9]);
            p->putFloat(-s[1]);
            p->putFloat(s[4]);
            p->putFloat(s[7]);
            p->putFloat(s[10]);
            p->putFloat(-s[2]);
            p->putFloat(s[5]);
            p->putFloat(s[8]);
            p->putFloat(s[11]);
        } else {
            p->putFloat(s[0]);
            p->putFloat(s[3]);
            p->putFloat(s[6]);
            p->putFloat(s[9]);
            p->putFloat(s[1]);
            p->putFloat(s[4]);
            p->putFloat(s[7]);
            p->putFloat(s[10]);
            p->putFloat(s[2]);
            p->putFloat(s[5]);
            p->putFloat(s[8]);
            p->putFloat(s[11]);
        }
        p->put(0x1400001A);
    }
    if (modelOption & 0x40)
        lightSetupForCharacter(p, attachmentLightPos);
    p->align();
    p->closeCnt();
}

// Adds the halo passes of a glowing model (flag 0x20) to the packet: a state packet (GS
// settings for the halo blend, `flag` choosing the alpha test), then for each of the `n` halos (8 bytes each: RGBA
// colour, then the float size) a packet with its colour and size followed by the parts of the model at the first level
// of detail, and a closing state packet that puts the settings back.
struct ModelHalo {
    unsigned char color[4];     // 0x00
    float size;                 // 0x04
};

void modelDrawHalo(Packet *p, _modelHeader *m, char flag, HaloDef *halos, int n)
{
    if (!(m->flags & 0x20))
        return;
    p->openTag();
    p->alignDirect();
    p->openDirect();
    p->openGif(0, 1);
    p->setReg(GS_PRMODECONT, 0);
    p->setReg(GS_PRMODE, 0x48);
    if (flag)
        p->setReg(GS_ALPHA, 0x48);
    else
        p->setReg(GS_ALPHA, 0x44);
    p->setReg(GS_TEST, 0x71001);
    p->closeGif();
    p->closeDirect();
    p->closeCnt();
    for (int i = 0; i < n; i++) {
        p->openTag();
        p->put(0x13000000);
        p->put(0x6002C000);
        p->put(1);
        p->putFloat(((ModelHalo *)halos)[i].size);
        p->put(0x6E01C002);
        p->putByte(((ModelHalo *)halos)[i].color[0]);
        p->putByte(((ModelHalo *)halos)[i].color[1]);
        p->putByte(((ModelHalo *)halos)[i].color[2]);
        p->putByte(((ModelHalo *)halos)[i].color[3]);
        p->put(0x1400002A);
        p->align();
        p->closeCnt();
        modelDrawCharacter(p, m, -1, 0);
    }
    p->openTag();
    p->put(0x13000000);
    p->put(0x6001C000);
    p->put(0);
    p->put(0x1400002A);
    p->alignDirect();
    p->openDirect();
    p->openGif(0, 1);
    p->setReg(GS_PRMODECONT, 1);
    p->setReg(GS_ALPHA, m->alpha);
    p->setReg(GS_TEST, 0x507F5);
    p->closeGif();
    p->closeDirect();
    p->align();
    p->closeCnt();
}

// `other` is not used: retail's frame has its 16 bytes (sp+16..31, right behind the copy of `at`) and nothing touches them. modelDraw has the same hole, and animLoadBoneMatricies.
// The model drawn with the 4x4 matrix `mat` (a scale of `scale` for the effect tables), showing the parts not in
// `hide`; the setup packet is built here, the bones of `anim` are loaded unless a draw record is given.
void modelDrawMatrix(_modelHeader *m, _texture *tex, int a, Point3 at, Matrix44 *mat, float scale, AnimationState *anim,
                     unsigned long hide, _drawRecord *rec)
{
    Packet other;
    Packet pk(glistp);
    pk.openTag();
    pk.put(0x11000000);
    pk.alignDirect();
    pk.direct(5);
    pk.openGif(0, 1);
    pk.setReg(GS_TEXFLUSH, 0);
    pk.setReg(GS_TEX0, 0);
    pk.setReg(GS_ALPHA, m->alpha);
    pk.setReg(GS_TEST, 0x507F5);
    pk.closeGif();
    pk.put(0x6C04C000);
    pk.putMatrix(mat->m);
    pk.put(0x04000000);
    pk.put(0x14000002);
    pk.put(0x6C03C000);
    float *f = (float *)pk.cur;
    pk.skip(48);
    pk.put(0x14000010);
    pk.put(0x6D058000);
    short *s = (short *)pk.cur;
    pk.skip(32);
    pk.putShort(0);
    pk.putShort(0);
    pk.putShort(0);
    pk.putShort(0);
    pk.put(0x14000024);
    s[0] = (short)(scale * 35.0f); s[1] = (short)(scale * 30.0f); s[2] = 0; s[3] = 0;f[0] = -0.156f; f[4] = -1.96f; f[8] = 0.36f; for (int i = 1; i < 4; i++) { s[i * 4] = 0; s[i * 4 + 1] = 0; s[i * 4 + 2] = 0; s[i * 4 + 3] = 0; f[i] = 0; f[4 + i] = 0; f[8 + i] = 0; }
    pk.align();
    pk.closeCnt();
    if (!anim) {
        pk.mscal(0x1400001E);
    } else {
        if (!rec)
            animLoadBoneMatricies(&pk, anim);
        pk.mscal(0x1400000C);
    }
    modelDrawCharacter(&pk, m, hide, 0);
    pk.endDma();
    void *list = glistp;
    glistp = pk.end();
    drawAddToList(list, a, tex, rec, 0);
}

// The model drawn as an effect: its
// matrix `mat` (times the character view matrix, with the translation pushed along the depth row by `scale`), the ambient
// light only, the parts not in `hide`, and a last small GIF packet that restores the state.
void modelDrawEffect(_modelHeader *m, _texture *tex, int a, Matrix34 *mat, float scale, AnimationState *anim,
                     unsigned long hide)
{
    Matrix44 view;
    Packet pk(glistp);
    matMul(&view, mat, (Matrix44 *)worldCharViewMatrix);
    view.m[2] += view.m[3] * scale * 4398046511104.0f;
    view.m[6] += view.m[7] * scale * 4398046511104.0f;
    view.m[10] += view.m[11] * scale * 4398046511104.0f;
    view.m[14] += view.m[15] * scale * 4398046511104.0f;
    pk.openTag();
    pk.put(0x11000000);
    pk.alignDirect();
    pk.direct(6);
    pk.openGif(0, 1);
    pk.setReg(GS_TEXFLUSH, 0);
    pk.setReg(GS_TEX0, 0);
    pk.setReg(GS_ALPHA, m->alpha);
    pk.setReg(GS_TEST, 0x51001);
    pk.setReg(GS_DTHE, 0);
    pk.closeGif();
    pk.put(0x6C04C000);
    pk.putMatrix(view.m);
    pk.put(0x14000002);
    lightSetupAmbientOnly(&pk);
    pk.align();
    pk.closeCnt();
    if (!anim) {
        pk.mscal(0x1400001E);
    } else {
        animLoadBoneMatricies(&pk, anim);
        pk.mscal(0x1400000C);
    }
    modelDrawCharacter(&pk, m, hide, 0);
    pk.openTag();
    pk.alignDirect();
    pk.direct(2);
    pk.openGif(0, 1);
    pk.setReg(GS_DTHE, 1);
    pk.closeGif();
    pk.closeDma();
    void *list = glistp;
    glistp = pk.end();
    drawAddToList(list, a, tex, 0, 0);
}

extern long long zwritesOff;        // the GS register word that turns z writes off
extern long long zwritesOn;
extern int engineScissory1;
extern int engineScissory2;

// `other` is not used: retail's frame has its 16 bytes (sp+16..31), as in modelDrawMatrix.
// The general model drawing: the model at `at` placed by `mat` (times
// the character view matrix), its halos and glow points, then the parts not in `hide` at level of detail `lod`; the
// per-model GS options in modelOption (1 no z writes, 2 position dither, 4 scissor rectangle, 8 and 0x20 alpha
// blending modes, 0x10 a flag word) are set around it.
_drawRecord *modelDraw(_modelHeader *m, _texture *tex, int a, Point3 at, Matrix34 *mat, AnimationState *anim,
                       unsigned long hide, _drawRecord *rec, int lod)
{
    Packet other;
    Matrix44 view;
    Packet pk(glistp);
    matMul(&view, mat, (Matrix44 *)worldCharViewMatrix);
    modelSetupCharacter(&pk, &view, &at, m, modelDrawFade);
    if (modelOption) {
        pk.openTag();
        pk.alignDirect();
        pk.openDirectGif(0, 1);
        if (modelOption & 1) {
            pk.setReg(GS_ZBUF, zwritesOff);
            pk.setReg(GS_ZBUF_2, zwritesOff);
        }
        if (modelOption & 0x28) {
            int atst = 1;
            int afail = 0;
            if (modelOption & 8) {
                atst = 0;
                afail = 2;
            }
            pk.setTest(1, atst, 1, afail, 0, 0, 1, (modelOption & 0x20) ? 1 : 2);
            pk.setTest2(1, atst, 1, afail, 0, 0, 1, (modelOption & 0x20) ? 1 : 2);
        }
        if (modelOption & 2)
            pk.setDither(0, 3, 0, 3, 2, 1, 2, 1, 0, 3, 0, 3, 2, 1, 2, 1);
        if (modelOption & 4) {
            pk.scissor(scx1, scy1, scx2, scy2);
            pk.scissor2(scx1, scy1, scx2, scy2);
        }
        if (modelOption & 0x10) {
            pk.setReg(GS_PRMODECONT, 0);
            pk.setReg(GS_PRMODE, 0x80);
        }
        pk.closeGif();
        pk.closeDirect();
        pk.closeCnt();
    }
    if (!anim) {
        pk.mscal(0x1400001E);
    } else {
        if (!rec)
            animLoadBoneMatricies(&pk, anim);
        pk.mscal(0x1400000C);
    }
    if ((m->flags & 0x20) && nmHalos > 0)
        modelDrawHalo(&pk, m, 1, halos, nmHalos);
    if (m->flags & 0x40)
        modelProcessGlows(m, anim, mat);
    modelDrawCharacter(&pk, m, hide, lod);
    if (modelOption) {
        pk.openTag();
        pk.put(0x11000000);
        pk.alignDirect();
        pk.openDirectGif(0, 1);
        if (modelOption & 1) {
            pk.setReg(GS_ZBUF, zwritesOn);
            pk.setReg(GS_ZBUF_2, zwritesOn);
        }
        if (modelOption & 0x28)
            pk.setReg(GS_TEST_2, 0x50013);
        if (modelOption & 2)
            pk.setDither(5, 7, 5, 7, 1, 3, 1, 3, 5, 7, 5, 7, 1, 3, 1, 3);
        if (modelOption & 4) {
            pk.scissor(0, engineScissory1, 0x4FF, engineScissory2);
            pk.scissor2(0, engineScissory1, 0x4FF, engineScissory2);
        }
        if (modelOption & 0x10)
            pk.setReg(GS_PRMODECONT, 1);
        pk.closeGif();
        pk.closeDirect();
        pk.closeCnt();
    }
    pk.endDma();
    void *list = glistp;
    glistp = pk.end();
    return drawAddToList(list, a, tex, rec, 0);
}

// The shadow points of a model: a 16-byte header with their number, then groups of 45 points, 16 bytes of VIF codes before each.
struct ModelShadowPoint {
    short x, y, z;              // 0x00: position in 1/16 units
    short size;                 // 0x06: its low byte is the bone's number * 4 as well
};

struct ModelShadow {
    int f00;
    int nmPoints;               // 0x04
    int f08, f0C;
};

static inline void setPoint(Point3 &p, float x, float y, float z)
{
    p.x = x;
    p.y = y;
    p.z = z;
}

static inline void matSet(Matrix33 *m, float a, float b, float c, float d, float e, float f, float g, float h, float i)
{
    m->m[0] = a;
    m->m[1] = b;
    m->m[2] = c;
    m->m[3] = d;
    m->m[4] = e;
    m->m[5] = f;
    m->m[6] = g;
    m->m[7] = h;
    m->m[8] = i;
}

// Where shadow point `n` of a character at `at` facing `heading` is, scaled by `scale`, with the pose of `anim`; `size` gets its size and
// `rot` the rotation of its bone.
void modelGetShadowPos(_modelHeader *m, AnimationState *anim, Point3 at, short heading, int n, Point3 *pos, float *size, Matrix33 *rot,
                       float scale)
{
    Point3 p;
    char *q = (char *)m + m->shadowAt * 16;
    int nm = ((ModelShadow *)q)->nmPoints;
    q += sizeof(ModelShadow);
    if (n >= nm) {
        p = Point3(0.0f, 0.0f, 0.0f);
        if (size)
            *size = 0.0f;
        if (rot)
            matIdent(rot);
    } else {
        q += 16;
        q += n * sizeof(ModelShadowPoint);
        q += n / 45 * 16;
        ModelShadowPoint *point = (ModelShadowPoint *)q;
        Matrix34 bone;
        if (anim)
            animGetBoneMatrix(anim, (unsigned char)point->size >> 2, &bone);
        else
            matIdent(&bone);
        p = Point3(point->x * 0.0625f, point->y * 0.0625f, point->z * 0.0625f);
        matTransform(&p, &bone, &p);
        if (size)
            *size = point->size * scale;
        if (rot) {
            matSet(rot, bone.m[0], bone.m[1], bone.m[2], bone.m[3], bone.m[4], bone.m[5], bone.m[6], bone.m[7], bone.m[8]);
            matPostRot(rot, 2, heading - 0x4000);
        }
    }
    int angle = heading - 0x4000;
    float c = icos(angle);
    float s = isin(angle);
    float x = -p.x;
    float y = p.y;
    p.x = x * c + y * s;
    p.y = x * s - y * c;
    p *= scale;
    p += at;
    *pos = p;
}

// The same with a matrix, for a model without bones.
void modelGetShadowPos(_modelHeader *m, Matrix34 *mat, int n, Point3 *pos, float *size)
{
    char *q = (char *)m + m->shadowAt * 16;
    int nm = ((ModelShadow *)q)->nmPoints;
    q += sizeof(ModelShadow);
    if (n >= nm) {
        Point3 zero;
        setPoint(zero, 0.0f, 0.0f, 0.0f);
        matTransform(pos, mat, &zero);
        *size = 0.0f;
    } else {
        q += 16;
        q += n * sizeof(ModelShadowPoint);
        q += n / 45 * 16;
        ModelShadowPoint *point = (ModelShadowPoint *)q;
        Point3 at;
        setPoint(at, point->x * 0.0625f, point->y * 0.0625f, point->z * 0.0625f);
        matTransform(pos, mat, &at);
        *size = point->size;
    }
}
