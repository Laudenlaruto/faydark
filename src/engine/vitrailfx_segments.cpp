// srs/VITrailFx: the segments of a trail, and drawing them all. The classes are partial.

class VIRaster;
class VICamera;

class VIVect3 {
public:
    VIVect3 &operator=(const VIVect3 &v) { x = v.x; y = v.y; z = v.z; return *this; }

    float x, y, z;
};

struct VIColor32F { float r, g, b, a; };

class VILNode {
public:
    void Remove();

    VILNode *next;              // 0x00
    VILNode *previous;          // 0x04
};

class VILList {
public:
    void AddHead(VILNode *node);
    void AddTail(VILNode *node);
    VILNode *RemHead();

    VILNode *head;              // 0x00
    VILNode *tail;              // 0x04
    VILNode *last;              // 0x08
};

class VITrailFx : public VILNode {
public:
    struct SEGMENT : public VILNode {
        int unknown8[2];
        VIVect3 a, b;           // 0x10
        VIColor32F colorA, colorB;  // 0x28
        float age;              // 0x48
    };

    void ClearSegmentsForward(SEGMENT *first);
    int AddSegment(const VIVect3 &a, const VIVect3 &b, const VIColor32F &color);
    int AddSegment(const VIVect3 &a, const VIVect3 &b, const VIColor32F &colorA, const VIColor32F &colorB);
    int Update(long now);
    void Render(VIRaster &raster, VICamera &camera);

    int unknown8[2];
    long time;                  // 0x10
    float life;                 // 0x18
    VILList segments;           // 0x1C
    VILList unused;             // 0x28
};

int VITrailFx::AddSegment(const VIVect3 &a, const VIVect3 &b, const VIColor32F &color)
{
    SEGMENT *segment;
    while ((segment = (SEGMENT *)unused.RemHead()) == 0)
        ClearSegmentsForward((SEGMENT *)segments.last);
    segments.AddHead(segment);
    segment->a = a;
    segment->b = b;
    segment->colorA = color;
    segment->colorB = color;
    segment->age = 0.0f;
    return 0;
}

int VITrailFx::AddSegment(const VIVect3 &a, const VIVect3 &b, const VIColor32F &colorA, const VIColor32F &colorB)
{
    SEGMENT *segment;
    while ((segment = (SEGMENT *)unused.RemHead()) == 0)
        ClearSegmentsForward((SEGMENT *)segments.last);
    segments.AddHead(segment);
    segment->a = a;
    segment->b = b;
    segment->colorA = colorA;
    segment->colorB = colorB;
    segment->age = 0.0f;
    return 0;
}

extern VILList sActiveTrailFx;
extern VILList sInactiveTrailFx;
extern VILList sFreeTrailFx;

void VITrailFxRender(long now, VIRaster &raster, VICamera &camera)
{
    VITrailFx *trail;
    for (trail = (VITrailFx *)sActiveTrailFx.head; trail->next; trail = (VITrailFx *)trail->next) {
        if (trail->Update(now) > 0)
            trail->Render(raster, camera);
    }
    VITrailFx *next;
    for (trail = (VITrailFx *)sInactiveTrailFx.head; trail->next; trail = next) {
        next = (VITrailFx *)trail->next;
        if (trail->Update(now) <= 0) {
            trail->Remove();
            sFreeTrailFx.AddTail(trail);
        } else {
            trail->Render(raster, camera);
        }
    }
}

// Segments get older; the ones behind the first that is too old go.
int VITrailFx::Update(long now)
{
    float passed = (int)(now - time) * 0.001f;
    time = now;
    for (SEGMENT *segment = (SEGMENT *)segments.head; segment->next; segment = (SEGMENT *)segment->next) {
        segment->age += passed;
        if (segment->age >= life) {
            SEGMENT *before = (SEGMENT *)segment->previous;
            if (before->previous) {
                if (before->age >= life) {
                    ClearSegmentsForward(segment);
                    break;
                }
            } else {
                ClearSegmentsForward(segment);
                break;
            }
        }
    }
    return segments.head->next != 0;
}

void VITrailFx::ClearSegmentsForward(SEGMENT *first)
{
    SEGMENT *segment = first;
    SEGMENT *next;
    do {
        next = (SEGMENT *)first->next;
        segment->Remove();
        unused.AddTail(segment);
        segment = next;
    } while (segment->next);
}
