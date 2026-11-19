// Unit main/ParticleDef: particle systems, particles, trails and lightning.
#include "world.h"
#include "particle.h"
#include "body.h"           // Quat, makeQuaternion

// The task that draws all particles from the camera's point of view.
void drawParticlesTask(void)
{
    P_DrawParticles(&worldCameraMatrix);
}

// Frees every particle system slot; handles restart at 1.
void initParticleSystems(void)
{
    for (int i = 0; i < 16; i++)
        PS[i].id = 0;
    psSequenceNm = 1;
}

// Makes the system with this handle the current one (if it still exists). The handle is tested through `PS[slot]` and the
// slot pointer is taken inside the `if` (as in the trail functions): that gives retail's copy of the handle and its
// branch-likely store.
void P_OpenParticleSystem(int id)
{
    if (id) {
        unsigned char slot = id;
        ParticleSystem *ps;
        if (PS[slot].id == id) {
            ps = &PS[slot];
            currentPS = ps;
        }
    }
}

// Goes back to the global system when the one being closed is the system with this handle.
void P_CloseParticleSystem(int id)
{
    if (id) {
        if (PS[(unsigned char)id].id == id)
            currentPS = &globalSystem;
    }
}

// Takes a free particle system slot and returns its handle (the sequence number above the slot number), or 0 when all 16
// are in use; the new system sits at the origin.
int P_CreateParticleSystem(void)
{
    int i = 0;
    while (i < 16 && PS[i].id != 0)
        i++;
    if (i == 16)
        return 0;
    PS[i].id = (psSequenceNm++ << 8) | i;
    matIdent(&PS[i].matrix);
    PS[i].f134 = 0;
    return PS[i].id;
}

// Moves a particle system.
void P_SetParticleSystemMatrix(int id, Matrix34 *m)
{
    if (id) {
        unsigned char slot = id;
        ParticleSystem *ps;
        if (PS[slot].id == id) {
            ps = &PS[slot];
            ps->matrix = *m;
        }
    }
}

// Tells the global system and every system in use that the frame counter wrapped.
void frameNumWrapped(void)
{
    frameNumWrappedPS(&globalSystem);
    for (int i = 0; i < 16; i++) {
        if (PS[i].id)
            frameNumWrappedPS(&PS[i]);
    }
}

// Advances the particles by one tick (unless they are paused or the game is): the particle clock (which wraps), the
// trails, the global system and every system in use; a system that stays empty for 31 ticks is deleted.
void P_Update(void)
{
    if (particlesPaused)
        return;
    if (!objectDrawEnable)
        return;
    if (gameIsPaused())
        return;
    int ticks = 1;
    do {
        P_FrameNum++;
        if ((short)P_FrameNum == -0x8000) {
            P_FrameNum = 0;
            frameNumWrapped();
        }
        if (!pushLevel)
            updateTrails();
        updatePS(&globalSystem);
        if (!cutMode) {
            for (int i = 0; i < 16; i++) {
                if (PS[i].id) {
                    if (!updatePS(&PS[i])) {
                        if (PS[i].f134++ >= 31)
                            P_DeleteParticleSystem(PS[i].id);
                    } else {
                        PS[i].f134 = 0;
                    }
                }
            }
        }
        ticks--;
    } while (ticks);
}

ParticleDef::ParticleDef()
{
    f04 = -1;
    f08 = 0;
    setParticleDef(this, 0, 0, 0, 0, 0, 0, 0, 0, 1.0f, 1.0f, 0.0f, 3, 1, 1, 0);
}

ParticleDef::ParticleDef(int a, int b, int c, int d, int e, int f, int g, int h, float x, float y, float z, int i, int j,
                         int k, void (*fn)(void *))
{
    f04 = -1;
    f08 = 0;
    setParticleDef(this, a, b, c, d, e, f, g, h, x, y, z, i, j, k, fn);
}

#ifdef NONMATCHING
// 12/66 aligned, 0xf8 vs 0x110: the logic is retail's; retail walks the 4 x 4 lists with one running offset (a2 += 16 in the
// inner loop, reset to row * 64 in the outer one) and the four field addresses as separate invariant bases, and splices
// the blocks with the free-list head kept in a register; the same walk appears three times in P_Clear. Plus the handle-copy
// quirk of the trail functions.
// Frees a particle system: its blocks go back to the free list, its lists are emptied and the slot is released.
void P_DeleteParticleSystem(int id)
{
    if (id) {
        unsigned char slot = id;
        if (PS[slot].id == id) {
            ParticleSystem *ps = &PS[slot];
            ParticleBlock *free = freeBlocks;
            for (int i = 0; i < 4; i++) {
                for (int j = 0; j < 4; j++) {
                    ParticleList *l = &ps->lists[i][j];
                    if (l->first) {
                        ParticleBlock *last = l->last;
                        ParticleBlock *a = l->first;
                        ParticleBlock *b = a;
                        do {
                            a = a->next;
                            b->next = free;
                            free = b;
                            b = a;
                        } while (free != last);
                    }
                }
            }
            freeBlocks = free;
            for (int i = 0; i < 4; i++) {
                for (int j = 0; j < 4; j++) {
                    ParticleList *l = &ps->lists[i][j];
                    l->first = 0;
                    l->last = 0;
                    l->f08 = 1;
                    l->f0C = 0x101;
                }
            }
            ps->id = 0;
        }
    }
}
#endif

// Two emitters are equal when all their settings (the first 0x11 bytes) are.
int ParticleEmitterData::operator==(const ParticleEmitterData &o)
{
    return b0 == o.b0 && b1 == o.b1 && b2 == o.b2 && b3 == o.b3 && b4 == o.b4 && b5 == o.b5 && b6 == o.b6 &&
           b7 == o.b7 && f08 == o.f08 && f0A == o.f0A && f0C == o.f0C && f0E == o.f0E && f0F == o.f0F &&
           f10 == o.f10;
}

// Queues a camera-facing sprite, drawn by drawSingleParticles (1024 at most). The stores are written with the 16-bit
// field last: the scheduler emits the last store of a run first.
void P_FaceSprite(Point3 p, float w, float h, int r, int g, int b, int a, _texture *tex, short s, int t)
{
    if (nmSingle != 0x400) {
        SingleParticle *e = &singleBuffer[nmSingle++];
        e->pos = p;
        e->f10 = w;
        e->f0C = h;
        e->r = r;
        e->g = g;
        e->b = b;
        e->a = a;
        e->tex = tex;
        e->f1E = t;
        e->f1C = s;
    }
}

// Queues a line between two points, drawn by drawLines (128 at most per frame).
void P_Line(Point3 from, Point3 to, unsigned char r0, unsigned char g0, unsigned char b0, unsigned char a0,
            unsigned char r1, unsigned char g1, unsigned char b1, unsigned char a1, float width)
{
    if (nmLines != 128) {
        ParticleLine *l = &lineBuffer[nmLines++];
        l->from = from;
        l->to = to;
        l->fromColor[0] = r0;
        l->fromColor[1] = g0;
        l->fromColor[2] = b0;
        l->fromColor[3] = a0;
        l->toColor[0] = r1;
        l->toColor[1] = g1;
        l->toColor[2] = b1;
        l->toColor[3] = a1;
        l->width = width;
    }
}

