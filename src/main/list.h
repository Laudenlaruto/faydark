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

struct ListHead {
    __listNode *first;
};

extern __listNode *freeNodes;
extern unsigned short copyFrame;
extern void *copyObject;
extern __listNode nodes_007AD000[];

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
