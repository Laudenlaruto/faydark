// Unit main/Line: the "game lines" (polylines placed in the level editor).

struct Point3 {
    float x, y, z;
};

void *blockAlloc(int size);
void blockFree(void *p);
void operator delete(void *p);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

struct Line {
    Line(Point3 at, short heading, char **tags);
    Line(Line *a, Line *b, int skip);
    void initializeMe();
    ~Line();
    struct LinePoint *pt(int i);
    void operator delete(void *p) { blockFree(p); }
    char *name;                        // 0x00
    int count;                         // 0x04: number of points
    int closed;                         // 0x08
    int flags;                          // 0x0C: bit 0 is set for lines that can be collided with
    float length;                      // 0x10: total length
    char *points;                       // 0x14: 0x40 bytes a point
};

extern Line *gameLines[];
extern int gameLineCount;

// Adds `line` to the table.
void gameLineAdd(Line *line)
{
    int *p = &gameLineCount;
    int n = *p;
    int next = n + 1;
    gameLines[n] = line;
    *p = next;
}

// Deletes every line of the table.
void gameLineClear(void)
{
    int i = 0;
    if (gameLineCount > 0) {
        Line **p = gameLines;
        do {
            Line *l = *p++;
            if (l != 0)
                delete l;
            i++;
        } while (i < gameLineCount);
    }
    gameLineCount = 0;
}

// Builds a line from the level's tags and adds it to the table.
void gameLineAdd(Point3 at, short heading, char **tags)
{
    Line **slot = &gameLines[gameLineCount++];
    Line *l = (Line *)blockAlloc(0x18);
    if (l)
        new (l) Line(at, heading, tags);
    *slot = l;
}

// Matched by the permuter farm (10 changed lines from the draft).
void gameLineDelete(Line * line) {
    int i;
    int cnt = gameLineCount;
    for (i = 0; i < cnt; i++) {
        if (gameLines[i] == line) {
            int j;
            int m;
            if (line != 0) {
                delete(line);
            }
            ;
            for (j = i + 1; j < gameLineCount; j++) {
                gameLines[j - 1] = gameLines[j];
            }
            break;
        }
    }
    gameLineCount--;
}

extern "C" int strcasecmp(const char *, const char *);
inline float sqrtf(float x) { return __builtin_sqrtf(x); }

// The index of the line called `name`, -1 for none.
int gameLineGet(char *name)
{
    int i = 0;
    if (gameLineCount > 0) {
        Line **p = gameLines;
        do {
            Line *l = *p++;
            if (strcasecmp(l->name, name) == 0)
                return i;
            i++;
        } while (i < gameLineCount);
    }
    return -1;
}

// The length of line `i`.
float gameLineGetLineLen(int i)
{
    return gameLines[i]->length;
}

// Point `n` (wrapped) of line `i`.
char *gameLineGetVert(int i, int n)
{
    Line *l = gameLines[i];
    return l->points + (n % l->count) * 64;
}

extern "C" void *memset(void *, int, unsigned int);

// Where a critter has got to along a line: 0x38 bytes.
struct gameLinePathState {
    Point3 *start;                      // 0x00
    Point3 dir;                         // 0x04: heading of the segment it is on (x, y used)
    char moved;                         // 0x10
    char placed;                        // 0x11: initPosition has been run
    char pad12[2];
    char *path;                         // 0x14
    char pad18[4];
    int line;                           // 0x1C: index of the line
    int index;                          // 0x20: the point it has got to
    int laps;                           // 0x24
    short yaw;                          // 0x28
    char pad2A[2];
    float progress;                     // 0x2C: how far along the whole line, 0..1
    Point3 *cur;                        // 0x30
    Point3 *next;                       // 0x34
};

// Starts following the line `path` from `start`.
void gameLineInitPathState(gameLinePathState *s, char *path, Point3 *start)
{
    memset(s, 0, 0x38);
    s->start = start;
    s->path = path;
    s->index = -1;
    s->line = -1;
}

// The point `n` ahead of where the path has got to (wrapped).
void gameLineGetNextPoint(gameLinePathState *s, int n, Point3 *out)
{
    Line *l = gameLines[s->line];
    int i = s->index + n;
    Point3 *p = (Point3 *)(l->points + (i % l->count) * 64);
    *out = *p;
}

void memFree(void *);