#ifdef NONMATCHING
// Takes a free trail slot and starts a trail in it: returns its handle (the sequence number above the slot number), or 0
// when all 64 are in use.
short P_StartTrail(int f406, int width, float seconds, int flags, int r, int g, int b, int a)
{
    int i = 0;
    while (i < 64 && trails[i].id)
        i++;
    if (i == 64)
        return 0;
    Trail *t = &trails[i];
    t->r = r;
    t->g = g;
    t->b = b;
    t->a = a;
    t->lifetime = (int)(seconds * 60.0f);
    t->id = (trailSequenceNm << 8) | i;
    t->width = width >> 2;
    t->f406 = f406;
    t->flags = flags;
    t->head = 0;
    t->tail = 0;
    t->age = 0;
    trailSequenceNm++;
    return t->id;
}
#endif

#ifdef NONMATCHING
// 20/97 aligned, ours 0x13c vs retail's 0x184 (the age/time/lifetime difference is a plain int compare of the shorts, as
// retail's lh/lh/subu/slt; casts to short gave sll/sra pairs). The logic is retail's (two loop copies, one per ring step),
// but retail keeps the ring index in an int (it masks it with `andi 0xff` before indexing, even straight after the lbu),
// the ring pointer and `age` in registers across the loop, tests the flags straight from the lbu (ours adds an andi 0xff for
// `continue`), and enters the loop with the first test peeled.
// Ages the trails and drops the points that outlived the trail's lifetime from the tail of their ring; a trail whose ring
// empties is freed. A frozen trail (flag 1) is left alone.
void updateTrails(void)
{
    for (int n = 0; n < 64; n++) {
        Trail *t = &trails[n];
        if (!t->id)
            continue;
        if (t->flags & 1)
            continue;
        if (!(t->flags & 0x10))
            t->age++;
        unsigned char head = t->head;
        unsigned char i = t->tail;
        if (t->flags & 2) {
            while (i != head && t->age - t->points[i].time >= t->lifetime) {
                i = (i + 2) & 0x7F;
                t->tail = i;
            }
        } else {
            while (i != head && t->age - t->points[i].time >= t->lifetime) {
                i = (i + 1) & 0x7F;
                t->tail = i;
            }
        }
        if (i == head)
            t->id = 0;
    }
}
#endif

// Makes every trail and every lightning bolt free; handles restart at 1.
void initTrails(void)
{
    for (int i = 0; i < 64; i++)
        trails[i].id = 0;
    for (int i = 0; i < 20; i++)
        bolt[i].live = 0;
    trailSequenceNm = 1;
}

// Whether a descriptor slot is free.
int checkCanAllocDescriptor(void)
{
    int i = 0;
    while (i < 32 && descListMark[i] != -1)
        i++;
    return i != 32;
}

// Takes a free descriptor slot for the definition and copies the definition's descriptor part into it; 0 when none is free.
int allocDescriptor(ParticleDef *def)
{
    int i = 0;
    while (i < 32 && descListMark[i] != -1)
        i++;
    if (i == 32)
        return 0;
    descListMark[i] = 1;
    def->f04 = i;
    descList[i] = *(ParticleDesc *)((char *)def + 0x10);
    return 1;
}

extern char block_00700080[];       // the blocks, 0x1000 bytes (256 particles of 16 bytes) each

#ifdef NONMATCHING
// 57/120 aligned, 0x1d0 vs retail's 0x1ec: retail's frame is 0x20 bigger: it stores the address of the next entry
// (entry + 0x10) to sp+0 in the tag branch and to sp+0x10 in the end branch, locals whose address is used somewhere
// we can't see (probably an inlined helper filling a DMA tag struct), and it keeps the loop constants in saved registers.
// Starts the particle code: the circle table, the empty descriptor list, the blocks' DMA tags (every 32nd entry of a block
// starts a packet, alternating 0x240 and 0x80 quadwords; the last one ends it) and the two tasks.
void P_Init(void)
{
    for (int i = 0; i < 64; i++) {
        wigglyTab[i][0] = (int)(isin(i << 10) * 5.0f);
        wigglyTab[i][1] = (int)(icos(i << 10) * 5.0f);
    }
    nmSingle = 0;
    nmLines = 0;
    P_FrameNum = 0;
    for (int i = 31; i >= 0; i--)
        descListMark[i] = -1;
    allocDescriptor(&invisible);
    for (int b = 0; b < 128; b++) {
        int *e = (int *)(block_00700080 + b * 0x1000);
        int toggle = 0;
        for (int n = 0; n < 256; n++, e += 4) {
            if ((n & 0x1F) == 0) {
                int qw = toggle ? 0x80 : 0x240;
                toggle ^= 1;
                e[2] = qw | 0x04000000;
                e[3] = qw | 0x60000000 | 0x013C0000 | 0x0C000000;
                e[0] = 0;
                e[1] = 0;
            } else if ((n & 0x1F) != 0x1F) {
                ((short *)e)[7] = 0;
            } else {
                e[0] = 0x14000018;
                e[1] = 0;
                e[2] = 0;
                e[3] = 0;
            }
        }
    }
    P_Clear();
    initTrails();
    initParticleSystems();
    engineAddTask(P_Update, 0xF, (char *)D_00463E60, 2);
    engineAddTask(drawParticlesTask, 0x41, (char *)D_00463E70, 1);
}
#endif

#ifdef NONMATCHING
// 22/25 aligned, 4 bytes short: handle test through `bolt[slot].id` and the pointer taken inside, as the trail functions;
// retail puts `jr ra; move v0,zero` right after the id test (the `lb` of `live` in a branch-likely delay slot), we put the
// failing returns at the end. Early-return and `return a && b && c` forms were worse (10/25, 13/25).
// Whether the bolt with this handle exists and both its trails are still there.
int P_LightningIsLive(int id)
{
    if (id) {
        unsigned char slot = id;
        Bolt *b;
        if (bolt[slot].id == id) {
            b = &bolt[slot];
            if (b->live) {
                if (b->trailA) {
                    if (b->trailB)
                        return 1;
                }
            }
        }
    }
    return 0;
}
#endif

extern int frameNm;

// Keeps a bolt alive for two more frames between two new end points, in a new alpha (and width unless negative).
void P_MoveLightning(int id, Point3 from, Point3 to, int alpha, int width)
{
    if (id) {
        unsigned char slot = id;
        Bolt *b;
        if (bolt[slot].id == id) {
            b = &bolt[slot];
            if (b->live) {
                if (b->trailA) {
                    if (b->trailB) {
                        b->endFrame = frameNm + 2;
                        b->from = from;
                        b->to = to;
                        b->trailA->a = alpha;
                        b->trailB->a = alpha;
                        if (width >= 0) {
                            b->trailA->width = width >> 2;
                            b->trailB->width = width >> 2;
                        }
                    }
                }
            }
        }
    }
}

extern int linePos;                 // the next point of the fractal line to move
extern unsigned int eRandState;
extern const float D_004800DC;      // how much of the way to a new target a point's velocity covers

extern const float D_004800D8;      // how much of the way to a new target a point's velocity covers when it starts
extern "C" int rand(void);

