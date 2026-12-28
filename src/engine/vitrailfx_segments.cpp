// srs/VITrailFx: giving a trail's segments back. The classes are partial.

class VILNode {
public:
    void Remove();

    VILNode *next;              // 0x00
    VILNode *previous;          // 0x04
};

class VILList {
public:
    void AddTail(VILNode *node);

    char pad[0xC];
};

class VITrailFx {
public:
    struct SEGMENT : public VILNode {
    };

    void ClearSegmentsForward(SEGMENT *first);

    char pad0[0x28];
    VILList unused;             // 0x28
};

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
