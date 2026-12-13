// Functions whose code depends on how much the compiler read before them (GCC 2.96's CSE hashes by addresses that
// move with any text, see tools/fragile.py), matched once and kept here, where nothing before them changes: this
// file includes nothing, and each function brings its own minimal declarations.
// APPEND ONLY: add new functions (and their declarations) at the end; never edit or insert above an existing one.
// The declarations here are minimal copies (offsets as in the real headers), only for these functions.

// --- objectRemoveString, objectAddString, objectFindObject (main/GameObject: the string hash table)
class GameObject;
extern GameObject *objectHash[512];
extern int objectStrings;
extern const char _ctype_[];
extern "C" unsigned int strlen(const char *s);

void objectRemoveString(char *name, GameObject *obj)
{
    objectStrings--;
    int len = strlen(name);
    int h = 0;
    for (int i = 0; i < len; i++) {
        int c = name[i];
        if ((_ctype_ + 1)[c] & 1)
            c += 32;
        h += c;
        h += h << 10;
        h ^= h >> 6;
    }
    h += h << 3;
    h ^= h >> 11;
    int idx = h & 0x1ff;
    int n = 0;
    if (objectHash[idx] != obj) {
        while (1) {
            n++;
            idx = (idx + 1) & 0x1ff;
            if (n >= 523)
                return;
            if (objectHash[idx] == obj)
                break;
        }
    }
    objectHash[idx] = 0;
}

// for objectAddString and objectFindObject
extern char *stringHash[512];
extern "C" int strcasecmp(const char *, const char *);
extern "C" char *strcpy(char *, const char *);
extern "C" char *strchr(const char *, int);
#define isupper(c) ((_ctype_ + 1)[(unsigned)(c)] & 01)

// Registers `obj` under `name` (quotes stripped in place) in the hash tables: a slot is free when it has no name,
// or has the same name and no object left.
void objectAddString(char *name, GameObject *obj)
{
    char buf[512];
    if (*name == '"') {
        strcpy(buf, name + 1);
        if (strchr(buf, '"'))
            *strchr(buf, '"') = 0;
        strcpy(name, buf);
    }
    objectStrings++;
    int len = strlen(name);
    int h = 0;
    for (int i = 0; i < len; i++) {
        int c = name[i];
        if (isupper(c))
            c += 32;
        h += c;
        h += h << 10;
        h ^= h >> 6;
    }
    h += h << 3;
    h ^= h >> 11;
    int idx = h & 0x1ff;
    char *s;
    while ((s = stringHash[idx]) && (objectHash[idx] || strcasecmp(s, name) != 0))
        idx = (idx + 1) & 0x1ff;
    stringHash[idx] = name;
    objectHash[idx] = obj;
}

// Collects (up to max - 1 of) the objects registered under `name` into `out`, zero-terminated. The names live in an
// open-addressed hash table (stringHash) that parallels objectHash.
void objectFindObject(char *name, GameObject **out, int max)
{
    int n = 0;
    int len = strlen(name);
    int h = 0;
    for (int i = 0; i < len; i++) {
        int c = name[i];
        if (isupper(c))
            c += 32;
        h += c;
        h += h << 10;
        h ^= h >> 6;
    }
    h += h << 3;
    h ^= h >> 11;
    int idx = h & 0x1ff;
    while (stringHash[idx]) {
        if (strcasecmp(name, stringHash[idx]) == 0 && objectHash[idx]) {
            out[n++] = objectHash[idx];
            if (n == max - 1)
                break;
        }
        idx = (idx + 1) & 0x1ff;
    }
    out[n] = 0;
}

// --- netDisconnectPlayer (main/GameObject; NetPartner as in net.h, 0x44E0 bytes)
struct NetPartner {
    char pad0000[0x44D5];
    char disconnected;          // 0x44D5
    char pad44D6[0x44E0 - 0x44D6];
};
extern int nmPartners;
extern NetPartner partners[];

void netDisconnectPlayer(int i)
{
    if (i >= nmPartners)
        return;
    NetPartner *p = partners + i;
    p->disconnected = 1;
}

// --- objectAddToSlowRunList (main/GameObject_2; GameObject's run-list link at 0x04 and its tags at 0x2C, as in
// creature.h, also for findTagInt and findTagFloat below)
struct __listNode;
struct ListHead {
    __listNode *first;
};
struct GameObject {
    int f00;
    ListHead list04;            // 0x04
    char pad08[0x2C - 0x08];
    char **tags;                // 0x2C: "key=value" strings, null-terminated

    char *findTagString(char *key, int index);
    int findTagInt(char *key, int index);
    float findTagFloat(char *key, int index);
    void removeTag(char *key);
};
void *listRemove(__listNode *n);
__listNode *listOnewayLink(ListHead *a, ListHead *b, void *obj);
extern ListHead slowRunList[60];
extern int slowListCycle;

void objectAddToSlowRunList(GameObject *obj)
{
    if (obj->list04.first)
        listRemove(obj->list04.first);
    slowListCycle++;
    if (slowListCycle >= 60)
        slowListCycle = 0;
    listOnewayLink(&slowRunList[slowListCycle], &obj->list04, obj);
}

// --- objectFindTagString, objectFindTagInt (main/GameObject_2: "key=value" tag lists)
extern "C" int strncmp(const char *, const char *, unsigned int);
extern "C" int atoi(const char *);
#define LOWER_KEY(key) \
    for (char *p_ = (key); *p_; p_++) { \
        int c_ = *p_; \
        int d_ = c_; \
        if (isupper(c_)) \
            d_ = c_ + 32; \
        *p_ = d_; \
    }

char *objectFindTagString(char **tags, char *key, int index)
{
    if (!tags)
        return 0;
    LOWER_KEY(key);
    int len = strlen(key);
    for (int i = 0; tags[i]; i++) {
        if (strncmp(tags[i], key, len) == 0) {
            char *v = tags[i] + len;
            if (*v == '=' && index-- == 0)
                return v + 1;
        }
    }
    return 0;
}

int objectFindTagInt(char **tags, char *key, int index)
{
    if (!tags)
        return 0;
    LOWER_KEY(key);
    int len = strlen(key);
    for (int i = 0; tags[i]; i++) {
        if (strncmp(tags[i], key, len) == 0) {
            char *v = tags[i] + len;
            if (*v == '=' && index-- == 0)
                return atoi(v + 1);
        }
    }
    return 0;
}

