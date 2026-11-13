// srs/VILList: the Snowblind engine's intrusive lists. The small methods are inline in vilist.h (retail
// inlines them into the others) and emitted here by #pragma implementation.
#pragma implementation "vilist.h"
#include "vilist.h"

#ifdef NONMATCHING
// 29/37, same size: Length, Remove and AddHead inlined as in retail; the loop's registers differ.
// Reverses the order of the nodes.
void VILList::Reverse()
{
    if (Length() < 2)
        return;
    VILNode *n = head;
    VILNode *next = n->next;
    while (next) {
        n->Remove();
        AddHead(n);
        n = next;
        next = n->next;
    }
}
#endif

#ifdef NONMATCHING
// 37/48, 24 bytes over: the mode test (retail tests mode 0 and 1 once per node with beql) and the inlined
// InsertAfter / AddTail are there; the loop shape is not yet retail's.
// Inserts n by priority: mode 0 before the first node of higher priority, mode 1 before the first of higher or
// equal priority; at the tail when there is none.
void VILList::PriorityInsert(VILNode *n, int mode)
{
    for (VILNode *p = head; p->next; p = p->next) {
        if (mode == 0 ? n->pri < p->pri : mode == 1 ? n->pri <= p->pri : 0) {
            n->InsertAfter(p->prev);
            return;
        }
    }
    AddTail(n);
}
#endif

// Position of the node in its list.
int VILNode::Index() const
{
    int i = 0;
    for (const VILNode *n = this; n->prev->prev; n = n->prev)
        i++;
    return i;
}

// The list the node is in (the head sentinel, found by walking back).
VILList *VILNode::List() const
{
    const VILNode *n = this;
    while (n->prev)
        n = n->prev;
    return (VILList *)n;
}

void VILNode::SetName(const char *name)
{
    id = VIHashRefID(name);
}

VILList::VILList()
{
    Init();
}

VILList::~VILList()
{
}

void VILList::Init()
{
    head = (VILNode *)&tail;
    tail = 0;
    tailPred = (VILNode *)this;
}

VILNode *VILList::RemHead()
{
    VILNode *n = 0;
    if (head->next) {
        n = head;
        n->Remove();
    }
    return n;
}

VILNode *VILList::RemTail()
{
    VILNode *n = 0;
    if (tailPred->prev) {
        n = tailPred;
        n->Remove();
    }
    return n;
}

// Position of n in the list; -1 when it is not in it.
int VILList::Index(VILNode *n) const
{
    int i = 0;
    for (VILNode *p = head; p->next; p = p->next, i++)
        if (p == n)
            return i;
    return -1;
}

// The i-th node; 0 when there is none.
#ifdef NONMATCHING
// 11/20, 20 bytes over: retail checks i < 0 after loading head and leaves the loop through one return 0.
VILNode *VILList::Node(int i) const
{
    VILNode *p = head;
    if (i < 0)
        return 0;
    int k = 0;
    while (p->next) {
        if (k == i)
            return p;
        p = p->next;
        k++;
        if (i < k)
            return 0;
    }
    return 0;
}
#endif

VILNode *VILList::Find(const char *name) const
{
    return Find(VIHashRefID(name));
}

VILNode *VILList::Find(unsigned int id) const
{
    for (VILNode *p = head; p->next; p = p->next)
        if (p->id == id)
            return p;
    return 0;
}
