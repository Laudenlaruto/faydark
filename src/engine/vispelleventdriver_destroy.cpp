// VISpellEventDriver::NewDestroyEmitter.

class VILNode {
public:
    void Remove();

    VILNode *next;
};

class VILList {
public:
    void AddTail(VILNode *node);

    char pad[0xC];
};

struct VISpellEvent {
    int type;
    int id;
};

struct VISpellEventNode : public VILNode {
    char pad4[0x70];
    VISpellEvent *event;
};

class VISpellEventDriver {
public:
    int NewDestroyEmitter(VISpellEvent *event);

    char pad0[0x4C];
    VISpellEventNode *mEmitters;
    char pad50[8];
    VILList mFree;

    VISpellEventNode *Find(VISpellEvent *event)
    {
        VISpellEventNode *node;

        for (node = mEmitters; node->next; node = (VISpellEventNode *)node->next) {
            if (node->event->id == event->id && node->event->type == 3) {
                return node;
            }
        }
        return 0;
    }
};

#ifdef NONMATCHING
// not yet matching: register allocation in the list search
int VISpellEventDriver::NewDestroyEmitter(VISpellEvent *event)
{
    VISpellEventNode *found = Find(event);

    if (found) {
        found->Remove();
        mFree.AddTail(found);
    }
    return 0;
}
#endif