// Sets up the points of a fractal line (same recursion as moveFractalLine): each takes a random position within `amp` of
// the origin, a velocity towards another random point (the z velocity is measured from the point's y, as in retail), and
// a random timer.
void startFractalLine(Bolt *b, float amp, int depth)
{
    BoltSegment *s = &b->seg[linePos++];
    eRandState = eRandState * 0x19660D + 0x3C6EF35F;
    float rx = (int)(eRandState >> 16) * (1.0f / 65536.0f);
    s->pos.x = (rx + rx - 1.0f) * amp;
    eRandState = eRandState * 0x19660D + 0x3C6EF35F;
    float ry = (int)(eRandState >> 16) * (1.0f / 65536.0f);
    s->pos.y = (ry + ry - 1.0f) * amp;
    eRandState = eRandState * 0x19660D + 0x3C6EF35F;
    float rz = (int)(eRandState >> 16) * (1.0f / 65536.0f);
    s->pos.z = (rz + rz - 1.0f) * amp;
    eRandState = eRandState * 0x19660D + 0x3C6EF35F;
    float vx = (int)(eRandState >> 16) * (1.0f / 65536.0f);
    s->vel.x = ((vx + vx - 1.0f) * amp - s->pos.x) * D_004800D8;
    eRandState = eRandState * 0x19660D + 0x3C6EF35F;
    float vy = (int)(eRandState >> 16) * (1.0f / 65536.0f);
    s->vel.y = ((vy + vy - 1.0f) * amp - s->pos.y) * D_004800D8;
    eRandState = eRandState * 0x19660D + 0x3C6EF35F;
    float vz = (int)(eRandState >> 16) * (1.0f / 65536.0f);
    s->vel.z = ((vz + vz - 1.0f) * amp - s->pos.y) * D_004800D8;
    s->timer = rand() & 7;
    if (depth) {
        float half = amp * 0.5f;
        startFractalLine(b, half, depth - 1);
        startFractalLine(b, half, depth - 1);
    }
}

extern int drawFrameNm;
extern char netTrueStep;

// Starts a lightning bolt between two points: a free bolt slot, two
// trails (colour `color`, packed r, g, b, a) both given the start point, a fractal line `depth` (at most 5) levels deep,
// and a handle (slot plus sequence number). Returns 0 when there is no slot or no trail left.
int P_StartLightning(Point3 from, Point3 to, int width, int depth, float amp, float jitter, unsigned int color)
{
    int i = 0;
    int r = color & 0xFF;
    int g = (color & 0xFF00) >> 8;
    int bl = (color >> 16) & 0xFF;
    int al = color >> 24;
    while (i < 20 && bolt[i].live)
        i++;
    if (i == 20)
        return 0;
    Bolt *b = &bolt[i];
    b->live = 1;
    int ta = P_StartTrail(0, width, 1.0f, 5, r, g, bl, al);
    if (!ta) {
        b->live = 0;
        return 0;
    }
    b->trailA = &trails[(unsigned char)ta];
    P_ExtendTrail(b->trailA->id, from);
    int tb = P_StartTrail(0, width, 1.0f, 5, r, g, bl, al);
    if (!tb) {
        P_DeleteTrail(b->trailA->id);
        b->trailA = 0;
        b->live = 0;
        return 0;
    }
    b->trailB = &trails[(unsigned char)tb];
    P_ExtendTrail(b->trailB->id, from);
    b->from = from;
    b->to = to;
    b->jitter = jitter;
    b->amp = amp;
    int maxDepth = 5;
    if (depth > maxDepth)
        depth = maxDepth;
    b->depth = depth;
    linePos = 0;
    startFractalLine(b, amp, b->depth);
    b->endFrame = frameNm + 10;
    if (netTrueStep)
        b->netStep = 1;
    else
        b->netStep = 0;
    b->id = i | (trailSequenceNm++ << 8);
    return b->id;
}

#ifdef NONMATCHING
// 88/138 aligned, 0x228 vs retail's 0x21c: the calls, the trail choice and the three-random sequence are retail's (one
// store of eRandState). Retail sets `&mid` (s3) up in the prologue and keeps $f8 = 1/65536, $f9 = 1.0, one register lower than
// ours; its schedule of the random offsets interleaves the three differently.
// Draws the fractal line between two points: the middle is the average of the ends, moved by the line's own point and by a
// random offset within `amp` (scaled by the bolt's jitter); it is added to one of the bolt's two trails (alternating by
// frame) and the two halves are drawn the same way `depth` levels down.
void drawFractalLine(Bolt *b, Point3 from, Point3 to, float amp, int depth)
{
    Point3 mid;
    eRandState = eRandState * 0x19660D + 0x3C6EF35F;
    float rx = (int)(eRandState >> 16) * (1.0f / 65536.0f);
    eRandState = eRandState * 0x19660D + 0x3C6EF35F;
    float ry = (int)(eRandState >> 16) * (1.0f / 65536.0f);
    eRandState = eRandState * 0x19660D + 0x3C6EF35F;
    float rz = (int)(eRandState >> 16) * (1.0f / 65536.0f);
    BoltSegment *s = &b->seg[linePos++];
    mid.x = (from.x + to.x) * 0.5f + s->pos.x + (rx + rx - 1.0f) * amp * b->jitter;
    mid.y = (from.y + to.y) * 0.5f + s->pos.y + (ry + ry - 1.0f) * amp * b->jitter;
    mid.z = (from.z + to.z) * 0.5f + s->pos.z + (rz + rz - 1.0f) * amp * b->jitter;
    if (depth)
        drawFractalLine(b, from, mid, amp * 0.5f, depth - 1);
    Trail *t = (drawFrameNm & 1) ? b->trailA : b->trailB;
    P_ExtendTrail(t->id, mid);
    t->age++;
    if (depth)
        drawFractalLine(b, mid, to, amp * 0.5f, depth - 1);
}
#endif

// Moves the points of a fractal line one frame (the line is a binary subdivision, so `depth` levels below this call
// move 2^depth points, `amp` halving at each level): a point advances by its velocity, and when its timer runs out it picks
// a new velocity towards a random point within `amp`, and a new timer.
void moveFractalLine(Bolt *b, float amp, int depth)
{
    BoltSegment *s = &b->seg[linePos++];
    s->pos.x += s->vel.x;
    s->pos.y += s->vel.y;
    s->pos.z += s->vel.z;
    if (s->timer-- <= 0) {
        eRandState = eRandState * 0x19660D + 0x3C6EF35F;
        float rx = (int)(eRandState >> 16) * (1.0f / 65536.0f);
        s->vel.x = ((rx + rx - 1.0f) * amp - s->pos.x) * D_004800DC;
        eRandState = eRandState * 0x19660D + 0x3C6EF35F;
        float ry = (int)(eRandState >> 16) * (1.0f / 65536.0f);
        s->vel.y = ((ry + ry - 1.0f) * amp - s->pos.y) * D_004800DC;
        eRandState = eRandState * 0x19660D + 0x3C6EF35F;
        float rz = (int)(eRandState >> 16) * (1.0f / 65536.0f);
        s->vel.z = ((rz + rz - 1.0f) * amp - s->pos.z) * D_004800DC;
        eRandState = eRandState * 0x19660D + 0x3C6EF35F;
        s->timer = (eRandState >> 21) & 7;
    }
    if (depth) {
        float half = amp * 0.5f;
        moveFractalLine(b, half, depth - 1);
        moveFractalLine(b, half, depth - 1);
    }
}

// Frees the trails of a bolt and marks it dead.
void endLightning(void *p)
{
    Bolt *b = (Bolt *)p;
    if (b) {
        P_DeleteTrail(b->trailA->id);
        P_DeleteTrail(b->trailB->id);
        b->trailA = 0;
        b->trailB = 0;
        b->live = 0;
    }
}

// The trail functions test the handle through the slot pointer `t` and write through `trails[slot]` again: that is what
// gives retail's copy of the handle (`move a2,a0`) and of the slot pointer (`move v0,a3` before the `lh`). With several
// stores the copy is used for the stores here instead (P_SetTrailColor, P_HideTrail, P_ExtendTrail below).
// Sets the width of a trail (it is kept in quarters).
void P_SetTrailWidth(int id, int width)
{
    if (id) {
        unsigned char slot = id;
        Trail *t = &trails[slot];
        if (t->id == id)
            trails[slot].width = width >> 2;
    }
}

