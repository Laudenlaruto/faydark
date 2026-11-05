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
            for (i = 3; i >= 0; i--)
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
    // follows at dataOffset and is moved into picBuffer blocks.
    struct picTexture {
        char pad00[6];
        unsigned short qwc;     // 0x06: texture data size in 16-byte units
        char pad08[2];
        short flags;            // 0x0A: set to -0x5805 once resident
        char pad0C[4];
        int dataOffset;         // 0x10: byte offset of the data; 0 once copied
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
extern const char D_00483230[];  // "%s_name"
extern const char D_00483238[];  // " "
extern const char D_00483240[];  // "of"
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

extern const char D_00483258[];  // "circlet"
extern const char D_00483728[];
extern const char D_00483730[];
extern const char D_00483738[];
extern const char D_00483740[];
extern const char D_00483748[];
extern const char D_00483750[];
extern const char D_00483758[];
extern const char D_00483760[];
extern const char D_00483768[];
extern const char D_00483770[];
extern const char D_00483778[];  // "%s.tex"
extern const char D_00483780[];  // "%s"
extern const char D_00483788[];  // "+"
extern const char D_00483790[];  // "%s_%s"
extern const char D_00483798[];  // "%d.tex"
extern const char D_004837A0[];  // "1.tex"
extern const char D_00460640[];  // "%d%d.tex"
extern const char D_00460650[];  // "circlet1"
extern const char D_00460660[];  // "circlet1%d"
extern const char D_00460670[];  // "cloth1helmet6%d.tex"
extern const char D_00460688[];  // "circlet2"
extern const char D_00460698[];  // "circlet2%d"
extern const char D_004606A8[];  // "cloth2helmet6%d.tex"
extern const char D_004606C0[];  // "circlet3%d"
extern const char D_004606D0[];  // "cloth3helmet6%d.tex"


extern const char D_00454300[];  // "piccache.hdr"
extern const char D_00454310[];  // "picCache header"
extern const char D_00454320[];  // "piccache.dat"
extern const char D_00454330[];  // "equipmnt.lmp"
extern const char D_00483228[];  // "und "
// Potion names (makeRandomPotion)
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
extern const char D_004606E8[];  // "pic_dagger1.tex"
extern const char D_004606F8[];  // "compbow_shot.anm"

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
    return (d->flags & (1LL << 33)) ? 7 : 0;
}