// --- GameObject::findTagInt, findTagFloat, findTagString, removeTag (main/GameObject_2)
extern "C" double atof(const char *);

int GameObject::findTagInt(char *key, int index)
{
    if (!tags)
        return 0;
    LOWER_KEY(key);
    int len = strlen(key);
    for (int i = 0; tags[i]; i++) {
        if (strncmp(tags[i], key, len) == 0) {
            char *v = tags[i] + len;
            if (*v == '=' && index-- == 0)
                return atoi(v + 1);
        }
    }
    return 0;
}

float GameObject::findTagFloat(char *key, int index)
{
    if (!tags)
        return 0;
    LOWER_KEY(key);
    int len = strlen(key);
    for (int i = 0; tags[i]; i++) {
        if (strncmp(tags[i], key, len) == 0) {
            char *v = tags[i] + len;
            if (*v == '=' && index-- == 0)
                return atof(v + 1);
        }
    }
    return 0;
}

char *GameObject::findTagString(char *key, int index)
{
    if (!tags)
        return 0;
    LOWER_KEY(key);
    int len = strlen(key);
    for (int i = 0; tags[i]; i++) {
        if (strncmp(tags[i], key, len) == 0) {
            char *v = tags[i] + len;
            if (*v == '=' && index-- == 0)
                return v + 1;
        }
    }
    return 0;
}

// Takes the first "key=value" string for `key` out of the list.
void GameObject::removeTag(char *key)
{
    if (!tags)
        return;
    char *p;
    for (p = key; *p; p++) {
        int c = *p;
        int d = c;
        if (isupper(c))
            d = c + 32;
        *p = d;
    }
    int len = strlen(key);
    for (int i = 0; tags[i]; i++) {
        if (strncmp(tags[i], key, len) == 0 && tags[i][len] == '=') {
            for (int j = i; tags[j]; j++)
                tags[j] = tags[j + 1];
            return;
        }
    }
}

// --- objectAddToMediumRunList (main/GameObject_2)
extern ListHead mediumRunList[15];
extern int mediumListCycle;

void objectAddToMediumRunList(GameObject *obj)
{
    if (obj->list04.first)
        listRemove(obj->list04.first);
    mediumListCycle++;
    if (mediumListCycle >= 15)
        mediumListCycle = 0;
    listOnewayLink(&mediumRunList[mediumListCycle], &obj->list04, obj);
}

// --- netGetLocalObject (main/GameObject: net; a Creature with flag 0x40 is a PlayerCreature, whose slot is at 0x3C0;
// NetPartner.isLocal is at 0x44D4 as in net.h)
class Creature {
public:
    char pad00[0xC];
    int flags;                  // 0x0C
    char pad10[0x3C0 - 0x10];
    int playerIndex;            // 0x3C0
};
struct NetPartnerLocal {
    char pad0000[0x44D4];
    char isLocal;               // 0x44D4
    char pad44D5[0x44E0 - 0x44D5];
};
extern char netNetworkMode;
extern Creature *localPredictedPlayer;

Creature *netGetLocalObject(Creature *c)
{
    if (c->flags & 0x40) {
        if (netNetworkMode) {
            int idx = c->playerIndex;
            char isLocal = 1;
            if (idx < nmPartners)
                isLocal = ((NetPartnerLocal *)partners)[idx].isLocal;
            if (isLocal) {
                Creature *p = localPredictedPlayer;
                if (p)
                    return p;
            }
        }
    }
    return c;
}

// --- objectDoMyActions (main/GameObject_2): retail inlines the "action" tag lookup (the key is a writable global buffer,
// lower-cased in place) and runs each action script, or, when `immediate` is 0, the script "not<action>"
extern char D_00483AF0[];               // "action"
extern const char D_00483AF8[];         // "not%s"
extern GameObject *currentRunningObject;
int scriptStart(char *name);
extern "C" int sprintf(char *, const char *, ...);

static inline char *findActionTag(GameObject *obj, int index)
{
    if (!obj->tags)
        return 0;
    for (char *p = D_00483AF0; *p != 0; p++) {
        int c = *p;
        int r = c;
        if ((_ctype_ + 1)[c] & 1)
            r = c + 32;
        *p = r;
    }
    for (int i = 0; obj->tags[i]; i++) {
        if (strncmp(obj->tags[i], D_00483AF0, 6) == 0) {
            char *e = obj->tags[i];
            if (e[6] == '=' && --index == -1)
                return e + 7;
        }
    }
    return 0;
}

void objectDoMyActions(GameObject *obj, int immediate)
{
    char buf[160];
    int n;
    char *action;
    currentRunningObject = obj;
    for (n = 0; (action = findActionTag(obj, n)) != 0; n++) {
        if (immediate) {
            scriptStart(action);
        } else {
            sprintf(buf, D_00483AF8, action);
            scriptStart(buf);
        }
    }
    currentRunningObject = 0;
}

// --- peerSendDataMsg (main/GameObject: net): a data message to the launch peers, header (peer id, 4, checksum << 16 | tag)
// and the data itself
struct sceInetAddress;
struct LaunchInfo {
    char pad000[6];
    signed char peerIndex;      // 0x06
    char pad007[0x100 - 7];
};
struct LaunchPeer {
    char pad000[0x40];
    int id;                     // 0x40
    char pad044[0xFC - 0x44];
};
extern LaunchInfo netGameLaunchInfo;
extern LaunchPeer launchPeers[];
extern char cd_004F3E90[];
extern int lnet_buf;
extern int udpLaunchConnection;
extern "C" int sceInetSendTo(char *, int, int, void *, int, int *, sceInetAddress *, int, int);
extern "C" void *memcpy(void *dst, const void *src, unsigned int n);

struct PeerDataPacket {
    int peer;
    int word1;
    int word2;
    char data[1300];
};

int peerSendDataMsg(char *data, int len, int tag, sceInetAddress *addr, int port)
{
    PeerDataPacket pkt;
    int total = len + 12;
    int outLen = 0;
    int sum = 535;
    for (int i = 0; i < len; i++) {
        if (i & 1)
            sum += (data[i] * 3) ^ 0x30e15f;
        else
            sum -= (data[i] & 0x148f37) * (i & 7);
        sum += data[0];
    }
    pkt.word1 = 4;
    pkt.word2 = (sum << 16) | tag;
    pkt.peer = launchPeers[netGameLaunchInfo.peerIndex].id;
    memcpy(pkt.data, data, len);
    sceInetSendTo(cd_004F3E90, lnet_buf, udpLaunchConnection, &pkt, total, &outLen, addr, port, 100);
    return pkt.word2;
}