// Sets how long a trail lives, in seconds.
void P_SetTrailLifetime(int id, float seconds)
{
    if (id) {
        unsigned char slot = id;
        Trail *t = &trails[slot];
        if (t->id == id)
            trails[slot].lifetime = (int)(seconds * 60.0f);
    }
}

// Sets the color of a trail. (Functions with several stores test the handle through `trails[slot].id` and take the slot
// pointer inside the `if`: that gives retail's copies of the handle and the pointer; the stores are written in the order
// that comes out as retail's, the last one being emitted first.)
void P_SetTrailColor(int id, int r, int g, int b, int a)
{
    if (id) {
        unsigned char slot = id;
        Trail *t;
        if (trails[slot].id == id) {
            t = &trails[slot];
            t->r = r;
            t->g = g;
            t->b = b;
            t->a = a;
        }
    }
}

// Stops showing a trail without freeing it.
void P_HideTrail(int id)
{
    if (id) {
        unsigned char slot = id;
        Trail *t;
        if (trails[slot].id == id) {
            t = &trails[slot];
            t->head = 0;
            t->tail = 0;
            t->age = 0;
        }
    }
}

// Adds a point to a trail unless its ring has no room left (two free slots are kept).
void P_ExtendTrail(int id, Point3 p)
{
    if (id) {
        unsigned char slot = id;
        Trail *t;
        if (trails[slot].id == id) {
            t = &trails[slot];
            if (((t->head + 1) & 0x7F) != t->tail && ((t->head + 2) & 0x7F) != t->tail) {
                t->points[t->head].pos[0] = (int)(p.x + p.x);
                t->points[t->head].pos[1] = (int)(p.y + p.y);
                t->points[t->head].pos[2] = (int)(p.z + p.z);
                t->points[t->head].time = t->age + 1;
                t->head = (t->head + 1) & 0x7F;
            }
        }
    }
}

// With `short pos[3]` in TrailPoint the position stores fold their offsets into the displacement like retail's (separate
// x/y/z fields shared `base + 2/4/6` registers).
// Adds a pair of points to a swoosh trail (flag 2): the first at `a` with the usual time stamp, the second at `b` with the
// width of the swoosh (0..1 scaled to 255) in its time field.
void P_ExtendSwoosh(int id, Point3 a, Point3 b, float width)
{
    if (id) {
        unsigned char slot = id;
        Trail *t;
        if (trails[slot].id == id) {
            t = &trails[slot];
            if (((t->head + 1) & 0x7F) != t->tail && ((t->head + 2) & 0x7F) != t->tail) {
                t->points[t->head].pos[0] = (int)(a.x + a.x);
                t->points[t->head].pos[1] = (int)(a.y + a.y);
                t->points[t->head].pos[2] = (int)(a.z + a.z);
                t->points[t->head].time = t->age + 1;
                t->head = (t->head + 1) & 0x7F;
                t->points[t->head].pos[0] = (int)(b.x + b.x);
                t->points[t->head].pos[1] = (int)(b.y + b.y);
                t->points[t->head].pos[2] = (int)(b.z + b.z);
                t->points[t->head].time = (int)(width * 255.0f);
                t->head = (t->head + 1) & 0x7F;
            }
        }
    }
}

void quatTransform(Point3 *out, Quat *q, Point3 *v);

#ifdef NONMATCHING
// 130/133 aligned, same size: the cap of `steps` is a named local (`int maxSteps = 60`), which keeps the constant in a
// register and compares with `slt` like retail (a literal gave `slti 61`). Left: `t->age++` uses v1 in retail, v0 here.

// Fills a swoosh trail with a sweep: two points `a` and `b` (relative to `center`) are turned about `axis` a little further
// at each of `steps` steps (at least 60), a pair of swoosh points being added at each.
void P_RevolveTrail(int id, Point3 center, Point3 axis, Point3 a, Point3 b, int steps)
{
    if (id) {
        unsigned char slot = id;
        Trail *t;
        if (trails[slot].id == id) {
            t = &trails[slot];
            int maxSteps = 60;
            steps = steps < maxSteps ? steps : maxSteps;
            t->head = 0;
            t->tail = 0;
            Quat q;
            t->age = 0;
            t->lifetime = steps;
            makeQuaternion(&q, 0x10000 / (steps - 2), axis.x, axis.y, axis.z);
            for (int n = 0; n < steps; n++) {
                Point3 p(a.x + center.x, a.y + center.y, a.z + center.z);
                Point3 r(b.x + center.x, b.y + center.y, b.z + center.z);
                P_ExtendSwoosh(id, p, r, 1.0f);
                quatTransform(&a, &q, &a);
                quatTransform(&b, &q, &b);
                t->age++;
            }
        }
    }
}

#endif

#ifdef NONMATCHING
// 84/268 aligned, 0x440 vs retail's 0x418. Retail builds each cross product in a temporary Point3 (sp+0x60, sp+0x80) and copies
// it by value into the basis vector, normalises it in place through a pointer (x) and the frame (y, z), and passes the unit
// vector to the second cross product as a by-value copy; ours folds the temporaries. Fills a trail with a circle of `radius` around `center`, in the plane
// perpendicular to `axis`, in `steps` steps (at most 120): the two in-plane directions come from crossing the axis with the
// x axis (the z axis when the axis is the x axis), the point of each step is center + u cos + v sin.
void P_CircleTrail(int id, Point3 center, Point3 axis, float radius, int steps)
{
    if (id) {
        unsigned char slot = id;
        Trail *t = &trails[slot];
        if (t->id == id) {
            t->head = 0;
            Point3 ref(1.0f, 0.0f, 0.0f);
            if (steps > 120)
                steps = 120;
            t->tail = 0;
            t->age = 0;
            float dx = axis.x - ref.x;
            if (dx * dx + axis.y * axis.y + axis.z * axis.z < 0.001f)
                ref = Point3(0.0f, 0.0f, 1.0f);
            int step = 0xFFFF / steps;
            Point3 u(axis.y * ref.z - axis.z * ref.y, axis.z * ref.x - axis.x * ref.z, axis.x * ref.y - axis.y * ref.x);
            float inv = 1.0f / __builtin_sqrtf(u.x * u.x + u.y * u.y + u.z * u.z);
            u = u * inv;
            Point3 v(u.y * axis.z - u.z * axis.y, u.z * axis.x - u.x * axis.z, u.x * axis.y - u.y * axis.x);
            inv = 1.0f / __builtin_sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
            v = v * inv;
            u = u * radius;
            v = v * radius;
            short angle = 0;
            for (int n = 0; n < steps; n++) {
                Point3 a = center + u * icos(angle);
                Point3 p = a + v * isin(angle);
                P_ExtendTrail(t->id, p);
                angle += step;
                t->age++;
            }
        }
    }
}
#endif

// Frees a trail.
void P_DeleteTrail(int id)
{
    if (id) {
        unsigned char slot = id;
        Trail *t = &trails[slot];
        if (t->id == id)
            trails[slot].id = 0;
    }
}

extern "C" int memcmp(const void *a, const void *b, unsigned int n);
extern int lifeTimes[4];            // the age at which the particles of each list die
extern const char D_00463E80[];     // "particle.cc"
extern const char D_00463E90[];     // "!terminateCallBackIn"
extern const float D_004800D0;
void __assert(const char *file, unsigned int line, const char *expr, int value);