#ifdef NONMATCHING
// NONMATCHING: 34/57 aligned, 0xf4 vs 0xf0: same sqrt.s distance search, the float loads and subtractions are scheduled
// in a different order.
// Puts the path state on the point of its line nearest to where it starts.
static float initPosition(gameLinePathState *s)
{
    Line *l = gameLines[s->line];
    Point3 *p = s->start;
    Point3 *pt = (Point3 *)l->points;
    float dx = p->x - pt->x;
    float dy = p->y - pt->y;
    float dz = p->z - pt->z;
    float best = sqrtf(dx * dx + dy * dy + dz * dz);
    int near = 0;
    for (int i = 1; i < l->count; i++) {
        pt = (Point3 *)(l->points + i * 64);
        dx = p->x - pt->x;
        dy = p->y - pt->y;
        dz = p->z - pt->z;
        float d = sqrtf(dx * dx + dy * dy + dz * dz);
        if (d < best) {
            best = d;
            near = i;
        }
    }
    s->index = near;
    s->placed = 1;
    return best;
}

struct LinePoint {
    Point3 pos;
    Point3 dir;                         // 0x0C: the plane the point is crossed on
    Point3 normal;                      // 0x18: faces the side the line is walked on
    Point3 bisect;                      // 0x24: normal shared with the previous segment
    float seg;                         // 0x30: length of the segment starting here
    float cum;                          // 0x34: length of the line before this point
    float bend;                         // 0x38: 1 - cos of the angle to the previous segment
    int index;                          // 0x3C: the position of the point in the line
};
inline LinePoint *Line::pt(int i) { return (LinePoint *)(points + i * 64); }
float distanceToPlane(Point3 *p, Point3 *n, Point3 *q);
short iatan2(float y, float x);

void *memAlloc(int size, char *tag);
extern char D_00476088[];

// NONMATCHING: 59/91 aligned, 0x168 vs 0x16c: register allocation and the order of the loop arithmetic in the second loop.
// The line made by joining `a` and `b` (the points of `b` after the first `skip`).
Line::Line(Line *a, Line *b, int skip)
{
    name = a->name;
    if (skip != 0)
        closed = 1;
    else
        closed = a->closed;
    flags = a->flags;
    count = a->count + b->count - skip - 1;
    points = (char *)memAlloc(count << 6, D_00476088);
    for (int i = 0; i < a->count - 1; i++) {
        LinePoint *p = pt(i);
        p->index = i;
        p->pos = a->pt(i)->pos;
    }
    for (int i = 0; i < b->count - skip; i++) {
        int j = a->count + i - 1;
        pt(j)->index = j;
        pt(j)->pos = b->pt(i)->pos;
    }
    initializeMe();
}

struct gameLineCollisionPacket {
    Line *line;                         // 0x00
    LinePoint *point;                   // 0x04: the point the segment starts at
    Point3 pos;                         // 0x08: where the ray crosses it
    int pad14;
};

// NONMATCHING: 51/177 aligned, 0x2a0 vs 0x2cc: retail spills `out` to the stack around the distanceToPlane call and
// copies the hit with ldl/ldr; walks every collidable line and writes up to `max` hits.
int gameLineRayCollision(Point3 *a, Point3 *b, gameLineCollisionPacket *out, int max)
{
    int found = 0;
    Point3 d;
    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    for (int li = 0; li < gameLineCount; li++) {
        Line *l = gameLines[li];
        if (!(l->flags & 1)) continue;
        int n = l->closed == 0 ? l->count - 1 : l->count;
        for (int i = 0; i < n; i++) {
            LinePoint *p = l->pt(i);
            float rx = p->pos.x - b->x;
            float ry = p->pos.y - b->y;
            float rz = p->pos.z - b->z;
            float den = d.x * p->normal.x + d.y * p->normal.y + d.z * p->normal.z;
            if (den > 0.0f && den < 0.01f) den = 0.01f;
            if (den < 0.0f && -0.01f < den) den = -0.01f;
            float t = (rx * p->normal.x + ry * p->normal.y + rz * p->normal.z) / den;
            if (t < 0.0f || t > 1.0f) continue;
            Point3 hit;
            hit.x = b->x + d.x * t;
            hit.y = b->y + d.y * t;
            hit.z = b->z + d.z * t;
            float e = distanceToPlane(&p->pos, &p->dir, &hit);
            if (e < -0.25f || p->seg + 0.25f < e) continue;
            out[found].point = p;
            out[found].line = l;
            out[found].pos = hit;
            found++;
            if (found == max) return found;
        }
    }
    return found;
}

