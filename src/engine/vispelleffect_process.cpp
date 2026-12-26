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

#ifdef NONMATCHING
// loop-condition register choice differs
bool VISpellEffectDriver::Process()
{
    VISpellEventDriver *event;
    VILNode *next;

    for (event = (VISpellEventDriver *)mEvents, next = event->mNext; next;
         event = (VISpellEventDriver *)next, next = event->mNext) {
        if (!event->Process()) {
            event->Remove();
            delete event;
        }
    }
    return mEvents->mNext != 0;
}
#endif