#ifdef NONMATCHING
// 162/165 aligned, same size (0x29c). Left: the assert's last argument (retail reads the $ra register: `move a3,ra`;
// __builtin_return_address(0) reloads the saved copy, the same limit as objectCheck and memAlloc) and the order of two
// scheduled pairs (`mul.s`/`addiu`, `swc1`/`li`). The sprite cell must be written with shifts and a shared `cx`/`cy`
// (multiplications fold into `<< 9`). Fills a particle definition: x, y and z are the size at the start, the
// size at the end and a scale; (a b c d) is the colour at birth and (e f g h) the colour at death; i is the life-time class
// (0..3), j the behaviour (0..3: 2 = size moves from x to y, 3 = the colour is not offset into the float range) and k picks
// the sprite cell in the 16 x 16 texture sheet. A terminate callback is not allowed (assert).
void setParticleDef(ParticleDef *def, int a, int b, int c, int d, int e, int f, int g, int h, float x, float y, float z,
                    int i, int j, int k, void (*fn)(void *))
{
    if (fn)
        __assert(D_00463E80, 0x1F6, D_00463E90, (int)__builtin_return_address(0));
    if (i < 0)
        i = 0;
    if (j < 0)
        j = 0;
    if (i >= 4)
        i = 3;
    if (j >= 4)
        j = 3;
    float zs = z * (1.0f / 256.0f);
    float life = 1.0f / lifeTimes[i];
    x *= 100.0f;
    y *= 100.0f;
    def->kind = ((j * 4 + i) << 4) >> 4;
    def->terminate = fn;
    def->f18 = zs;
    float step;
    if (j == 2) {
        *(float *)&def->u0 = zs;
        step = x * D_004800D0;
    } else {
        step = (y - x) * life;
        int cx = (k & 0xF) << 5;
        int cy = (k >> 4) << 5;
        def->u0 = (cx + 1) << 4;
        def->v0 = (cy + 1) << 4;
        def->u1 = (cx + 0x1F) << 4;
        def->v1 = (cy + 0x1F) << 4;
    }
    def->f1C = step;
    def->self = def;
    def->size = x;
    if (j == 3) {
        def->colorStart[0] = a;
        def->colorStart[1] = b;
        def->colorStart[2] = c;
        def->colorStart[3] = d;
    } else {
        def->colorStart[0] = a + 8388608.0f;
        def->colorStart[1] = b + 8388608.0f;
        def->colorStart[2] = c + 8388608.0f;
        def->colorStart[3] = d + 8388608.0f;
    }
    def->colorStep[0] = (e - a) * life;
    def->colorStep[1] = (f - b) * life;
    def->colorStep[2] = (g - c) * life;
    def->colorStep[3] = (h - d) * life;
}
#endif

// P_UpdateParticleType lives in isolated.cpp (its descriptor block copy ICEs cc1plus depending on the text before it).

extern char blockList[];            // one word per particle block: the link to the next

#ifdef NONMATCHING
// Drops every particle: the descriptors in use are released, the blocks of the global system and of every system in use go
// back to the free list, and the free list is rebuilt as the chain of all 128 blocks.
void P_Clear(void)
{
    if (pushLevel)
        P_Pop();
    for (int i = 1; i < 32; i++) {
        if (descListMark[i] != -1) {
            ParticleDef *d = ((ParticleDef **)descList)[i * 16 + 6];
            d->f04 = -1;
            d->f08 = 0;
            descListMark[i] = -1;
        }
    }
    nmSingle = 0;
    nmLines = 0;
    ParticleBlock *free = freeBlocks;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            ParticleList *l = &globalSystem.lists[i][j];
            if (l->first) {
                ParticleBlock *last = l->last;
                ParticleBlock *a = l->first;
                ParticleBlock *b = a;
                do {
                    a = a->next;
                    b->next = free;
                    free = b;
                    b = a;
                } while (free != last);
            }
        }
    }
    freeBlocks = free;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            ParticleList *l = &globalSystem.lists[i][j];
            l->first = 0;
            l->last = 0;
            l->f08 = 1;
            l->f0C = 0x101;
        }
    }
    free = freeBlocks;
    for (int s = 0; s < 16; s++) {
        if (PS[s].id) {
            for (int i = 0; i < 4; i++) {
                for (int j = 0; j < 4; j++) {
                    ParticleList *l = &PS[s].lists[i][j];
                    if (l->first) {
                        ParticleBlock *last = l->last;
                        ParticleBlock *a = l->first;
                        ParticleBlock *b = a;
                        do {
                            a = a->next;
                            b->next = free;
                            free = b;
                            b = a;
                        } while (free != last);
                    }
                }
            }
            for (int i = 0; i < 4; i++) {
                for (int j = 0; j < 4; j++) {
                    ParticleList *l = &PS[s].lists[i][j];
                    l->first = 0;
                    l->last = 0;
                    l->f08 = 1;
                    l->f0C = 0x101;
                }
            }
        }
    }
    ParticleBlock *blocks = (ParticleBlock *)blockList;
    freeBlocks = blocks;
    for (int i = 0; i < 127; i++)
        blocks[i].next = &blocks[i + 1];
    blocks[127].next = 0;
    initTrails();
    initParticleSystems();
}
#endif

// A particle in a block (16 bytes).
struct Particle {
    short x, y, z;                  // 0x00: where it started
    short time;                     // 0x06: when it was added
    short vx, vy, vz;               // 0x08: its velocity, in 1/256 units
    unsigned short ref;             // 0x0E: its descriptor number in the upper bits, 0 once it is gone
};

#ifdef NONMATCHING
// First draft from the asm: 96/183 aligned, 0x2dc vs retail's 0x2cc (the schedule of the backdating arithmetic and of the
// free-list splice differ; the stores of the two branches are retail's up to their order). Adds a particle of a type to the open system: the list of its kind
// gets a block from the free list when it is empty (list.f0C == 0x101), the particle takes the next slot of the last
// block (slot 31 of each 32 holds the link, so it is skipped), and the type's use count goes up (a type being used for the
// first time takes a descriptor). A positive `life` backdates the particle by that many seconds: its start is moved back
// along its velocity with the type's gravity applied over that time.
void P_AddParticle(ParticleDef *def, Point3 *at, Point3 *vel, float life)
{
    ParticleList *list = &currentPS->lists[0][0] + def->kind;
    if (def->f08 == 0 && !checkCanAllocDescriptor())
        return;
    if (list->f0C == 0x101) {
        ParticleBlock *blk = freeBlocks;
        if (!blk)
            return;
        if (list->last)
            list->last->next = blk;
        list->last = blk;
        freeBlocks = blk->next;
        if (!list->first)
            list->first = blk;
        list->f0C = 1;
    }
    if (def->f08 == 0)
        allocDescriptor(def);
    int slot = list->f0C;
    Particle *p = (Particle *)(block_00700080 + (((char *)list->last - blockList) << 10) + (slot << 4));
    list->f0C = slot + 1;
    if (((slot + 1) & 0x1F) == 0x1F)
        list->f0C = slot + 3;
    def->f08++;
    p->ref = def->f04 << 2;
    Point3 v = *vel;
    if (life > 0.0f) {
        int age = (int)(life * 60.0f);
        float t = age * (1.0f / 16.0f);
        float g = def->f18;
        p->time = P_FrameNum - age;
        Point3 s;
        s.x = at->x - v.x * t;
        s.y = at->y - v.y * t;
        v.z -= age * 32 * g;
        s.z = at->z - v.z * t - g * age * age;
        p->vx = (int)(v.x * 256.0f);
        p->vy = (int)(v.y * 256.0f);
        p->vz = (int)(v.z * 256.0f);
        p->x = (int)s.x;
        p->y = (int)s.y;
        p->z = (int)s.z;
    } else {
        p->z = (int)at->z;
        p->time = P_FrameNum;
        p->x = (int)at->x;
        p->y = (int)at->y;
        p->vx = (int)(v.x * 256.0f);
        p->vy = (int)(v.y * 256.0f);
        p->vz = (int)(v.z * 256.0f);
    }
}
#endif