// --- shootGoal / noShootGoal (main/worldInitWorld). Retail passes the Point2 by reference to a copy: it is a class
// with a copy constructor there, and giving creature.h's Point2 one moves the clone functions of the Prop family.
struct Point2 {
    float x, y;
    Point2() {}
    Point2(const Point2 &o) { x = o.x; y = o.y; }
};
struct Point3 {
    float x, y, z;
};
struct _worldHeader;
class GameObject;
extern Point3 shootGoalP;
extern GameObject *shootGoalIgnore;
extern float shootGoalZ;
extern _worldHeader *shootGoalWorld;
extern float shootGoalRange2;
extern const float D_0048002C, D_00480030;
float worldHitscan(_worldHeader *w, Point3 from, Point3 to, float radius, int mask);
float worldHitscanWithObjects(_worldHeader *w, Point3 from, Point3 to, float radius, GameObject *who, GameObject **hit,
                              int mask, int flags);

// Whether a ranged attacker standing at p has a clear line to the shooting goal.
int shootGoal(Point2 p)
{
    Point3 *g = &shootGoalP;
    float dx = p.x - g->x;
    float dy = p.y - g->y;
    if (shootGoalRange2 < dx * dx + dy * dy)
        return 0;
    Point3 from;
    Point3 dir;
    Point3 *pd = &dir;
    from.x = p.x;
    from.y = p.y;
    from.z = shootGoalZ;
    pd->x = g->x - p.x;
    dir.y = g->y - p.y;
    dir.z = 0.0f;
    return D_0048002C < worldHitscanWithObjects(shootGoalWorld, from, dir, 1200.0f, shootGoalIgnore, 0, 0, 0);
}

// The opposite test: true when the goal cannot be shot at from p.
int noShootGoal(Point2 p)
{
    Point3 *g = &shootGoalP;
    float dx = p.x - g->x;
    float dy = p.y - g->y;
    if (shootGoalRange2 < dx * dx + dy * dy)
        return 1;
    Point3 from;
    Point3 dir;
    Point3 *pd = &dir;
    from.x = p.x;
    from.y = p.y;
    from.z = shootGoalZ;
    pd->x = g->x - p.x;
    dir.y = g->y - p.y;
    dir.z = 0.0f;
    return worldHitscan(shootGoalWorld, from, dir, 1200.0f, 0) < D_00480030;
}

// --- netPlayerIsConnected (main/GameObject; NetPartner as for netDisconnectPlayer above). Matched by luck in
// gameobject.cpp: the pooled-name hashing changes with the text before it.
extern char netNetworkMode;

int netPlayerIsConnected(int i)
{
    if (!netNetworkMode)
        return 1;
    if (i >= nmPartners)
        return 0;
    NetPartner *p = &partners[i];
    return p->disconnected == 0;
}

// --- P_UpdateParticleType (main/ParticleDef). The 0x40-byte descriptor block copy makes cc1plus ICE
// (reload_cse_simplify_operands / final_scan_insn) depending on the text before it in particledef.cpp.
struct ParticleDef {
    int kind;
    int f04;
    char pad[0x98 - 8];
};
struct ParticleDefHead {
    char b[0x50];
};
struct ParticleDesc {
    char b[0x40];
};
extern ParticleDesc descList[32];
extern "C" int memcmp(const void *a, const void *b, unsigned int n);
void setParticleDef(ParticleDef *def, int a, int b, int c, int d, int e, int f, int g, int h, float x, float y, float z,
                    int i, int j, int k, void (*fn)(void *));

// Redefines a particle type and, when the definition changed, refreshes its descriptor.
void P_UpdateParticleType(ParticleDef *def, int a, int b, int c, int d, int e, int f, int g, int h, float x, float y,
                          float z, int i, int j, int k, void (*fn)(void *))
{
    ParticleDefHead save = *(ParticleDefHead *)def;
    setParticleDef(def, a, b, c, d, e, f, g, h, x, y, z, i, j, k, fn);
    if (def->f04 != -1) {
        if (memcmp(&save, def, 0x50) != 0)
            descList[def->f04] = *(ParticleDesc *)((char *)def + 0x10);
    }
}

// --- playerAmmoRemaining (main/Player). Layout dependent in player.cpp (fragile.py: differs in 6 of 8 layouts).
struct AmmoItemEntry {
    char pad00[0x1C];
    char armorKind;             // 0x1C
};
struct AmmoSlot {               // PlayerGold::InvEntry
    char pad00[8];
    AmmoItemEntry *entry;       // 0x08
    short quantity;             // 0x0C
    char pad0E[0x3A];
};
struct HudCreature;
struct AmmoPlayer {             // PlayerGold: 0x5DB0 bytes, the inventory view starts at 0x140
    char name[0xAC];            // 0x00
    float hp;                   // 0xAC
    char padB0[0x140 - 0xB0];
    AmmoSlot slots[(0x5570 - 0x140) / 0x48];
    char pad[(0x5570 - 0x140) % 0x48];
    HudCreature *creature;      // 0x5570
    char pad5574[0x5C1E - 0x5574];
    signed char animSet;        // 0x5C1E: which group of 13 animations the player uses (the weapon style)
    char pad5C1F[0x5DA0 - 0x5C1F];
    unsigned char f5DA0;        // 0x5DA0: frames the controls stay blanked after the player left a menu
    char pad5DA1[0x5DB0 - 0x5DA1];
};
extern AmmoPlayer player[];

// How many arrows or bolts player `p` carries in the first ammunition item of the first inventory page, 0 when there is none.
int playerAmmoRemaining(int p)
{
    AmmoSlot *s = player[p].slots;
    for (int i = 0; i < 64; i++, s++) {
        if (s->entry && s->entry->armorKind == 8)
            return s->quantity;
    }
    return 0;
}

// --- playerLogInventory (main/Player). Layout dependent in player.cpp (fragile.py: differs in 7 of 8 layouts).
// What retail's debug log left: a walk over the items of the three inventory pages that prints nothing. The counters are
// reached through a pointer to the first page's `used` (0x1348 into the player), stepping a page (0x1208 bytes) at a time.
void playerLogInventory(int p)
{
    int *used = (int *)((char *)player[p].slots + 0x1208);
    for (int n = 2; n >= 0; n--, used += 0x1208 / 4) {
        for (int i = 0; i < *used; i++) {
        }
    }
}

