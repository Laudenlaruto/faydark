// Items: the item table, item descriptions (an instance of an item), random
// item generation and the inventory picture cache.
// Original translation unit: main/item (0x00100258-0x00108528).
#ifndef ITEM_H
#define ITEM_H

#include "resource.h"

struct Point3 {
    float x, y, z;
    Point3() {}
    Point3(float ax, float ay, float az) { x = ax; y = ay; z = az; }
#ifdef POINT3_MEMBER_OPERATORS          // spellwizardbeamrun.cpp; the functions of vec.h everywhere else
    Point3 operator-(const Point3 &b) const { return Point3(x - b.x, y - b.y, z - b.z); }
    Point3 operator+(const Point3 &b) const { return Point3(x + b.x, y + b.y, z + b.z); }
    Point3 operator*(float s) const { return Point3(x * s, y * s, z * s); }
#endif
};

// Glow drawn around a model (16 bytes).
struct HaloDef {
    char pad00[3];
    unsigned char r;            // 0x03
    float size;                 // 0x04
    char pad08[3];
    unsigned char g;            // 0x0B
    float fade;                 // 0x0C
};

void modelSetHalo(HaloDef *h, int n);

// A namespace in the original (no-argument functions mangle as `f__4itemv`).
namespace item {
    // One row of the item table (64 bytes).
    struct itemTableEntry {
        char *name;             // 0x00
        short level;            // 0x04
        char pad06[2];
        float weight;           // 0x08
        unsigned short quantity; // 0x0C: default stack size
        short damageMin;        // 0x0E
        short damageMax;        // 0x10
        char pad12[2];
        int price;              // 0x14: fixed price (0: computed by getValue)
        short armor;           // 0x18
        short attack;           // 0x1A
        char armorKind;         // 0x1C: armor slot / material
        char category;          // 0x1D: 0 weapon, 1 armor
        char weaponKind;        // 0x1E
        char pad1F;
        int flags;              // 0x20: bit 3 two-handed
        char pad24[4];
        long long flags2;       // 0x28: bit 16 excluded from combineables, bits 11-15 rarity, bit 35 combineable
        char *texture;          // 0x30: picture name (empty: use globalItem[proxyMeshId])
        short proxyMeshId;      // 0x34
        char pad36[2];
        void *shotAnim;         // 0x38: projectile animation (bows)
        char pad3C[4];
    };

    // Equipment resources looked up once by init().
    struct globalItemEntry {
        char *name0;
        char *name1;
        void *resource0;
        void *resource1;
    };

    // A magic attribute of an item instance (type 13 armor %, 35 attack %, 36 weight %, 14 ...);
    // the halfwords after `value` are further values read by some types (8 bytes).
    struct attribute {
        short type;             // -1: free slot
        short value;
        short v1;
        short v2;
    };

    // An item instance.
    struct description {
        itemTableEntry *entry;  // 0x00; an index into itemTable while packed
        short quantity;         // 0x04
        short pad06;
        // 0x08: bits 11-15 proxy mesh offset, bit 33 enchanted, bit 36 has proxy mesh offset
        long long flags;
        short pad10[4];         // 0x10
        short pad18[4];         // 0x18
        unsigned char prefix;   // 0x20: prefix index into prefixTable (0xFF none)
        unsigned char suffix;   // 0x21: suffix index into suffixTable (0xFF none)
        short pad22;
        attribute attributes[4]; // 0x24
        int pad44;

        description()
        {
            int i, j;
            for (i = 0; i < 4; i++)
                attributes[i].type = -1;
            prefix = -1;
            suffix = -1;
            for (j = 0; j < 4; j++) {
                pad10[j] = 0;
                pad18[j] = 0;
            }
        }

        bool compareToItem(description *other);
    };

    // An entry of a generated item list (0x48 bytes: the start of a description).
    struct listEntry {
        itemTableEntry *entry;  // 0x00
        short quantity;         // 0x04
        short pad06;
        long long flags;        // 0x08
        char pad10[0x38];
    };