#ifdef NONMATCHING
// 150/152 aligned, same size (`&ps->lists[i][j]` instead of a walked pointer fixed the list addresses); left: retail forms
// the descriptor table's base as descList + 8 (a loop invariant, then the 0x10 displacement of the definition pointer) where
// ours folds the whole 0x18 into the symbol. Tried: a nested struct (folds the other way round), `.b + 8 + 0x10` (folded
// again), a local `char *dtab = (char *)descList + 8` (hoisted too early: 126/152).
// Kills the particles whose time has come in each list of the system (calling the type's terminate hook and releasing
// the type when its last particle goes); blocks that were emptied go back to the free list. Non-zero while any
// particle is still waiting in a list.
int updatePS(ParticleSystem *ps)
{
    int result = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            ParticleList *l = &ps->lists[i][j];
            ParticleBlock *first = l->first;
            if (!first)
                continue;
            ParticleBlock *n = first;
            ParticleBlock *end = l->last;
            int idx = l->f08;
            int limit = l->f0C;
            char *base = block_00700080 + (((char *)n - blockList) << 10);
            int off = lifeTimes[j];
            while (!(n == end && idx == limit)) {
                Particle *p = (Particle *)(base + idx * 16);
                result = 1;
                if (!(p->time + off < (short)P_FrameNum))
                    break;
                ParticleDef *def = *(ParticleDef **)(descList[(short)p->ref >> 2].b + 0x18);
                if (def->terminate)
                    def->terminate(p);
                p->ref = 0;
                if (--def->f08 == 0) {
                    descListMark[def->f04] = -1;
                    def->f04 = -1;
                }
                idx++;
                if ((idx & 0x1F) == 0x1F) {
                    if (idx == 0xFF && n != end) {
                        ParticleBlock *c = n;
                        n = n->next;
                        idx = 1;
                        c->next = freeBlocks;
                        freeBlocks = c;
                        base = block_00700080 + (((char *)n - blockList) << 10);
                        continue;
                    }
                    idx += 2;
                }
            }
            l->first = n;
            l->f08 = idx;
            if (n == l->last && idx == l->f0C) {
                n->next = freeBlocks;
                l->f08 = 1;
                l->f0C = 0x101;
                freeBlocks = l->first;
                l->first = 0;
                l->last = 0;
            }
        }
    }
    return result;
}
#endif

// Matched by the permuter farm (10 changed lines from the draft).
void frameNumWrappedPS(ParticleSystem * ps) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            ParticleList * l = & ps->lists[i][j];
            ParticleBlock * first = l->first;
            if (!first) continue;
            ParticleBlock * n = first;
            ParticleBlock * end = l->last;
            int idx = l->f08;
            int limit = l->f0C;
            char * base = block_00700080 + (((char *) n - blockList) << 10);
            while (!(n == end && idx == limit)) {
                Particle * p = (Particle *) (base + idx * 16);
                idx++;
                p->time -= 0x8000;
                if ((idx & 0x1F) == 0x1F) {
                    if (!(idx != 0xFF)) {
                        if (!(n != end)) {
                            break;
                        }
                        else if (n != end) {
                            n = n->next;
                            idx = 1;
                            base = block_00700080 - (- ((((char *) n) - blockList) << 10));
                        }
                    }
                    else {
                        idx += 2;
                    }
                }
            }
        }
    }
}

#ifdef NONMATCHING
#include "light.h"      // Packet

typedef unsigned long long u64;

// Draft, 47/257 aligned, 0x344 vs retail's 0x434 (not tuned: GS packet builders do not match without volatile, see
// docs/decompiling.md). Retail keeps `ps` and the two VIF words 0x50000002 / 0x14000022 in stack slots (sp+0, +4, +8), as
// if they were three elements of one local array, and walks the lists with a running pointer. Queues the
// particles of one system for drawing: for each of the 3 kinds a DIRECT packet that sets the GS state (alpha/test, the
// kind decides), then one DMA `ref` tag per run of 0x20-particle slices of each of the 4 lists, then the closing
// padding of the VIF unpack.
void drawPS(Packet &pk, ParticleSystem *ps)
{
    for (int kind = 0; kind < 3; kind++) {
        if (kind == 2) {
            unsigned *tag = pk.cur;
            pk.tag = tag;
            pk.cur = tag + 4;
            tag[2] = 0x14000022;
            tag[3] = 0x11000000;
            *(u64 *)tag = (((char *)pk.cur - (char *)tag) >> 3) - 2 >> 1 | 0x10000000;
        } else {
            unsigned *tag = pk.cur;
            pk.tag = tag;
            tag[2] = 0x11000000;
            unsigned char *p = (unsigned char *)(tag + 3);
            pk.cur = (unsigned *)p;
            while (((int)p & 0xF) != 0xC)
                *p++ = 0;
            u64 *gif = (u64 *)(p + 4);
            gif[0] = (u64)0x10000000 << 32 | 0x8000;
            gif[1] = 0xE;
            ((u64 *)(p + 0x14))[0] = kind ? 0x48 : 0x44;
            ((u64 *)(p + 0x14))[1] = 0x42;
            u64 *end = (u64 *)(p + 0x24);
            gif[0] |= (((char *)end - (char *)gif) >> 3) - 2 >> 1;
            *(u64 *)pk.tag = (((char *)end - (char *)pk.tag) >> 3) - 2 >> 1 | 0x10000000;
            pk.gif = (unsigned *)gif;
            *(unsigned *)p = 0x50000002;
            pk.cur = (unsigned *)end;
        }
        for (int j = 0; j < 4; j++) {
            ParticleList *l = &ps->lists[kind][j];
            if (!l->first)
                continue;
            ParticleBlock *n = l->first;
            ParticleBlock *last = l->last;
            int count = l->f0C;
            unsigned *tag;
            for (;;) {
                int start = (n == l->first ? l->f08 : 0) & ~0x1F;
                int stop = n == last ? ((count + 0x1E) & ~0x1F) - 1 : 0x100;
                tag = pk.cur;
                pk.cur = tag + 4;
                tag[2] = 0;
                tag[3] = 0;
                pk.tag = tag;
                *(u64 *)tag = (u64)(unsigned)(block_00700080 + ((((char *)n - blockList) << 6) + start) * 16) << 32 |
                              (stop - start) | 0x30000000;
                if (n == last)
                    break;
                n = n->next;
            }
            int rest = 0x1F - (count & 0x1F);
            pk.tag = pk.cur;
            pk.cur = tag + 6;
            if (rest < 0x1E) {
                unsigned *w = tag + 6;
                int pad = (0x1E - rest) * 2;
                *w = (((count - 2) >> 5 & 1) ? pad + 0x80 : pad + 0x240) | 0x60000000 | rest << 17 | 0x02000000 | 0x0C000000;
                pk.cur = ++w;
                for (int k = rest * 2; k > 0; k--)
                    *pk.cur++ = 0;
            }
            unsigned *q = pk.cur;
            q[0] = 0x14000017;
            q[1] = 0x11000000;
            unsigned char *e = (unsigned char *)(q + 2);
            pk.cur = (unsigned *)e;
            while ((int)e & 0xF)
                *e++ = 0;
            pk.cur = (unsigned *)e;
            *(u64 *)pk.tag = (((char *)e - (char *)pk.tag) >> 3) - 2 >> 1 | 0x10000000;
        }
    }
}
#endif