// --- getMoveDir (main/ShopDaemon). Layout dependent in shopdaemon.cpp: the header edits of the Player unit changed how it
// compiles there (the pad bits are loaded once into a register here, reloaded per test there).
struct MovePad {                // pad (0x58 bytes)
    char pad00[8];
    int buttons;                // 0x08
    char pad0C[0x14 - 0x0C];
    float leftX;                // 0x14
    float leftY;                // 0x18
    char pad1C[0x58 - 0x1C];
};
struct screenStruct {
    int f00;                    // 0x00: where the screen is drawn
    int f04;
    char pad08[0x14 - 0x08];
    int f14;                    // 0x14: the move in progress
    int f18;                    // 0x18: cursor column
    int f1C;                    // 0x1C: cursor row
    char pad20[0x28 - 0x20];
    int f28;                    // 0x28: first row shown of the item grid
    char pad2C[0x44 - 0x2C];
    float f44;                  // 0x44: the mouse cursor
    float f48;
};
extern MovePad netLocalPad[4];

// Starts a cursor move of the shop screen from a player's pad (right 1, left -1, down 4, up 2) when none is in progress and
// the cursor has room to go that way; returns the direction in progress.
int getMoveDir(int p, int rows, int cols, screenStruct *s)
{
    if ((netLocalPad[p].buttons & 0x4000) || (netLocalPad[p].buttons & 0x200000)) {
        if (s->f14 == 0 && s->f18 <= cols - 2)
            s->f14 = 1;
    } else if ((netLocalPad[p].buttons & 0x1000) || (netLocalPad[p].buttons & 0x100000)) {
        if (s->f14 == 0 && s->f18 > 0)
            s->f14 = -1;
    } else if ((netLocalPad[p].buttons & 0x2000) || (netLocalPad[p].buttons & 0x800000)) {
        if (s->f14 == 0 && s->f1C < rows - 1)
            s->f14 = 4;
    } else if ((netLocalPad[p].buttons & 0x8000) || (netLocalPad[p].buttons & 0x400000)) {
        if (s->f14 == 0 && s->f1C > 0)
            s->f14 = 2;
    }
    return s->f14;
}

// --- displayWeight (main/ShopDaemon). Layout dependent in shopdaemon.cpp (follows getMoveDir above, which moved out of it).
struct _texture;
struct Font;
struct playerStruct {           // PlayerGold
    char pad00[0x134];
    float weight;               // 0x134: carried weight
    float maxWeight;            // 0x138: what can be carried
};
extern _texture *scaleTex[];            // the weight scale's bar, one per 14 percent
extern const char D_00484950[];         // "%.1f/%d"
extern Font *smallFont;
extern "C" int sprintf(char *dst, const char *fmt, ...);
void textureDrawColor(_texture *tex, int x, int y, int z, unsigned int color);
void fontStart(Font *font, int a, unsigned int color, int b);
void fontEnd();
int fontStringSize(Font *f, char *text, int arg);
void fontPrint(int x, int y, char *text, int color);

// Draws the carried weight: a bar that fills in steps of 14 percent (the 7th for everything above) and "weight/max" at its
// right edge.
void displayWeight(playerStruct *p, screenStruct *s)
{
    char text[0x10];
    int step = (int)(p->weight / p->maxWeight * 100.0f) / 14;
    if (step > 5)
        step = 6;
    textureDrawColor(scaleTex[step], s->f00 + 8, s->f04 + 4, 1, 0x80808080);
    fontStart(smallFont, 1, 0x80323C3C, -1);
    int max = (int)p->maxWeight;
    sprintf(text, D_00484950, (double)p->weight, max);
    fontPrint(s->f00 - fontStringSize(smallFont, text, 100000) + 0x7F, s->f04 + 0x11, text, 100000);
    fontEnd();
}

// --- Player::playerDrawWeaponEffects (main/Player). Layout dependent in player.cpp (fragile.py: differs in 6 of 8 layouts).
struct _modelHeader;
struct animComponent {          // a playing animation (0x20 bytes)
    char pad00[0x10];
    float f10;                  // 0x10: 1.0 when added
    float f14;                  // 0x14: 0.0 when added
    char pad18[0x20 - 0x18];
};
struct AnimationState {
    char pad00[4];
    char count;                 // 0x04: slots in use
    char pad05[3];
    animComponent slots[1];     // 0x08; the derived states continue this array
};
struct Matrix34;
struct fxWeaponState;
struct ArmorCache {
    char pad00[0x58];
};
extern ArmorCache cache_007CB770[10][4];
struct item {
    struct itemTableEntry {
        char pad00[0x30];
        char *texture;          // 0x30: picture name (empty: use globalItem[proxyMeshId])
        short proxyMeshId;      // 0x34
    };
    struct globalItemEntry {
        char pad00[8];
        void *resource0;        // 0x08
        void *resource1;        // 0x0C
    };
    struct description {
        itemTableEntry *entry;  // 0x00
    };
    static void getPicName(char *out, int size, description *d);
    static globalItemEntry globalItem[];
    static void makeRandomPotion(description *d);
    static void create(char *name, description *d, int rarity, int named);
};
struct WeaponPlayer {           // PlayerGold
    char pad00[0x54];
    int texIndex;               // 0x54
    char pad58[0x55C8 - 0x58];
    item::description *weaponSets[4];   // 0x55C8: the held items of each weapon set, indexed by weaponSet
    char pad55D8[0x5C14 - 0x55D8];
    signed char weaponSet;      // 0x5C14
    char pad5C18[0x5DB0 - 0x5C18];
};
class Player {
public:
    char pad00[0x0C];
    unsigned int flags;         // 0x0C
    Point3 pos;                 // 0x10
    char pad1C[0x38 - 0x1C];
    short heading;              // 0x38
    char pad3A[0x120 - 0x3A];
    AnimationState animation;   // 0x120
    char pad148[0x3C0 - 0x148];
    int slot;                   // 0x3C0
    char pad3C4[0x453 - 0x3C4];
    char idling;                // 0x453
    char pad454[0x534 - 0x454];
    _modelHeader *modelHeader;  // 0x534
    char pad538[0x578 - 0x538];
    int f578;                   // 0x578
    void playerDrawWeaponEffects(float f);
    void playerDamageHandler();
    void playerPlayRandomIdle();
};
extern int gamePlayersPresent;
extern char netPredictionFastForward;
int netPlayerIsLocal(int player);
int inventoryItemCheckSlot(int p, item::description *d);
void cacheEquipment(char *name, ArmorCache *c, _modelHeader **model, _texture **tex);
void fxRunWeapon(item::description *d, _modelHeader *m, fxWeaponState *st, Point3 at, short heading, _modelHeader *m2,
                 AnimationState *a, float f0, int i0, int i1, float f1, Matrix34 *mat);