    struct list {
        listEntry items[64];
        int count;              // 0x1200
    };

    struct pic {
        short id;
        unsigned short offset;  // 0x02: sector offset in piccache.dat
        unsigned short size;    // 0x04: size in sectors
        short width;            // 0x06
        short height;           // 0x08
    };

    struct picGroupInfo {
        pic *pics;
        char *name;
        int count;
    };

    // A slot of the inventory picture cache: a texture streamed from
    // piccache into 0x500-byte blocks of picBuffer.
    struct picCacheEntry {
        char name[64];          // empty: free slot
        short blocks[30];       // 0x40: picBuffer blocks, -1 terminated
        int lastUsed;           // 0x7C: drawFrameNm of the last getPic
        char texture[0x40];     // 0x80
    };

    // Header (0x40 bytes) at the start of a loaded picture; the texture data
    // follows at `data` and is moved into picBuffer blocks.
    struct picTexture {
        char pad00[6];
        unsigned short qwc;     // 0x06: texture data size in 16-byte units
        char pad08[2];
        short flags;            // 0x0A: set to -0x5805 once resident
        char pad0C[4];
        char *data;             // 0x10: the data: its offset from the header in the file; 0 once copied
        int *firstBlock;        // 0x14: first picBuffer block (chain through word 1)
        char pad18[0x28];
    };

    // Magic prefix (0x28 bytes) and suffix (0x14 bytes) table rows; only the text key is known.
    struct prefixEntry {
        char *name;             // 0x00
        short level;            // 0x04: lowest drop level
        signed char picVariantA; // 0x06: picture variant digit
        signed char picVariantB; // 0x07: picture variant digit (armor)
        signed char picVariantC; // 0x08: picture variant digit (enchanted weapons)
        char pad09[3];
        char *fileSuffix[3];    // 0x0C: text appended to the item's resource name, per category (0: none)
        long long itemMask;     // 0x18: flags2 bits an item needs (0: any item)
        int flagMask;           // 0x20: flags bits an item needs (0: no condition)
        char pad24[4];
    };
    struct suffixEntry {
        char *name;             // 0x00
        short level;            // 0x04: lowest drop level
        char pad06[2];
        char *fileSuffix[3];    // 0x08: as in prefixEntry
    };
    extern prefixEntry prefixTable[];
    extern suffixEntry suffixTable[];
    unsigned short *getName(description *d, int full);

    extern itemTableEntry itemTable[];
    extern itemTableEntry namedItemTable[];
    extern globalItemEntry globalItem[];
    extern int *picLumpHeader;  // piccache.hdr: group count, then the groups
    // 0x00486800, which the build only knows as _fbss: GNU as never addresses a
    // symbol named _fbss through $gp, so this needs `_4item$picGroup` defined.
    extern picGroupInfo *picGroup;
    extern int nmPicGroups;
    extern char picsToLoad;
    extern int picInProgress;
    extern picCacheEntry picList[64];
    extern char picBuffer[256][0x500];
    extern char picLoadBuffer[];
    extern char picLoadFinished;
    void picProcess();

