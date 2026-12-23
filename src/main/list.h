// Intrusive-ish lists backed by a global node pool (main/ListSafeIterator).
#ifndef LIST_H
#define LIST_H

struct __listNode {
    __listNode *next;       // 0x00
    __listNode *prev;       // 0x04: previous node, or the ListHead (whose first word is `first`)
    __listNode *partner;    // 0x08: node of the other list in a mutual link
    void *object;           // 0x0C
    short flag;             // 0x10
    short pad12;
};
typedef __listNode ListNode;

struct ListHead;
void listDestroy(ListHead *head);

struct ListHead {
    __listNode *first;

    ListHead() {}                       // what the original initialised is not known yet
    ListHead(__listNode *node) : first(node) {}
    ListHead(const ListHead &other);    // __8ListHeadRC8ListHead: not a plain copy
    ~ListHead() { listDestroy(this); }  // ~GameObject and ~Creature end in one listDestroy per member
};

struct ListObject {
    char pad00[0xC];
    unsigned flags;             // 0x0C
};

// A cursor that sits in the list as an extra node, so removing the current node cannot invalidate it.
// `obj` of the nodes is a ListObject; nodes whose flags intersect `skip` are passed over.
struct ListSafeIterator {
    __listNode *fwd;            // 0x00: laid out like a __listNode
    __listNode *back;           // 0x04
    void *partner;              // 0x08
    void *obj;                  // 0x0C: current object
    short flag;                 // 0x10
    short pad12;
    unsigned skip;              // 0x14
    int pad18[2];               // 0x18: not touched by the member functions (the object is 0x20 bytes)

    ListSafeIterator(ListHead *head, int skip);
    ~ListSafeIterator();
    void next();
};

extern __listNode *freeNodes;
extern unsigned short copyFrame;
extern void *copyObject;
extern __listNode nodes_007AD000[];

extern "C" void scePrintf(const char *fmt, ...);  // <sceprint.h> declares it void
extern const char D_004644A0[];  // "list integrity breach! %s:%d\n"
void _listCheckAllIntegrity(const char *file, int line);

void listInit();
void listStartCopy();
void listSetCopyObject(void *obj);
void *listRemove(__listNode *n);
__listNode *listLink(ListHead *head, void *obj);
__listNode *listInsert(ListHead *head, __listNode *after, void *obj);
void listDestroy(ListHead *head);
__listNode *listOnewayLink(ListHead *a, ListHead *b, void *obj);
void listMutualLink(ListHead *a, void *objA, ListHead *b, void *objB);

int paramRunning();

#endif