// NONMATCHING: 68/171 aligned, 0x2a8 vs 0x2cc: retail uses fewer saved registers (frame 64 against 80) and the heading
// normalisation (rsqrt.s) is not pinned down; the line search is inlined here as in retail.
// Moves the path state along its line as far as its start point has got; false when the line does not exist.
int gameLineUpdatePosition(gameLinePathState *s)
{
    s->placed = 0;
    if (s->line == -1) {
        int n = -1;
        int i = 0;
        if (gameLineCount > 0) {
            Line **p = gameLines;
            do {
                Line *l = *p++;
                if (strcasecmp(l->name, s->path) == 0) {
                    n = i;
                    break;
                }
                i++;
            } while (i < gameLineCount);
        }
        s->line = n;
        if (s->line == -1) return 0;
        initPosition(s);
    }
    Line *l = gameLines[s->line];
    int old = s->index;
    float d = distanceToPlane(&l->pt(old)->pos, &l->pt(old)->dir, s->start);
    int idx = old;
    if (l->pt(old)->seg <= d) {
        s->laps++;
        idx = (old + 1) % l->count;
        s->index = idx;
    } else if (d < 0.0f) {
        s->index = old - 1;
        if (s->index < 0) s->index = l->count - 1;
        idx = s->index;
        s->laps--;
    }
    s->cur = &l->pt(idx)->pos;
    if (s->laps < 0) {
        s->progress = 0.0f;
    } else {
        float e = distanceToPlane(&l->pt(idx)->pos, &l->pt(idx)->dir, s->start);
        s->progress = (float)(s->laps / l->count) + (l->pt(idx)->cum + e) / l->length;
    }
    s->moved = idx != old;
    if (s->moved) {
        Point3 v;
        gameLineGetNextPoint(s, 1, &v);
        Point3 *p = s->start;
        float x = v.x - p->x;
        float y = v.y - p->y;
        s->dir.x = x;
        s->dir.y = y;
        float inv = 1.0f / sqrtf(x * x + y * y);
        s->dir.z = (v.z - p->z) * inv;
        s->dir.x = x * inv;
        s->dir.y = y * inv;
        s->moved = 1;
        s->yaw = iatan2(s->dir.y, s->dir.x);
        s->next = &l->pt((s->index + 1) % l->count)->pos;
    }
    return 1;
}
#endif

extern "C" int strcmp(const char *, const char *);

#ifdef NONMATCHING
// NONMATCHING: 142/243 aligned, 0x390 vs 0x3f4: loop registers (a/b swapped, count in a2) and the expanded delete/add
// copies; retail inlines gameLineDelete/gameLineAdd (an `inline` helper is not emitted, so they are open-coded here).
// Joins lines of the same kind whose ends lie within 96 units of each other.
void gameLineFuse(void)
{
again:
    for (int i = 0; i < gameLineCount; i++) {
        int best = -1;
        float bestDist = 1e8f;
        Line *a = gameLines[i];
        for (int j = 0; j < gameLineCount; j++) {
            if (j == i)
                continue;
            Line *b = gameLines[j];
            if (a->closed != b->closed)
                continue;
            if (strcmp(a->name, b->name) != 0)
                continue;
            Point3 *aEnd = (Point3 *)(a->points + a->count * 64 - 64);
            Point3 *bStart = (Point3 *)b->points;
            float dx = aEnd->x - bStart->x;
            float dy = aEnd->y - bStart->y;
            float dz = aEnd->z - bStart->z;
            float d = sqrtf(dx * dx + dy * dy + dz * dz);
            if (d < 96.0f && d < bestDist) {
                bestDist = d;
                best = j;
            }
        }
        if (best == -1)
            continue;
        Line *b = gameLines[best];
        Point3 *aStart = (Point3 *)a->points;
        Point3 *bEnd = (Point3 *)(b->points + b->count * 64 - 64);
        float dx = aStart->x - bEnd->x;
        float dy = aStart->y - bEnd->y;
        float dz = aStart->z - bEnd->z;
        int close = sqrtf(dx * dx + dy * dy + dz * dz) < 96.0f;
        Line *fused = (Line *)blockAlloc(0x18);
        if (fused)
            new (fused) Line(a, b, close);
        // gameLineDelete(a), gameLineDelete(b) and gameLineAdd(fused), expanded in place
        int n = gameLineCount;
        int x;
        for (x = 0; x < n; x++) {
            if (gameLines[x] == a) {
                if (a != 0)
                    delete a;
                for (int y = x + 1; y < gameLineCount; y++)
                    gameLines[y - 1] = gameLines[y];
                break;
            }
        }
        gameLineCount--;
        n = gameLineCount;
        for (x = 0; x < n; x++) {
            if (gameLines[x] == b) {
                if (b != 0)
                    delete b;
                for (int y = x + 1; y < gameLineCount; y++)
                    gameLines[y - 1] = gameLines[y];
                break;
            }
        }
        gameLineCount--;
        gameLines[gameLineCount++] = fused;
        goto again;
    }
}
#endif