    pic *picFind(char *name);
    void picInit();
    int picKickOneOut();
    void picAdd(char *name);
    void *getPic(int size, description *d);
    void init();
    void createNamedList();
    void create(char *name, description *d, int rarity, int named);
    int getValue(description *d);
    float getWeight(description *d);
    int getArmorBonus(description *d);
    int getAttackBonus(description *d);
    void getDamageRange(description *d, int *lo, int *hi);
    void getDamageRangeAll(description *d, int *lo, int *hi, int all);
    float getDamageMultiplier(description *d);
    int getEnchantmentValue(description *d);
    int getWeaponType(itemTableEntry *e);
    int getArmorType(itemTableEntry *e);
    void setupHalo(description *d, float size);
    void dropItem(Point3 pos, char *name);
    void dropGold(Point3 pos, int amount);
    void dropTreasure(Point3 pos, int angle, float height, float scale, float goldScale, float goldChance,
                      float quality, float itemChance, char *kind, int extra);
    int findAndStripGender(unsigned short *s);
    unsigned short *getAttributeName(int id, char *key);
    extern int undEnable;       // 2 once an "und " prefix has been used
    void makeRandomPotion(description *d);
    int createRandom(description *out, int maxValue, int kind, int suffixMode, int level);
    int createNamedRandom(description *out, int maxValue, int kind, int level);
    int createRandomByDropLevel(description *out, short level, int unused);
    int createRandomCombineableItem(description *d, short maxLevel, char *kind);
    void createUniqueRandom(list *l, int level, int unused, int c);
    void pack(description *d);
    void unpack(description *d);
    void getPicName(char *out, int size, description *d);
    void getPicSize(int size, description *d, int *width, int *height);
    int getProxyMeshId(description *d);
    void getnthPipeString(const unsigned short *s, int n, unsigned short *out);
}

extern int drawFrameNm;
extern char language;
unsigned short *textGetString(char *name);
void usprintf(unsigned short *dst, unsigned short *fmt, float a, float b, float c, float d, float e, float f,
              float g, float h);
void ustrcpy(unsigned short *dst, unsigned short *src);
void ustrcpy(unsigned short *dst, char *src);
void ustrcat(unsigned short *dst, unsigned short *src);
void ustrcat(unsigned short *dst, char *src);
extern int gameDifficulty;
extern float worldDifficulty;
extern unsigned int syncRandState;

// Next 16-bit value of the synchronised random generator.
inline int syncRand()
{
    syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
    return syncRandState >> 16;
}
int ustrlen(unsigned short *s);

extern "C" int atoi(const char *);
extern "C" char *strcat(char *, const char *);
extern "C" char *strchr(const char *, int);
extern "C" char *strstr(const char *, const char *);
extern "C" int sscanf(const char *, const char *, ...);



// Potion names (makeRandomPotion)

// Cached picture `name`, or 0 (queued for loading) if it isn't in memory yet.
inline void *picGet(char *name)
{
    int i;
    for (i = 0; i < 64; i++)
        if (strcmp(name, item::picList[i].name) == 0)
            break;
    if (i == 64) {
        item::picAdd(name);
        return 0;
    }
    if (item::picList[i].blocks[0] < 0)
        return 0;
    item::picList[i].lastUsed = drawFrameNm;
    return item::picList[i].texture;
}

// Value of the item's magic attribute `type` (0 if it has none); inlined everywhere.
inline int getAttribute(item::description *d, int type)
{
    int i;
    for (i = 0; i < 4; i++)
        if (d->attributes[i].type == type)
            return d->attributes[i].value;
    return 0;
}

extern "C" float fabsf(float);

// *out = *in * s (an inlined Point3 operation, written through pointers).
inline void scaleTo(Point3 *out, const Point3 *in, float s)
{
    out->x = in->x * s;
    out->y = in->y * s;
    out->z = in->z * s;
}

// getEnchantmentValue, inlined into setupHalo.
inline int enchantLevel(item::description *d)
{
    int level = 0;
    if (d->flags & (1LL << 33))
        level = 7;
    return level;
}

// Float literals that cannot be built from a lui (still in the disassembled .lit4).
// getValue's weights, one per damage / price attribute (consecutive .sdata floats).
// item::create: the attribute tokens of an item name ("sword+firedamage3-9+mesh2")
extern "C" void *memset(void *, int, unsigned int);
extern "C" float powf(float, float);
// createRandom: rolls (multiples of 1/65536 scaled to 0..1) choosing the weapon / armor class
// dropTreasure: probabilities, as multiples of 1/65536 for comparing with a 16-bit roll
float gameTreasureRamp();
float gameItemTreasureRamp();

#endif