// Float literals that cannot be built from a lui (still in the disassembled .lit4).
// getValue's weights, one per damage / price attribute (consecutive .sdata floats).
extern const float D_0047FA20, D_0047FA24, D_0047FA28, D_0047FA2C, D_0047FA30, D_0047FA34, D_0047FA38, D_0047FA3C;
extern const float D_0047FA40, D_0047FA44, D_0047FA48, D_0047FA4C, D_0047FA50, D_0047FA54, D_0047FA58, D_0047FA5C;
extern const float D_0047FA60, D_0047FA64, D_0047FA68, D_0047FA6C, D_0047FA70, D_0047FA74, D_0047FA78, D_0047FA7C;
extern const float D_0047FA80, D_0047FA84, D_0047FA88, D_0047FA8C, D_0047FA90, D_0047FA94, D_0047FA98, D_0047FA9C;
extern const float D_0047FAA0, D_0047FAA4, D_0047FAA8, D_0047FAAC, D_0047FAB0, D_0047FAB4, D_0047FAB8, D_0047FABC;
extern const float D_0047FAC0, D_0047FAC4, D_0047FAC8, D_0047FACC, D_0047FAD0, D_0047FAD4, D_0047FAD8, D_0047FADC;
extern const float D_0047FAE0, D_0047FAE4, D_0047FAE8, D_0047FAEC, D_0047FAF0, D_0047FAF4, D_0047FAF8, D_0047FAFC;
extern const float D_0047FB00;
extern const char D_00483248[];  // "spear"
// item::create: the attribute tokens of an item name ("sword+firedamage3-9+mesh2")
extern const char D_00454428[];  // "damageincrease%d"
extern const char D_00454440[];  // "stunresistance%d"
extern const char D_00454458[];  // "critical%d"
extern const char D_00454468[];  // "undeaddestroy%d"
extern const char D_00454478[];  // "undeadbonus%d"
extern const char D_00454488[];  // "bugexploder%d"
extern const char D_00454498[];  // "bugzapper%d-%d"
extern const char D_004544A8[];  // "firedamage%d-%d"
extern const char D_004544B8[];  // "colddamage%d-%d"
extern const char D_004544C8[];  // "shockdamage%d-%d"
extern const char D_004544E0[];  // "poisondamage%d-%d"
extern const char D_004544F8[];  // "attackspeed%d"
extern const char D_00454508[];  // "requiredlevel%d"
extern const char D_00454518[];  // "requiredstrength%d"
extern const char D_00454530[];  // "requiredintelligence%d"
extern const char D_00454548[];  // "requireddexterity%d"
extern const char D_00454560[];  // "requiredstamina%d"
extern const char D_00454578[];  // "requiredclass%d"
extern const char D_00454588[];  // "armorbonus%d"
extern const char D_00454598[];  // "healthregeneration%d"
extern const char D_004545B0[];  // "manaregeneration%d"
extern const char D_004545C8[];  // "healthbonus%d"
extern const char D_004545D8[];  // "manabonus%d"
extern const char D_004545E8[];  // "strengthbonus%d"
extern const char D_004545F8[];  // "intelligencebonus%d"
extern const char D_00454610[];  // "dexteritybonus%d"
extern const char D_00454628[];  // "staminabonus%d"
extern const char D_00454638[];  // "resistfire%d"
extern const char D_00454648[];  // "resistcold%d"
extern const char D_00454658[];  // "resistpoison%d"
extern const char D_00454668[];  // "resistdisease%d"
extern const char D_00454678[];  // "resistmagic%d"
extern const char D_00454688[];  // "poisonburst%d,%d"
extern const char D_004546A0[];  // "fireburst%d,%d-%d"
extern const char D_004546B8[];  // "frostburst%d,%d-%d"
extern const char D_004546D0[];  // "lightningburst%d,%d-%d"
extern const char D_004546E8[];  // "weightmodifier%d"
extern const char D_00454700[];  // "costmodifier%d"
extern const char D_00454710[];  // "requiredblunt%d"
extern const char D_00454720[];  // "requiredslashing%d"
extern const char D_00483260[];  // "mesh%d"
extern const char D_00454738[];  // "diseasedamage%d-%d"
extern "C" void *memset(void *, int, unsigned int);
extern "C" float powf(float, float);
extern const float D_0047FB04;  // 0.01f (getArmorBonus)
extern const float D_0047FB08;  // 0.01f (getAttackBonus)
extern const float D_0047FB0C;  // 0.01f (getDamageRangeAll)
extern const float D_0047FB10;  // createNamedRandom: powf exponent
// createRandom: rolls (multiples of 1/65536 scaled to 0..1) choosing the weapon / armor class
extern const float D_0047FB14, D_0047FB18;                                // weapon class 0 / 2 / 1
extern const float D_0047FB1C, D_0047FB20, D_0047FB24, D_0047FB28, D_0047FB2C;  // armor class 0..5
extern const float D_0047FB30, D_0047FB34;                                // powf exponents (kind 2 / others)
// dropTreasure: probabilities, as multiples of 1/65536 for comparing with a 16-bit roll
extern const float D_0047FA00;  // gold amount scale
extern const float D_0047FA04;  // per extra player: more potion drops
extern const float D_0047FA08;  // 1%: chance of a combineable drop
extern const float D_0047FA0C, D_0047FA10;  // item quality roll: r * 0.4 + 0.8
extern const float D_0047FA14;  // quality tripled below this roll
extern const float D_0047FA18;  // quality doubled below this roll
extern const float D_0047FA1C;  // chance of a named item
extern const char D_00483218[];  // "arrows"
float gameTreasureRamp();
float gameItemTreasureRamp();
extern const char D_00483250[];  // "potion"
extern const float D_0047FB44; // 10.0f / 13.0f (getWeight)
extern const float D_0047FB48;  // 0.01f (getWeight)
extern const float D_0047FB38;  // makeRandomPotion: difficulty weight
extern const float D_0047FB3C;  // makeRandomPotion: mana roll scale
extern const float D_0047FB40;  // makeRandomPotion: health roll scale
extern const float D_0047FB4C;  // setupHalo: per-level glow step
extern const float D_0047FB50;  // setupHalo: glow base

#endif