// Gets the model and texture of the weapon `d` from the cache slot `cache` (loading it), or the proxy model of its item.
static inline void loadWeaponModel(WeaponPlayer *g, item::description *d, ArmorCache *cache, _modelHeader **model,
                                   _texture **tex)
{
    char name[0x80];
    int texIndex = g->texIndex;
    if (!gamePlayersPresent) {
        *model = 0;
        *tex = 0;
    } else if (d->entry->texture) {
        item::getPicName(name, texIndex, d);
        name[strlen(name) - 4] = 0;
        cacheEquipment(name, cache, model, tex);
    } else {
        *model = (_modelHeader *)item::globalItem[d->entry->proxyMeshId].resource0;
        *tex = (_texture *)item::globalItem[d->entry->proxyMeshId].resource1;
    }
}

// Draws the effects of the weapons the player holds: the one of the active weapon set and the one in the second hand, each
// with the model cached for the slot (0, 1 or 2) it is worn in. Not for a local player of a network game that is not
// being predicted. `model`/`tex` are locals of the function that the three slots fill through the helper (retail reads them
// straight from the stack), and the helper reads texIndex into a local before testing gamePlayersPresent (retail loads it
// ahead of that test in every slot).
void Player::playerDrawWeaponEffects(float f)
{
    Player *self = this;
    if (netNetworkMode && netPlayerIsLocal(self->slot)) {
        if (!(self->flags & 0x20000) || netPredictionFastForward)
            return;
    }
    WeaponPlayer *g = (WeaponPlayer *)&player[self->slot];
    for (int hand = 0; hand < 2; hand++) {
        item::description *d = hand ? g->weaponSets[2] : g->weaponSets[g->weaponSet];
        if (!d)
            continue;
        _modelHeader *model;
        _texture *tex;
        int where = inventoryItemCheckSlot(self->slot, d);
        if (where == 0) {
            loadWeaponModel(g, d, &cache_007CB770[7][self->slot], &model, &tex);
            fxRunWeapon(d, model, (fxWeaponState *)((char *)g + 0x5C20), self->pos, self->heading, self->modelHeader,
                        &self->animation, f, self->f578 == 1 || self->f578 == 6, 0, 1.0f, 0);
        }
        if (where == 1) {
            loadWeaponModel(g, d, &cache_007CB770[8][self->slot], &model, &tex);
            fxRunWeapon(d, model, (fxWeaponState *)((char *)g + 0x5C60), self->pos, self->heading, self->modelHeader,
                        &self->animation, f, self->f578 == 1 || self->f578 == 6, 1, 1.0f, 0);
        }
        if (where == 2) {
            loadWeaponModel(g, d, &cache_007CB770[6][self->slot], &model, &tex);
            fxRunWeapon(d, model, (fxWeaponState *)((char *)g + 0x5C20), self->pos, self->heading, self->modelHeader,
                        &self->animation, f, self->f578 == 1 || self->f578 == 6, 0, 1.0f, 0);
        }
    }
}

// --- shopRunMouseLogic (main/ShopDaemon). Layout dependent in shopdaemon.cpp (7 of 8 layouts; the Camera/GutChunk header edits
// broke it there).
extern int gameControlPaused;
extern char multiHelpMessageOn[4];
extern int shopDisableMouse[2];
extern int hideAbilityAdjustMouse[2];
extern MovePad zeroPad_007D03E8;        // a pad with nothing pressed

// Moves the shop's mouse cursor with the stick of the player's pad (keeping it on the screen's half) and scrolls the item grid
// (its first row, `f28`, up to `last`) when the cursor reaches the top or the bottom of the screen.
void shopRunMouseLogic(int p, int side, screenStruct *s, int last)
{
    MovePad *pd;
    if (gameControlPaused)
        pd = &zeroPad_007D03E8;
    else
        pd = &netLocalPad[p];
    if (!multiHelpMessageOn[p]) {
        if (!shopDisableMouse[side] && !hideAbilityAdjustMouse[side]) {
            s->f44 += pd->leftX * 5.594952f;
            s->f48 += pd->leftY * 5.594952f;
        }
        if (s->f44 < (float)s->f00)
            s->f44 = (float)s->f00;
        if ((float)(s->f00 + 0x140) < s->f44)
            s->f44 = (float)(s->f00 + 0x140);
        if (s->f48 < 0.0f)
            s->f48 = 0.0f;
        if (s->f48 > 428.0f)
            s->f48 = 428.0f;
        if (380.79996f < s->f48)
            s->f28 += 2;
        if (425.6f < s->f48)
            s->f28 += 2;
        if (s->f48 < 112.0f)
            s->f28 -= 2;
        if (s->f48 < 22.399998f)
            s->f28 -= 2;
        if (s->f28 < 0)
            s->f28 = 0;
        if (last < s->f28)
            s->f28 = last;
    }
}

// --- item::makeRandomPotion (main/item). Layout dependent in item.cpp: any new method declared in gameobject.h changed how its
// tables are addressed there.
extern const char D_0045E440[];  // "leshealingpotion"
extern const char D_0045E458[];  // "smallhealpotion"
extern const char D_0045E468[];  // "minorhealpotion"
extern const char D_0045E478[];  // "healingpotion"
extern const char D_0045E488[];  // "largehealpotion"
extern const char D_0045E4A8[];  // "greathealpotion"
extern const char D_0045E4C8[];  // "exhealingpotion"
extern const char D_0045E4D8[];  // "gianthealpotion"
extern const char D_0045E4F8[];  // "fullhealpotion"
extern const char D_0045E518[];  // "lesrejuvpotion"
extern const char D_0045E528[];  // "smallrejuvpotion"
extern const char D_0045E540[];  // "minorrejuvpotion"
extern const char D_0045E558[];  // "rejuvpotion"
extern const char D_0045E578[];  // "largerejuvpotion"
extern const char D_0045E5A0[];  // "greatrejuvpotion"
extern const char D_0045E5D0[];  // "exrejuvpotion"
extern const char D_0045E5F0[];  // "giantrejuvpotion"
extern const char D_0045E618[];  // "fullrejuvpotion"
extern const char D_0045E640[];  // "recallpotion"
extern const float D_0047FB38;  // difficulty weight
extern const float D_0047FB3C;  // mana roll scale
extern const float D_0047FB40;  // health roll scale
extern int gameDifficulty;
extern float worldDifficulty;
extern unsigned int syncRandState;

