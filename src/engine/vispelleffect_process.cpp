// VISpellEffectDriver::Process.
#include "vilist.h"

class VISpellEventDriver : public VILNode {
public:
    ~VISpellEventDriver();
    int Process();
};

class VISpellEffectDriver {
public:
    bool Process();

    char pad0[0x48];
    VILNode *mEvents;
};

bool VISpellEffectDriver::Process()
{
    VISpellEventDriver *event;

    event = (VISpellEventDriver *)mEvents;
    while (event->next) {
        VILNode *following = event->next;
        if (!event->Process()) {
            event->Remove();
            delete event;
        }
        event = (VISpellEventDriver *)following;
    }
    return mEvents->next != 0;
}
