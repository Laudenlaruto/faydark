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

bool VISpellEffectDriver::Process()
{
    VISpellEventDriver *event;

    event = (VISpellEventDriver *)mEvents;
    while (event->mNext) {
        VILNode *next = event->mNext;
        if (!event->Process()) {
            event->Remove();
            delete event;
        }
        event = (VISpellEventDriver *)next;
    }
    return mEvents->mNext != 0;
}