static inline int syncRand()
{
    syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
    return syncRandState >> 16;
}

// The potion names by strength, as retail data: GCC numbers function-local statics by declaration count, so
// the headers must not decide their names.
static char *manaPotions[9] asm("manaPotions.1170") = {
    (char *)D_0045E618, (char *)D_0045E5F0, (char *)D_0045E5D0,
    (char *)D_0045E5A0, (char *)D_0045E578, (char *)D_0045E558,
    (char *)D_0045E540, (char *)D_0045E528, (char *)D_0045E518
};
static char *healthPotions[9] asm("healthPotions.1171") = {
    (char *)D_0045E4F8, (char *)D_0045E4D8, (char *)D_0045E4C8,
    (char *)D_0045E4A8, (char *)D_0045E488, (char *)D_0045E478,
    (char *)D_0045E468, (char *)D_0045E458, (char *)D_0045E440
};

// Picks a random potion for a drop: mana, health or (rarely) recall, with the
// strength depending on the world and game difficulty.
void item::makeRandomPotion(description *d)
{
    float diff = worldDifficulty * D_0047FB38;
    int roll = syncRand();
    float f;

    if (roll <= 0x8C9F) {
        f = syncRand() * 0.0000152587890625f * D_0047FB3C + diff;
        if (f <= 1.0f)
            create(manaPotions[11 - gameDifficulty * 3], d, -1, 0);
        else if (f <= 2.0f)
            create(manaPotions[10 - gameDifficulty * 3], d, -1, 0);
        else
            create(manaPotions[9 - gameDifficulty * 3], d, -1, 0);
    } else if (roll <= 0xEA5F) {
        f = syncRand() * 0.0000152587890625f * D_0047FB40 + diff;
        if (f <= 1.0f)
            create(healthPotions[11 - gameDifficulty * 3], d, -1, 0);
        else if (f <= 2.0f)
            create(healthPotions[10 - gameDifficulty * 3], d, -1, 0);
        else
            create(healthPotions[9 - gameDifficulty * 3], d, -1, 0);
    } else {
        create((char *)D_0045E640, d, -1, 0);
    }
}

// --- hudMsgCallback (main/hudMsgCallback). Layout dependent in hudmsgcallback.cpp: its jump table is addressed differently
// whenever gameobject.h gains a declaration (the Savepoint class comes from there).
struct Savepoint {
    void saveActivate();
};
struct HudCreature {                    // Creature
    char pad00[0x0C];
    unsigned int flags;                 // 0x0C
    char pad10[0x48 - 0x10];
    virtual ~HudCreature();             // 0x08
    virtual void msg_hurt(float damage, void *from, int kind);      // 0x10
};
extern const char D_0046A590[];         // "MSG RECV:  Set player %d to busy=%d, countdown=%d\n"
extern const char D_0046A5C8[];         // "netMessagePlayerExit"
extern char levelName[];
extern char recallOn;
extern int gamePause;
extern char particlesPaused;
extern "C" void scePrintf(const char *fmt, ...);
void hudAssignQuickSpell(int p, int slot, int spell);
void hudAssignSpellBookSpell(int p, int slot, int kind, long spell);
void netBlankControllerButtons(int p, int a, int b);
int DLG_Active(void);
void debugRecall(int n);
void gameNetKick(int p);
void ustrcpy(unsigned short *dst, char *src);
void ustrcat(unsigned short *dst, unsigned short *src);
unsigned short *textGetString(char *name);
void hudSetInfoMessage(unsigned short *text, int frames, int p, char always);
void netDisconnectPlayer(int p);
void debugClearStartMenu(void);
int soundGetStreamPlayStatus(int stream);
void soundFadeStream(int stream);

// Reads a value of type T from the message and steps over it.
#define MSG_READ(T) (*(T *)(p += sizeof(T), p - sizeof(T)))

// The HUD messages: 0 quick spell, 1 spell book spell, 2 a player is busy in a menu (its controls are blanked for a moment
// when it stops being), 3 recall, 4 a savepoint is activated, 5 a player leaves, 6 a new level name.
void hudMsgCallback(unsigned char *p, int n)
{
    switch (MSG_READ(signed char)) {
    case 0: {
        int a = MSG_READ(signed char);
        int b = MSG_READ(signed char);
        int c = MSG_READ(signed char);
        hudAssignQuickSpell(a, b, c);
        break;
    }
    case 1: {
        int pl = MSG_READ(signed char);
        int slot = MSG_READ(signed char);
        p++;
        int kind = MSG_READ(int);
        long spell = MSG_READ(long);
        hudAssignSpellBookSpell(pl, slot, kind, spell);
        break;
    }
    case 2: {
        int pl = MSG_READ(signed char);
        int busy = *(signed char *)p;
        scePrintf(D_0046A590, pl, busy, player[pl].f5DA0);
        HudCreature *c = player[pl].creature;
        if (c) {
            if (busy) {
                c->flags |= 0x400000;
                player[pl].f5DA0 = 0;
                if (busy >= 2)
                    player[pl].creature->flags |= 0x800000;
            } else {
                netBlankControllerButtons(pl, 0x3C, 0xF0);
                player[pl].f5DA0 = 10;
                player[pl].creature->flags &= ~0x800000;
            }
        }
        break;
    }
    case 3:
        if (!DLG_Active()) {
            debugRecall(*(signed char *)p);
            if (recallOn)
                gameNetKick(0);
        }
        break;
    case 4:
        ((Savepoint *)*(int *)(p + 3))->saveActivate();
        break;
    case 5: {
        int pl = *(signed char *)p;
        if (!netPlayerIsLocal(pl)) {
            HudCreature *c = player[pl].creature;
            if (c) {
                c->flags &= ~0x400000;
                if (player[pl].hp > 0.0f) {
                    c->msg_hurt(100000000.0f, 0, 0x20000040);
                    ((Player *)player[pl].creature)->playerDamageHandler();
                }
            }
            unsigned short text[0x100];
            ustrcpy(text, player[pl].name);
            ustrcat(text, textGetString((char *)D_0046A5C8));
            hudSetInfoMessage(text, 300, -1, 0);
            netDisconnectPlayer(pl);
        }
        break;
    }
    case 6:
        strcpy(levelName, (char *)p);
        levelName[0x50] = -1;
        debugClearStartMenu();
        gameControlPaused = 0x3C;
        gamePause = 0;
        particlesPaused = 0;
        if (soundGetStreamPlayStatus(0) & 0x40)
            soundFadeStream(0);
        break;
    }
}

