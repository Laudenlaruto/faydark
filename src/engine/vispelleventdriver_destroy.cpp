// VISpellEventDriver::NewDestroyEmitter.
#include "vilist.h"

struct VISpellEvent {
    int type;
    int id;
};

struct VISpellEventNode : public VILNode {
    int unknown10[25];
    VISpellEvent *event;
};

class VISpellEventDriver {
public:
    int NewDestroyEmitter(VISpellEvent *event);

    char pad0[0x4C];
    VISpellEventNode *mEmitters;
    char pad50[8];
    VILList mFree;

    VISpellEventNode *Find(int id)
    {
        VISpellEventNode *node;

        for (node = mEmitters; node->next; node = (VISpellEventNode *)node->next) {
            if (node->event->id == id && node->event->type == 3) {
                return node;
            }
        }
        return 0;
    }
};

int VISpellEventDriver::NewDestroyEmitter(VISpellEvent *event)
{
    VISpellEventNode *found = Find(event->id);

    if (found) {
        found->Remove();
        mFree.AddTail(found);
    }
    return 0;
}
