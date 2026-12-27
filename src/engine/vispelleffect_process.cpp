// VISpellEffectDriver::Process.

class VILNode {
public:
    void Remove();

    VILNode *mNext;
    VILNode *mPrev;
};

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

// Matched by the permuter farm (4 changed lines from the draft).
bool VISpellEffectDriver::Process() {
    VILNode * new_var;
    VISpellEventDriver * event;
    VILNode * next;
    for (event = (VISpellEventDriver *) mEvents, next = event->mNext; event->mNext; event = (VISpellEventDriver *) next, new_var) {
        new_var = (next = event->mNext);
        if (!event->Process()) {
            event->Remove();
            delete(event);
        }
    }
    return mEvents->mNext != 0;
}