// --- compareStatePackets (main/GameObject: it was first in gameobject.cpp, and moved here when naming CloudGiant's methods in
// creature.h moved the text before it)
struct statePacket {
    int active;                 // 0x0
    int pad04;
    int frame;                  // 0x8
};
struct NetPartnerSync {
    char pad0000[0x44D7];
    char f44D7;                 // 0x44D7: state packet mismatch seen
    char pad44D8[0x44E0 - 0x44D8];
};
extern char MC_Debug;
extern int megatileSeed;
extern int megatileRot;
extern unsigned int eRandState;
extern const char D_004608A0[];         // "Out of sync (seed=%08x:%d)\n"
void engineSetScreenColor(int r, int g, int b, int a);

void compareStatePackets(statePacket *a, statePacket *b, int idx)
{
    if (a->active != 0 && a->frame != b->frame) {
        if (MC_Debug) {
            char buf[80];
            unsigned short wbuf[80];
            sprintf(buf, D_004608A0, megatileSeed, megatileRot);
            ustrcpy(wbuf, buf);
            hudSetInfoMessage(wbuf, 300, -1, 0);
            eRandState = eRandState * 1664525 + 1013904223;
            int r = (eRandState >> 16) & 0xff;
            eRandState = eRandState * 1664525 + 1013904223;
            int g = (eRandState >> 16) & 0xff;
            eRandState = eRandState * 1664525 + 1013904223;
            int bl = (eRandState >> 16) & 0xff;
            engineSetScreenColor(r, g, bl, 128);
        }
        ((NetPartnerSync *)partners)[idx].f44D7 = 1;
    }
}

// --- showCoords (main/debugRecall). Moved here: naming CloudGiant::setState in creature.h changed the text it compiles after.
struct CoordCreature {          // Creature
    char pad00[0x10];
    Point3 pos;                 // 0x10
};
struct MegatileRoot;
struct _worldHeader {
    char pad00[0x70];
    MegatileRoot *megatiled;    // 0x70: non-zero for a world built from megatiles
};
extern MovePad pad[4];
extern _worldHeader *world;
extern int nmPlayers;
extern int validLocalPlayer;
extern const char D_00463DE8[];     // "x:%d y:%d -- Mega %d, %d"
extern const char D_00463E08[];     // "x:%d y:%d"
extern const char D_00463E18[];     // "Build: %s,  %s\n"
extern const char D_00463E28[];     // "Dec 30 2003"
extern const char D_00463E38[];     // "18:58:39"
extern const char D_00463E48[];     // "Megatile seed %08x:%d\n"
Point3 getMegatileOriginalPosition(Point3 at);
void fontPrintCentered(int x, int y, char *text, int color);

// A float rounded to the nearest integer, halves away from zero.
inline int roundToInt(float f)
{
    return (int)(f >= 0.0f ? f + 0.5f : f - 0.5f);
}

// The debug overlay: where the local player stands (and which megatile that is), and the build date.
void showCoords(void)
{
    if (validLocalPlayer < 0 || validLocalPlayer >= nmPlayers)
        return;
    char buf[256];
    CoordCreature *c = (CoordCreature *)player[validLocalPlayer].creature;
    if (!c)
        return;
    Point3 pos = c->pos;
    if (pad[1].buttons & 2)     // the word at pad+0x60: bit 1 = the coordinate display is off
        return;
    fontStart(smallFont, 7, 0x80404040, -1);
    if (world->megatiled) {
        Point3 mega = getMegatileOriginalPosition(pos);
        sprintf(buf, D_00463DE8, roundToInt(pos.x), roundToInt(pos.y), roundToInt(mega.x), roundToInt(mega.y));
    } else {
        sprintf(buf, D_00463E08, roundToInt(pos.x), roundToInt(pos.y));
    }
    fontPrintCentered(0x140, 10, buf, 10000);
    sprintf(buf, D_00463E18, D_00463E28, D_00463E38);
    fontPrintCentered(0x140, 0x1A, buf, 10000);
    if (world->megatiled) {
        sprintf(buf, D_00463E48, megatileSeed, megatileRot);
        fontPrintCentered(0x140, 0x28, buf, 10000);
    }
    fontEnd();
}

// --- Player::playerPlayRandomIdle (main/Player). Moved here: naming CloudGiant::setState in creature.h changed the text it
// compiles after (the declaration's parameter name decides whether it or Player::msg_hurt matches).
struct AnimationHeader;
struct IdleResourceMap {
    int id;                     // the lump's name
    void *anim;
};
struct IdleCreature {           // Creature
    char pad00[0x24];
    IdleResourceMap *resources; // 0x24
};
extern unsigned int syncRandState;
extern const float D_00480524;
extern const float D_00480528;
extern const char D_00464B48[];         // "dhs_idled.anm"
extern const char D_00464B58[];         // "dha_idled.anm"
extern const char D_00464B68[];         // "l_idled.anm"
extern const char D_00464B78[];         // "b_idled.anm"
extern const char D_004662C8[];         // "nw_idled.anm"
extern const char D_00464B88[];         // "dw_idled.anm"
extern const char D_00464B98[];         // "ohw_idled.anm"
void *lumpFindResource(char *lump, char *name);
void animAddTransitionTo(AnimationState *a, AnimationHeader *h, float t, int mode);
inline float sqrtf(float x) { return __builtin_sqrtf(x); }

