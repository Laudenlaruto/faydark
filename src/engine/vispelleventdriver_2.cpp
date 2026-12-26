// srs/VISpellEventDriver.

struct VISpellEvent {
    int type;
    int id;
};

struct VISpellEventNode {
    VISpellEventNode *next;
    char unknown4[0x74 - 4];
    VISpellEvent *event;
};

class VISpellEventDriver {
public:
    VISpellEventNode *FindCreateEmitter(int id);
    VISpellEventNode *FindCreateSound(int id);
    VISpellEventNode *FindCreateSprite(int id);
    char unknown0[0x4C];
    VISpellEventNode *events;
};

VISpellEventNode *VISpellEventDriver::FindCreateEmitter(int id)
{
    for (VISpellEventNode *node = events; node->next; node = node->next) {
        if (node->event->id == id && node->event->type == 3)
            return node;
    }
    return 0;
}

VISpellEventNode *VISpellEventDriver::FindCreateSound(int id)
{
    for (VISpellEventNode *node = events; node->next; node = node->next) {
        if (node->event->id == id && node->event->type == 11)
            return node;
    }
    return 0;
}

VISpellEventNode *VISpellEventDriver::FindCreateSprite(int id)
{
    for (VISpellEventNode *node = events; node->next; node = node->next) {
        if (node->event->id == id && node->event->type == 9)
            return node;
    }
    return 0;
}