// The spline drafts sit at the end of the file: text added before the other drafts changes how they compile (the symbol
// hashing note in docs/decompiling.md), and setParticleDef/P_Clear/updatePS are close to matching.

#ifdef NONMATCHING
// A point times a factor; takes the point by value, as the spline code of retail does (it copies each operand).
static inline Point3 scaled(Point3 v, float s) { return Point3(v.x * s, v.y * s, v.z * s); }

// Draft. Fills a trail with a Catmull-Rom spline through `n` points, `total` steps in all (stepsPer per segment); the
// first segment starts at `startFrac` of its length and the last stops at `endFrac`. The tangent at an end point is zero.
// 327/363 aligned, 8 bytes short of retail's 0x5b4, same frame (720). The by-value `scaled` helper gives retail's operand
// copies (the by-reference operator* of vec.h gave a 0x60 smaller frame), and the tangents written as one expression of
// unnamed temporaries give retail's stack slots (the end tangent adds p[i+2]-p[i+1] first). Left: retail has
// startFrac/endFrac in f23/f24 where we swap them, and `segs` in t3 / `stepsPer` in t2 with &m1 in t1 (ours: t2, t1, t3).
// Declaring m0/m1 at function scope was worse. The permuter cannot parse the Point3(...) constructor calls.
void P_SplineTrail(int id, Point3 *pts, int n, float startFrac, float endFrac, int total)
{
    if (id) {
        unsigned char slot = id;
        Trail *t = &trails[slot];
        if (t->id == id) {
            int segs = n - 1;
            t->head = 0;
            int stepsPer = total / segs;
            t->tail = 0;
            t->age = 0;
            float dt = 1.0f / (float)stepsPer;
            t->lifetime = stepsPer * segs;
            for (int i = 0; i < segs; i++) {
                int first = 0;
                int last = stepsPer;
                Point3 m0;
                if (i > 0) {
                    m0 = ((pts[i] - pts[i - 1]) + (pts[i + 1] - pts[i])) * 0.5f;
                } else {
                    m0 = Point3(0.0f, 0.0f, 0.0f);
                    first = (int)(startFrac * (float)stepsPer);
                }
                Point3 m1;
                if (i < n - 2) {
                    m1 = ((pts[i + 2] - pts[i + 1]) + (pts[i + 1] - pts[i])) * 0.5f;
                } else {
                    m1 = Point3(0.0f, 0.0f, 0.0f);
                    last = (int)(endFrac * (float)stepsPer);
                }
                Point3 p0 = pts[i];
                Point3 p1 = pts[i + 1];
                for (int j = first; j < last; j++) {
                    float s = dt * (float)j;
                    float s2 = s * s;
                    float s3 = s2 * s;
                    Point3 pos = scaled(p0, 2.0f * s3 - 3.0f * s2 + 1.0f) + scaled(p1, -2.0f * s3 + 3.0f * s2) +
                                 scaled(m0, s3 - 2.0f * s2 + s) + scaled(m1, s3 - s2);
                    P_ExtendTrail(t->id, pos);
                    t->age++;
                }
            }
        }
    }
}

// Draft. The point (`pos`) and the tangent (`tangent`, either may be null) of a Catmull-Rom spline through `n` points at
// `t` in [0, 1] along the whole spline: the same Hermite basis as P_SplineTrail, and its derivative for the tangent.
// 416/429 aligned, same size. Left: the clamped `t` lives in f10 in retail (max.s f10,zero,t / min.s f10,one,f10, constants
// first) and in f12 here, which renames f12 to f10 in 13 places; `if` clamps and either ternary form gave the same or worse.
void P_GetSplineTrailPos(Point3 *pts, int n, float t, Point3 *pos, Point3 *tangent)
{
    float c = t < 0.0f ? 0.0f : t;
    c = c > 1.0f ? 1.0f : c;
    float x = c * (float)(n - 1);
    int i = (int)x;
    float s = x - (float)i;
    Point3 m0;
    if (i > 0)
        m0 = ((pts[i] - pts[i - 1]) + (pts[i + 1] - pts[i])) * 0.5f;
    else
        m0 = Point3(0.0f, 0.0f, 0.0f);
    Point3 m1;
    if (i < n - 2)
        m1 = ((pts[i + 2] - pts[i + 1]) + (pts[i + 1] - pts[i])) * 0.5f;
    else
        m1 = Point3(0.0f, 0.0f, 0.0f);
    Point3 p0 = pts[i];
    Point3 p1 = pts[i + 1];
    float s2 = s * s;
    float s3 = s2 * s;
    if (pos)
        *pos = scaled(p0, 2.0f * s3 - 3.0f * s2 + 1.0f) + scaled(p1, -2.0f * s3 + 3.0f * s2) +
               scaled(m0, s3 - 2.0f * s2 + s) + scaled(m1, s3 - s2);
    if (tangent)
        *tangent = scaled(p0, 6.0f * s2 - 6.0f * s) + scaled(p1, -6.0f * s2 + 6.0f * s) +
                   scaled(m0, 3.0f * s2 - 4.0f * s + 1.0f) + scaled(m1, 3.0f * s2 - 2.0f * s);
}
#endif

#ifdef NONMATCHING
extern unsigned long long *glistp;
void drawAddToList(void *list, int slot, _texture *tex, struct _drawRecord *rec, int flags);

// Draft, 55/372 aligned, 0x458 vs retail's 0x5f8 (not tuned: GS packet builder, written with plain stores; retail keeps the
// packet cursor, the two tags and the DMA tag in a stack Packet like drawPS and stores strictly in source order). Queues the lines of lineBuffer as one GS
// packet: a header (alpha/prim state), then for each line that is in front of the camera and inside the view a pair of
// flat-shaded vertices (colour, then xyz packed in 12.4) at each end, widened by the line's width along the camera's z axis
// as seen from the view matrix; then the sizes of the GIF and VIF tags and the DMA tag are patched and the packet is added
// to draw list 3.
void drawLines()
{
    if (nmLines == 0)
        return;
    unsigned *tag = (unsigned *)glistp;
    tag[2] = 0x11000000;
    unsigned char *p = (unsigned char *)(tag + 3);
    while (((int)p & 0xF) != 0xC)
        *p++ = 0;
    unsigned long long *gif = (unsigned long long *)(p + 4);
    gif[0] = (unsigned long long)0x1064C000 << 32 | 0x8000;
    gif[1] = 0xE;
    ((unsigned long long *)(p + 0x14))[0] = 0;
    ((unsigned long long *)(p + 0x14))[1] = 0x3F;
    ((unsigned long long *)(p + 0x24))[0] = 0x71001;
    ((unsigned long long *)(p + 0x24))[1] = 0x47;
    ((unsigned long long *)(p + 0x34))[0] = 0x48;
    ((unsigned long long *)(p + 0x34))[1] = 0x42;
    *(unsigned long long *)p = 0x50000000;
    unsigned long long *w = (unsigned long long *)(p + 0x44);
    for (int n = 0; n < nmLines; n++) {
        ParticleLine *l = &lineBuffer[n];
        Point3 a(l->from.x - worldCameraMatrix.m[2] * l->width, l->from.y - worldCameraMatrix.m[5] * l->width,
                 l->from.z - worldCameraMatrix.m[8] * l->width);
        float wa = matTransform(&a, &worldViewMatrix, &a) + l->width;
        if (wa < 20.0f || wa * 1400.0f < fabsf(a.x) || wa * 1000.0f < fabsf(a.y))
            continue;
        float ia = 1.0f / wa;
        a.x *= ia;
        a.y *= ia;
        a.z *= ia;
        Point3 b(l->to.x - worldCameraMatrix.m[2] * l->width, l->to.y - worldCameraMatrix.m[5] * l->width,
                 l->to.z - worldCameraMatrix.m[8] * l->width);
        float wb = matTransform(&b, &worldViewMatrix, &b) + l->width;
        if (wb < 20.0f || wb * 1400.0f < fabsf(b.x) || wb * 1000.0f < fabsf(b.y))
            continue;
        float ib = 1.0f / wb;
        b.x *= ib;
        b.y *= ib;
        b.z *= ib;
        w[1] = 1;
        ((unsigned *)w)[0] = *(unsigned *)l->fromColor;
        w[3] = 5;
        w[2] = (unsigned long long)(int)(a.y * 16.0f) << 32 | ((int)(a.y * 16.0f) + 0x8000) << 16 |
               ((int)(a.x * 16.0f) + 0x8000);
        w[5] = 1;
        ((unsigned *)(w + 4))[0] = *(unsigned *)l->toColor;
        w[7] = 5;
        w[6] = (unsigned long long)(int)(b.y * 16.0f) << 32 | ((int)(b.y * 16.0f) + 0x8000) << 16 |
               ((int)(b.x * 16.0f) + 0x8000);
        w += 8;
    }
    *gif |= (((char *)w - (char *)gif) >> 3) - 2 >> 1;
    *(unsigned *)p |= ((char *)w - (char *)p - 4) >> 4;
    unsigned char *e = (unsigned char *)w;
    while ((int)e & 0xF)
        *e++ = 0;
    unsigned long long *list = glistp;
    *list = (((char *)e - (char *)list) >> 3) - 2 >> 1 | 0x10000000;
    glistp = (unsigned long long *)e;
    drawAddToList(list, 3, 0, 0, 0);
    nmLines = 0;
}
#endif