// The line at index `i` of the table.
Line *gameLineGetPtr(int i)
{
    return gameLines[i];
}

Line::~Line()
{
    memFree(points);
}

#ifdef NONMATCHING
// NONMATCHING: 71/271 aligned, 0x418 vs 0x464: logic is right (segment dir/length, normal = dir x up, bisector with the
// previous normal, wrap for closed lines); retail keeps `this` in a2, reloads the point table after each step and
// schedules the float loads differently.
// Works out the segment vectors, lengths and normals of the points.
void Line::initializeMe()
{
    Point3 up;
    up.x = 0.0f;
    up.y = 0.0f;
    up.z = 1.0f;
    length = 0.0f;
    for (int i = 0; i < count;) {
        int next = (i == count - 1) ? 0 : i + 1;
        LinePoint *p = pt(i);
        LinePoint *n = pt(next);
        p->dir.x = n->pos.x - p->pos.x;
        p->dir.y = n->pos.y - p->pos.y;
        p->dir.z = n->pos.z - p->pos.z;
        if (closed != 0 || next != 0) {
            p = pt(i);
            float len = sqrtf(p->dir.x * p->dir.x + p->dir.y * p->dir.y + p->dir.z * p->dir.z);
            float inv = 1.0f / len;
            p->dir.x *= inv;
            p->dir.y *= inv;
            p->dir.z *= inv;
            p->seg = len;
            p->cum = length;
            length += len;
        } else {
            p->seg = 0;
            p->cum = length;
        }
        p = pt(i);
        Point3 cross;
        cross.x = p->dir.y * up.z - p->dir.z * up.y;
        cross.y = p->dir.z * up.x - p->dir.x * up.z;
        cross.z = p->dir.x * up.y - p->dir.y * up.x;
        p->normal = cross;
        p = pt(i);
        float s = 1.0f / sqrtf(p->normal.x * p->normal.x + p->normal.y * p->normal.y + p->normal.z * p->normal.z);
        p->normal.x *= s;
        p->normal.y *= s;
        p->normal.z *= s;
        if (i == 0 && closed == 0)
            p->bisect = p->normal;
        if (i == count - 1 && closed == 0) {
            p = pt(i);
            p->bisect = (p - 1)->normal;
        } else if (i != 0) {
            p = pt(i);
            LinePoint *prev = p - 1;
            float dot = p->normal.x * prev->normal.x + p->normal.y * prev->normal.y + p->normal.z * prev->normal.z;
            p->bend = 1.0f - (dot > 0.0f ? dot : 0.0f);
            Point3 sum;
            sum.x = p->normal.x + prev->normal.x;
            sum.y = p->normal.y + prev->normal.y;
            sum.z = p->normal.z + prev->normal.z;
            p->bisect = sum;
            p = pt(i);
            float r = 1.0f / sqrtf(p->bisect.x * p->bisect.x + p->bisect.y * p->bisect.y + p->bisect.z * p->bisect.z);
            p->bisect.x *= r;
            p->bisect.y *= r;
            p->bisect.z *= r;
        }
        i++;
    }
    if (closed != 0) {
        LinePoint *p = pt(0);
        LinePoint *prev = pt(count) - 1;
        float dot = prev->normal.x * p->normal.x + prev->normal.y * p->normal.y + prev->normal.z * p->normal.z;
        p->bend = 1.0f - (dot > 0.0f ? dot : 0.0f);
        Point3 sum;
        sum.x = prev->normal.x + p->normal.x;
        sum.y = prev->normal.y + p->normal.y;
        sum.z = prev->normal.z + p->normal.z;
        p->bisect = sum;
        Point3 *b = &pt(0)->bisect;
        float r = 1.0f / sqrtf(b->x * b->x + b->y * b->y + b->z * b->z);
        b->x *= r;
        b->y *= r;
        b->z *= r;
    }
}
#endif
