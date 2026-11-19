// Trigger (main/Trigger): rectangular zones that run scripts when a player enters them.
#ifndef TRIGGER_H
#define TRIGGER_H

#include "creature.h"

struct _worldHeader;
class TriggerParams;
class Trigger : public GameObject {
public:
    Point2 zoneMin;             // 0x4C: corner of the zone (copied as one 8-byte block each)
    Point2 zoneMax;             // 0x54
    char *script;               // 0x5C: name of the script public to start
    char state;                 // 0x60: 1 while a player is inside
    char scanned;               // 0x61: the TriggerParams partner was looked up
    int delay;                  // 0x64: frames until the next check, -1 = disabled
    int activator;              // 0x68: index of the player inside, -1 none
    TriggerParams *params;      // 0x6C

    Trigger(Point3 pos, char **tags);
    virtual int objectInside(GameObject *o);            // 0x88: the zone test
    GameObject *clone();
    void msg_run();
    int msg_save(char *buf);
    int msg_load(char *buf);
};

// Holds the "params" half of a trigger; enabling/disabling it toggles its owner.
class TriggerParams : public GameObject {
public:
    Trigger *owner;             // 0x4C

    TriggerParams(Point3 pos, char **tags);
    GameObject *clone();
    void msg_trigger(int on);
};

// The minimap; only the icon registration used by triggers is declared so far.
class map {
public:
    static void earlyInit(_worldHeader *world);
    static int addIcon(Point3 *pos, int ladderUp, char *icon, int heading, char *offset, char *halfSize, char *value,
                       char *script);
};

// A plain GameObject (its clone() copies 0x4C bytes), not a Trigger.
class PushTrigger : public GameObject {
public:
    PushTrigger(Point3 pos, int heading, char **tags);
    GameObject *clone();
    void msg_poke(int who);
    int msg_getPokeName(unsigned short *buf, int who);
};

unsigned short *textGetString(char *name);
void ustrcpy(unsigned short *dst, unsigned short *src);

extern const char D_00484FB0[];  // "key"
extern const char D_00484FB8[];  // "message"
extern const char D_0046CD80[];  // "lockMessage"

void objectDoMyActions(GameObject *o, int on);
void objectAddToMediumRunList(GameObject *o);

int strcmp(const char *a, const char *b);
extern const char D_0046CD20[];  // "hasPhysics"
extern const char D_00484FA0[];  // "icon"
extern const char D_00484FA8[];  // "laddup"
extern const char D_0046CD30[];  // "ladddown"
extern const char D_0046CD40[];  // "iconOffset"
extern const char D_0046CD50[];  // "iconHalfSize"
extern const char D_0046CD60[];  // "iconValue"
extern const char D_0046CD70[];  // "iconScript"
extern const char D_00484FD8[];  // "w"
extern const char D_00484FE0[];  // "h"
extern const char D_00484FE8[];  // "t"

extern const char D_00484FF0[];  // "onOnly"
extern const char D_00484FF8[];  // "not%s"
extern const char D_00485000[];  // "timeout"
extern const char D_0046CD90[];  // "needScriptHit"
extern const float D_00480694;
extern const float D_00480698;
extern GameObject *currentRunningObject;
extern int activePlayer;

extern const char D_00484FC0[];  // "action"
extern const char D_00484FC8[];  // "offOnly"
extern const char D_00484FD0[];  // "once"

#endif