#ifdef NONMATCHING
#include "texture.h"
extern int GLISTSIZE;
extern unsigned long long *gstart;

// Draft, 70/494 aligned, 0x6ac vs retail's 0x7e0 (not tuned: GS packet builder, plain stores; retail keeps the packet in a
// stack Packet and stores in source order).
// Draws the single sprites of singleBuffer: `mode` picks the sprites whose flag bit 2 matches; the
// packet takes the sprites of one texture and one flag set (bit 0: rotated, drawn as a quad of four vertices; bit 1: the
// other blend mode) at a time, taking each from the buffer (tex = 0) as it goes, and is added to draw list 3 (4 when mode).
// Each sprite is cut when it is behind the camera (w < 20) or outside the view (|x| > 700 w, |y| > 300 w).
void drawSingleParticles(int mode)
{
    if (nmSingle == 0)
        return;
    if (GLISTSIZE - (glistp - gstart) < 3000) {
        nmSingle = 0;
        return;
    }
    while (nmSingle != 0) {
        int i = 0;
        _texture *tex = 0;
        int key = 0;
        for (; i < nmSingle; i++) {
            SingleParticle *s = &singleBuffer[i];
            if (s->tex && ((s->f1E >> 2) & 1) == mode) {
                tex = s->tex;
                key = s->f1E;
                break;
            }
        }
        if (i == nmSingle)
            return;
        unsigned *t = (unsigned *)glistp;
        t[2] = 0x11000000;
        unsigned char *p = (unsigned char *)(t + 3);
        while (((int)p & 0xF) != 0xC)
            *p++ = 0;
        *(unsigned *)p = 0x50000000;
        unsigned long long *g = (unsigned long long *)(p + 4);
        g[0] = ((unsigned long long)(singleBuffer[i].f1E & 1 ? 0x10AE4000 : 0x10AF4000) << 32) | 0x8000;
        g[1] = 0xE;
        g[2] = 0;
        g[3] = 0x3F;
        g[4] = 0;
        g[5] = 6;
        g[6] = 0x61;
        g[7] = 0x14;
        g[8] = 0x71001;
        g[9] = 0x47;
        g[10] = 0x1212303012123030ull;
        g[11] = 0x44;
        g[12] = singleBuffer[i].f1E & 2 ? 0x48 : 0x44;
        g[13] = 0x42;
        unsigned long long *w = g + 14;
        for (; i < nmSingle; i++) {
            SingleParticle *s = &singleBuffer[i];
            if (s->tex != tex || s->f1E != (short)key)
                continue;
            s->tex = 0;
            if (GLISTSIZE - (w - gstart) < 3000)
                continue;
            Point3 a(s->pos.x - worldCameraMatrix.m[2] * s->f10, s->pos.y - worldCameraMatrix.m[5] * s->f10,
                     s->pos.z - worldCameraMatrix.m[8] * s->f10);
            float wa = matTransform(&a, &worldViewMatrix, &a) + s->f10;
            if (wa < 20.0f || wa * 700.0f < fabsf(a.x) || wa * 300.0f < fabsf(a.y))
                continue;
            float iz = 1.0f / (wa - s->f10);
            float ia = 1.0f / wa;
            ((unsigned *)w)[0] = *(unsigned *)&s->r;
            ((unsigned *)w)[1] = 0;
            w[1] = 1;
            a.x *= ia;
            a.y *= ia;
            a.z *= iz;
            int x = (int)(a.x * 16.0f) + 0x8000;
            int y = (int)(a.y * 16.0f) + 0x8000;
            int z = (int)(a.z * 16.0f);
            int h = (int)(s->f0C * 16.0f * ia);
            w += 2;
            if (s->f1E & 1) {
                int c = (int)(icos(s->f1C) * (float)h);
                int sn = (int)(isin(s->f1C) * (float)h);
                w[1] = 3;
                w[0] = 0x100010;
                w[3] = 0xD;
                w[2] = (unsigned long long)z << 32 | (y - sn) << 16 | (x - c * 2);
                w[5] = 3;
                w[4] = ((tex->height - 1) << 20) | 0x10;
                w[7] = 0xD;
                w[6] = (unsigned long long)z << 32 | (y - c) << 16 | (x + sn * 2);
                w[9] = 3;
                w[8] = ((tex->width - 1) << 4) | 0x100000;
                w[11] = 5;
                w[10] = (unsigned long long)z << 32 | (y + sn) << 16 | (x - sn * 2);
                w[13] = 3;
                w[12] = ((tex->width - 1) << 4) | ((tex->height - 1) << 20);
                w[15] = 5;
                w[14] = (unsigned long long)z << 32 | (y + c) << 16 | (x + c * 2);
                w += 16;
            } else {
                w[1] = 3;
                w[0] = 0x100010;
                w[3] = 5;
                w[2] = (unsigned long long)z << 32 | (y - h) << 16 | (x - h * 2);
                w[5] = 3;
                w[4] = ((tex->width - 1) << 4) | ((tex->height - 1) << 20);
                w[7] = 5;
                w[6] = (unsigned long long)z << 32 | (y + h) << 16 | (x + h * 2);
                w += 8;
            }
        }
        w[0] = 0x3131757531317575ull;
        w[1] = 0x44;
        w += 2;
        *g |= (((char *)w - (char *)g) >> 3) - 2 >> 1;
        *(unsigned *)p |= ((char *)w - (char *)p - 4) >> 4;
        unsigned char *e = (unsigned char *)w;
        while ((int)e & 0xF)
            *e++ = 0;
        unsigned long long *list = glistp;
        *list = (((char *)e - (char *)list) >> 3) - 2 >> 1 | 0x10000000;
        glistp = (unsigned long long *)e;
        drawAddToList(list, mode ? 4 : 3, tex, 0, 0);
    }
}
#endif