// Moving the stick during an idle animation ends it and gives the extra slots their blend weights back; otherwise, with all
// four animation slots in use, now and then (226 in 65536 frames) starts an idle animation of the weapon style. As retail
// tests it, that also happens while the player moves, as long as no idle animation is playing.
void Player::playerPlayRandomIdle()
{
    MovePad *p = &pad[slot];

    if (D_00480524 < sqrtf(p->leftX * p->leftX + p->leftY * p->leftY) && idling) {
        idling = 0;
        for (int i = 4; i <= animation.count - 1; i++) {
            animation.slots[i].f10 = 1.0f;
            animation.slots[i].f14 = D_00480528;
        }
    } else if (animation.count == 4) {
        if (syncRand() % 0x10000 < 0xE2 && !idling) {
            int set = player[slot].animSet;
            if (set == 1)
                animAddTransitionTo(&animation,
                                    (AnimationHeader *)lumpFindResource(
                                        (char *)((IdleCreature *)player[slot].creature)->resources->id, (char *)D_00464B48),
                                    0.5f, 1);
            else if (set == 2)
                animAddTransitionTo(&animation,
                                    (AnimationHeader *)lumpFindResource(
                                        (char *)((IdleCreature *)player[slot].creature)->resources->id, (char *)D_00464B58),
                                    0.5f, 1);
            else if (set == 3)
                animAddTransitionTo(&animation,
                                    (AnimationHeader *)lumpFindResource(
                                        (char *)((IdleCreature *)player[slot].creature)->resources->id, (char *)D_00464B68),
                                    0.5f, 1);
            else if (set == 4)
                animAddTransitionTo(&animation,
                                    (AnimationHeader *)lumpFindResource(
                                        (char *)((IdleCreature *)player[slot].creature)->resources->id, (char *)D_00464B78),
                                    0.5f, 1);
            else if (set == 5)
                animAddTransitionTo(&animation,
                                    (AnimationHeader *)lumpFindResource(
                                        (char *)((IdleCreature *)player[slot].creature)->resources->id, (char *)D_004662C8),
                                    0.5f, 1);
            else if (set == 7)
                animAddTransitionTo(&animation,
                                    (AnimationHeader *)lumpFindResource(
                                        (char *)((IdleCreature *)player[slot].creature)->resources->id, (char *)D_00464B88),
                                    0.5f, 1);
            else
                animAddTransitionTo(&animation,
                                    (AnimationHeader *)lumpFindResource(
                                        (char *)((IdleCreature *)player[slot].creature)->resources->id, (char *)D_00464B98),
                                    0.5f, 1);
            idling = 1;
        }
    }
}

// --- netPlayerIsLocal (main/GameObject; NetPartner seen through its isLocal flag, the same 0x44E0 bytes)
struct NetPartnerFlags {
    char pad0000[0x44D4];
    char isLocal;               // 0x44D4
    char pad44D5[0x44E0 - 0x44D5];
};

int netPlayerIsLocal(int i)
{
    if (i >= nmPartners)
        return 1;
    NetPartnerFlags *p = (NetPartnerFlags *)partners + i;
    return p->isLocal;
}

// --- objectUpdateInGrid (main/GameObject; the grid cell lists, and the object seen through its grid node, flags and
// position, as in gameobject.h)
struct GridNode {
    GridNode *next;             // 0x00
    GridNode *prev;             // 0x04: previous node, or the cell's head
    GridNode *partner;          // 0x08
};
struct GridHead {
    GridNode *first;
};
struct GridObject {
    char pad00[8];
    GridNode *gridNode;         // 0x08
    int flags;                  // 0x0C
    float x;                    // 0x10
    float y;                    // 0x14
};
extern GridHead objectGrid[120][120];
extern GridHead ghostObjectGrid[120][120];
extern GridHead offTheGrid_00486890;

void objectUpdateInGrid(GameObject *o)
{
    GridObject *obj = (GridObject *)o;
    GridNode *n = obj->gridNode->partner;
    n->prev->next = n->next;
    if (n->next)
        n->next->prev = n->prev;
    int x = ((int)obj->x + 0x3C00) >> 8;
    int y = ((int)obj->y + 0x3C00) >> 8;
    GridHead *head;
    if (x >= 0 && x < 120 && y >= 0 && y < 120) {
        if (obj->flags & 0x800)
            head = &ghostObjectGrid[y][x];
        else
            head = &objectGrid[y][x];
    } else {
        head = &offTheGrid_00486890;
    }
    n->next = head->first;
    n->prev = (GridNode *)head;
    head->first = n;
    if (n->next)
        n->next->prev = n;
}

// --- objectAddToGrid (main/GameObject)
void objectAddToGrid(GameObject *o)
{
    GridObject *obj = (GridObject *)o;
    int x = ((int)obj->x + 0x3C00) >> 8;
    int y = ((int)obj->y + 0x3C00) >> 8;
    GridHead *head;
    if (!(obj->flags & 2) && x >= 0 && x < 120 && y >= 0 && y < 120) {
        if (obj->flags & 0x800)
            head = &ghostObjectGrid[y][x];
        else
            head = &objectGrid[y][x];
    } else {
        head = &offTheGrid_00486890;
    }
    listOnewayLink((ListHead *)head, (ListHead *)&obj->gridNode, o);
}

// --- strticmp (main/Prop): its loop shape changed with every new name in creature.h
#define tolower(c) ({ __typeof__(c) __x = (c); isupper(__x) ? (__x - 'A' + 'a') : __x; })

// Case-insensitive match of `b` against the start of `a` (stops at the end of b): 0 when equal so far, 1 otherwise.
int strticmp(const char *a, const char *b)
{
    while (*b) {
        int c = *a++;
        int d = *b++;
        if (tolower(c) != tolower(d))
            return 1;
    }
    return 0;
}

// --- peerMsg (main/GameObject): its launchPeers address moved with new names in monsters.h and gameobject.h
struct PeerPacket {
    int peer;
    int word1;
    int word2;
    char data[500];
};

void peerMsg(int a, int b, sceInetAddress *addr, int port, char *data, int len)
{
    PeerPacket pkt;
    pkt.word1 = a;
    pkt.word2 = b;
    int outLen = 0;
    pkt.peer = launchPeers[netGameLaunchInfo.peerIndex].id;
    if (len != 0 && data != 0)
        memcpy(pkt.data, data, len);
    sceInetSendTo(cd_004F3E90, lnet_buf, udpLaunchConnection, &pkt, 512, &outLen, addr, port, 100);
}
