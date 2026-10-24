#include "item.h"
#include "prop.h"
#include "net.h"

#ifdef NONMATCHING
// Matches once `_4item$picGroup` (an alias of _fbss) is linkable; see item.h.
// Picture `name` (e.g. "pic_sword3.tex"): group "pic_sword", entry id 3.
item::pic *item::picFind(char *name)
{
    char group[80];
    char *p;
    int id, n, i, j;

    strcpy(group, name);
    if (strrchr(group, '.'))
        *strrchr(group, '.') = 0;
    if (!group[0])
        return 0;
    p = group + strlen(group) - 1;
    while (p > group && *p >= '0' && *p <= '9')
        p--;
    p++;
    id = -1;
    n = atoi(p);
    if (*p)
        id = n;
    *p = 0;
    for (i = 0; i < nmPicGroups; i++) {
        if (strcmp(group, picGroup[i].name) == 0) {
            for (j = 0; j < picGroup[i].count; j++)
                if (picGroup[i].pics[j].id == id)
                    return &picGroup[i].pics[j];
        }
    }
    return 0;
}
#endif

#ifdef NONMATCHING
// Matches once `_4item$picGroup` (an alias of _fbss) is linkable; see item.h.
void item::picInit()
{
    int size;
    int i;

    cdDirectoryLookup((char *)D_00454300, 0, &size, 0);
    size = sectorAlign(size);
    picLumpHeader = (int *)memAlloc(size, (char *)D_00454310);
    cdLoad((char *)D_00454300, picLumpHeader, size, 0);
    nmPicGroups = *picLumpHeader;
    picGroup = (picGroupInfo *)(picLumpHeader + 1);
    for (i = 0; i < nmPicGroups; i++) {
        picGroup[i].name += (int)picLumpHeader;
        picGroup[i].pics = (pic *)((char *)picGroup[i].pics + (int)picLumpHeader);
    }
}
#endif

int item::picKickOneOut()
{
    int oldest = drawFrameNm - 8;
    int victim = -1;
    int i, j;

    for (i = 0; i < 64; i++) {
        if (i != picInProgress && picList[i].name[0] && picList[i].lastUsed < oldest) {
            oldest = picList[i].lastUsed;
            victim = i;
        }
    }
    if (victim >= 0) {
        picList[victim].name[0] = 0;
        for (j = 0; picList[victim].blocks[j] >= 0; j++)
            picBuffer[picList[victim].blocks[j]][0] = 0;
        return 1;
    }
    return 0;
}

void item::picAdd(char *name)
{
    int i;

    for (;;) {
        for (i = 0; i < 64 && picList[i].name[0]; i++)
            ;
        if (i != 64)
            break;
        if (!picKickOneOut())
            return;
    }
    strcpy(picList[i].name, name);
    picList[i].blocks[0] = -1;
    picList[i].lastUsed = drawFrameNm;
    picsToLoad = 1;
}

#ifdef NONMATCHING
// 65/229: same size; retail keeps cur*2 in fp and spills cur, ours the reverse
// (register allocation of the block-copy loop).
// Called every frame: copies a freshly streamed picture into picBuffer blocks,
// then starts loading the next queued picture.
void item::picProcess()
{
    int cur, i, n;
    int blocksUsed, k;
    int remaining;
    int *prev;
    char *src;
    short *bp;
    picCacheEntry *e;
    picTexture *t;

    if (!picsToLoad)
        return;
    cur = picInProgress;
    if (cur >= 0)
        picList[cur].lastUsed = drawFrameNm;
    if (picLoadFinished) {
        e = &picList[cur];
        t = (picTexture *)e->texture;
        *t = *(picTexture *)picLoadBuffer;
        prev = 0;
        blocksUsed = 0;
        e->lastUsed = drawFrameNm;
        src = picLoadBuffer + t->dataOffset;
        remaining = t->qwc;
        bp = e->blocks;
        while (remaining != 0) {
            n = remaining < 0x50 ? remaining : 0x4F;
            remaining -= n;
            for (;;) {
                for (i = 0; i < 256 && picBuffer[i][0]; i++)
                    ;
                if (i != 256)
                    break;
                if (!picKickOneOut()) {
                    for (k = 0; k < blocksUsed; k++)
                        picBuffer[picList[cur].blocks[k]][0] = 0;
                    picList[cur].blocks[0] = -1;
                    return;
                }
            }
            *bp++ = i;
            blocksUsed++;
            int *blk = (int *)picBuffer[i];
            if (prev)
                *prev = (int)blk;
            else
                t->firstBlock = blk;
            *blk = n | (remaining ? 0x20000000 : 0x60000000);
            prev = blk + 1;
            memcpy(blk + 4, src, n * 16);
            src += n * 16;
        }
        picList[cur].blocks[blocksUsed] = -1;
        t->flags = -0x5805;
        picInProgress = -1000000;
        t->dataOffset = 0;
        picLoadFinished = 0;
    }
    if (cdIsBusy() == 0) {
        picsToLoad = 0;
        for (i = 0; i < 64; i++) {
            if (picList[i].name[0] && picList[i].blocks[0] == -1) {
                pic *p = picFind(picList[i].name);
                if (!p) {
                    picList[i].blocks[0] = -2;
                } else {
                    cdLoadAsync((char *)D_00454320, picLoadBuffer, &picLoadFinished, p->size << 11, p->offset << 11);
                    picsToLoad = 1;
                    picInProgress = i;
                    picList[i].lastUsed = drawFrameNm;
                    break;
                }
            }
        }
    }
}
#endif

int item::getArmorBonus(description *d)
{
    int armor = d->entry->armor;
    if (getAttribute(d, 13))
        armor += (int)(armor * (getAttribute(d, 13) * D_0047FB04));
    return armor;
}

#ifdef NONMATCHING
// FAKEMATCH: matches only when the second operand of the final add goes through an identity
// inline (`sameFloat(attack)`), which swaps the add's operand order; written plainly, the two
// add.s operands come out in the opposite order. Needs a natural way to get retail's order.
int item::getAttackBonus(description *d)
{
    float attack = d->entry->attack;
    if (getAttribute(d, 35))
        attack = getAttribute(d, 35) * D_0047FB08 * attack + attack;
    return (int)attack;
}
#endif

void item::getnthPipeString(const unsigned short *s, int n, unsigned short *out)
{
    while (n) {
        if (*s == '|')
            n--;
        s++;
    }
    while (*s && *s != '|')
        *out++ = *s++;
    *out = 0;
}

float item::getWeight(description *d)
{
    float weight = d->entry->weight;
    if (weight > 15.0f)
        weight -= (weight - 15.0f) * D_0047FB44;
    weight *= d->quantity;
    return getAttribute(d, 36) * D_0047FB48 * weight + weight;
}

void item::getDamageRange(description *d, int *lo, int *hi)
{
    int min = d->entry->damageMin;
    int max = d->entry->damageMax;
    int bonus = getAttackBonus(d);
    int low, high;
    min += bonus;
    max += bonus;
    low = (int)(min * getDamageMultiplier(d) + 0.5f);
    high = (int)(max * getDamageMultiplier(d) + 0.5f);
    *lo = low;
    *hi = high;
}

#ifdef NONMATCHING
// 56/267: retail's bonus loops after the first are pointer-IV loops (type base d+4 hoisted); ours stay indexed.
void item::getDamageRangeAll(description *d, int *lo, int *hi, int all)
{
    float min = d->entry->damageMin;
    float max = d->entry->damageMax;
    float low, high;

    if (getAttribute(d, 35)) {
        float m = getAttribute(d, 35) * D_0047FB0C + 1.0f;
        max *= m;
        min *= m;
    }
    if (all) {
        if (getAttribute(d, 21)) {
            min += getAttribute(d, 21);
            max += getAttribute(d, 21);
        }
        if (getAttribute(d, 22)) {
            min += getAttribute(d, 22);
            max += getAttribute(d, 22);
        }
        if (getAttribute(d, 24)) {
            min += getAttribute(d, 24);
            max += getAttribute(d, 24);
        }
    }
    low = (int)(min * getDamageMultiplier(d) + 0.5f);
    high = (int)(max * getDamageMultiplier(d) + 0.5f);
    *lo = (int)low;
    *hi = (int)high;
}
#endif

#ifdef NONMATCHING
// Blocked by tooling: the `%` operations need -mno-check-zero-division (see docs/decompiling.md).
// Picks, among the named items the party can get (level, kind, rarity), the best-valued of ten
// random rolls that doesn't exceed `maxValue`; non-potions get a bonus attribute from their value.
int item::createNamedRandom(description *out, int maxValue, int kind, int level)
{
    char name[0x100];
    int bossDrop = 0;
    int matching = 0;
    int i, j, n;
    int best;

    n = 0;
    for (i = 0; i < nmPlayers; i++) {
        if (player[i].charClass == 4)
            n++;
    }
    float share = (float)n / (float)nmPlayers;
    if (kind == 1)
        bossDrop = (int)(share * 65536.0f) < (int)((unsigned)syncRand() % 65535);

    for (i = 0; namedItemTable[i].name; i++) {
        itemTableEntry *e = &namedItemTable[i];
        if (e->flags2 & 0x10000)
            continue;
        if (kind != -1 && e->category != kind)
            continue;
        if (level < e->level)
            continue;
        if (e->flags2 & (0x8000LL << 20))
            continue;
        if (!bossDrop || e->category != 1 || !(e->flags2 & 0x80000))
            matching++;
    }
    if (matching == 0)
        return 0;

    best = -1;
    for (j = 9; j >= 0; j--) {
        description cur;
        int pick = syncRand() % matching;
        itemTableEntry *e = namedItemTable;
        for (;; e++) {
            if (e->flags2 & 0x10000)
                continue;
            if (kind != -1 && e->category != kind)
                continue;
            if (level < e->level)
                continue;
            if (e->flags2 & (0x8000LL << 20))
                continue;
            if (bossDrop && e->category == 1 && (e->flags2 & 0x80000))
                continue;
            if (--pick > 0)
                continue;
            break;
        }
        strcpy(name, e->name);
        create(name, &cur, -1, 1);
        int value = getValue(&cur);
        if (!strstr(e->name, D_00483250)) {
            int steps = value - 0x4B0;
            if (steps < 0)
                steps = 0;
            steps /= 2000;
            int bonus = (int)powf(steps, D_0047FB10) * 2 + 1;
            if (bonus > 0x32)
                bonus = 0x32;
            for (n = 0; n < 4; n++) {
                if (cur.attributes[n].type == -1 || cur.attributes[n].type == 0xE) {
                    cur.attributes[n].type = 0xE;
                    cur.attributes[n].value = bonus;
                    cur.attributes[n].v1 = 0;
                    cur.attributes[n].v2 = 0;
                    break;
                }
            }
        }
        if (value >= best && value <= maxValue) {
            *out = cur;
            best = value;
        }
    }
    if (best < 0)
        return 0;
    int rarity = (int)((out->entry->flags2 >> 11) & 0x1F);
    if (rarity > 0)
        rarity = syncRand() % rarity;
    out->flags = (out->flags & 0xFFFF07FF) | ((long long)rarity << 11);
    return 1;
}
#endif

#ifdef NONMATCHING
// Blocked by tooling: the `%` operations need -mno-check-zero-division (see docs/decompiling.md).
// A random drop for `level`: picks a category (0/1/2) and a base item, a prefix and a suffix among
// those the level allows, builds the resource name from them and creates it. Always returns 0.
int item::createRandomByDropLevel(description *out, short level, int unused)
{
    char name[0x100];
    int useSuffix = 0;
    int category, i, count, prefixCount, suffixCount, pick, itemPick, prefixIdx, suffixIdx;

    int roll = syncRand() % 65536;
    if (roll < 30000) {
        category = 0;
    } else if (roll > 0xEA5F) {
        category = 2;
        useSuffix = 1;
    } else {
        category = 1;
    }
    if (syncRand() % 65536 < 3000)
        useSuffix = 1;

    count = 0;
    for (i = 0; itemTable[i].name; i++) {
        if (itemTable[i].flags2 & 0x10000)
            continue;
        if (itemTable[i].category == category && level >= itemTable[i].level)
            count++;
    }
    if (count == 0)
        return 0;

    prefixCount = 0;
    for (i = 0; prefixTable[i].name; i++) {
        if (level >= prefixTable[i].level)
            prefixCount++;
    }
    suffixCount = 0;
    for (i = 0; suffixTable[i].name; i++) {
        if (level >= suffixTable[i].level)
            suffixCount++;
    }

    description d;
    itemPick = syncRand() % count;
    pick = syncRand() % prefixCount;
    for (prefixIdx = 0;; prefixIdx++) {
        if (level < prefixTable[prefixIdx].level)
            continue;
        if (--pick < 0)
            break;
    }
    pick = syncRand() % suffixCount;
    for (suffixIdx = 0;; suffixIdx++) {
        if (level < suffixTable[suffixIdx].level)
            continue;
        if (--pick < 0)
            break;
    }

    for (i = 0;; i++) {
        if (itemTable[i].flags2 & 0x10000)
            continue;
        if (itemTable[i].category != category)
            continue;
        if (level < itemTable[i].level)
            continue;
        if (--itemPick >= 0)
            continue;
        break;
    }
    itemTableEntry *e = &itemTable[i];
    prefixEntry *p = &prefixTable[prefixIdx];
    suffixEntry *s = &suffixTable[suffixIdx];
    if (e->category == 2 && e->weaponKind == 6)
        useSuffix = 0;

    strcpy(name, e->name);
    if ((e->flags2 & p->itemMask) || !p->itemMask) {
        if (p->fileSuffix[e->category])
            strcat(name, p->fileSuffix[e->category]);
    }
    if (useSuffix > 0) {
        if (s->fileSuffix[e->category])
            strcat(name, s->fileSuffix[e->category]);
    }
    create(name, &d, -1, 0);

    if ((e->flags2 & p->itemMask) || !p->itemMask) {
        if (p->fileSuffix[itemTable[i].category])
            d.prefix = prefixIdx;
    }
    if (p->flagMask) {
        if (e->flags & p->flagMask)
            d.prefix = prefixIdx;
        else
            d.prefix = -1;
    }
    if (useSuffix > 0) {
        if (s->fileSuffix[e->category])
            d.suffix = suffixIdx;
    }
    *out = d;
    return 0;
}
#endif

// Gives a non-potion item that is worth more than 0x4B0 a bonus attribute 14 (value-scaled, at most 50).
static inline void addValueBonus(item::description *d, int value, float exponent)
{
    int steps = value - 0x4B0;
    if (steps < 0)
        steps = 0;
    steps /= 2000;
    int bonus = (int)powf(steps, exponent) * 2 + 1;
    if (bonus > 0x32)
        bonus = 0x32;
    for (int n = 0; n < 4; n++) {
        if (d->attributes[n].type == -1 || d->attributes[n].type == 0xE) {
            d->attributes[n].type = 0xE;
            d->attributes[n].value = bonus;
            d->attributes[n].v1 = 0;
            d->attributes[n].v2 = 0;
            break;
        }
    }
}

#ifdef NONMATCHING
// Blocked by tooling: the `%` operations need -mno-check-zero-division (see docs/decompiling.md).
// The general drop generator: of ten random rolls (15 for weapons) picks the best-valued item that
// doesn't exceed `maxValue`. A roll takes a random base item of `kind` (0 weapon, 1 armor, 2
// jewelry, -1 any) allowed at `level`, plus (from the second roll on) every allowed prefix and a
// random suffix that `suffixMode` (-1: random) permits; the resource name is the base name with
// the prefix / suffix texts appended. The kind-2 roll appends a suffix text only.
int item::createRandom(description *out, int maxValue, int kind, int suffixMode, int level)
{
    char nameJewel[0x100];
    char nameOther[0x100];
    int tries, iter, best;
    int flagA = 0, flagB = 0;
    int pickWeapon = -1, pickArmor = -1;
    int count, prefixCount, suffixCount, pick, suffixIdx, i, p, n;

    n = 0;
    for (i = 0; i < nmPlayers; i++) {
        if (player[i].charClass == 4)
            n++;
    }
    float share = (float)n / (float)nmPlayers;
    if (kind == 1) {
        if ((int)(share * 65536.0f) < (int)((unsigned)syncRand() % 65535))
            flagB = 1;
        else if (share > 0.0f)
            flagA = !((unsigned)syncRand() % 65535 > 0xBFFF);
    }
    if (kind == 0) {
        float f = syncRand() * 0.0000152587890625f;
        pickWeapon = 0;
        if (!(f < D_0047FB14)) {
            pickWeapon = 2;
            if (f < D_0047FB18)
                pickWeapon = 1;
        }
    } else if (kind == 1) {
        float f = syncRand() * 0.0000152587890625f;
        pickArmor = 0;
        if (!(f < D_0047FB1C)) {
            pickArmor = 1;
            if (!(f < D_0047FB20)) {
                pickArmor = 2;
                if (!(f < D_0047FB24)) {
                    pickArmor = 3;
                    if (!(f < D_0047FB28)) {
                        pickArmor = 4;
                        if (!(f < D_0047FB2C))
                            pickArmor = 5;
                    }
                }
            }
        }
    }

    count = 0;
    for (i = 0; itemTable[i].name; i++) {
        itemTableEntry *e = &itemTable[i];
        if (e->flags2 & 0x10000)
            continue;
        if (kind != -1 && e->category != kind)
            continue;
        if (level < e->level)
            continue;
        if (e->flags2 & (0x8000LL << 20))
            continue;
        if (flagA && e->category == 1 && !(e->flags2 & 0x80000) && !strstr(e->name, D_00483258))
            continue;
        if (flagB && e->category == 1 && (e->flags2 & 0x80000))
            continue;
        if (e->category == 0 && getWeaponType(e) != pickWeapon)
            continue;
        if (e->category == 1 && getArmorType(e) != pickArmor)
            continue;
        count++;
    }
    if (count == 0)
        return 0;

    if (suffixMode == -1) {
        if (kind == 2)
            suffixMode = 1;
        else if (syncRand() % 65536 < 6500)
            suffixMode = 1;
    }
    prefixCount = 0;
    for (i = 0; prefixTable[i].name; i++) {
        if (level >= prefixTable[i].level)
            prefixCount++;
    }
    suffixCount = 0;
    for (i = 0; suffixTable[i].name; i++)
        suffixCount++;

    tries = kind == 0 ? 15 : 10;
    best = -1;
    for (iter = 0; iter < tries; iter++) {
        description cur;
        itemTableEntry *e;

        pick = syncRand() % count;
        for (i = 0;; i++) {
            e = &itemTable[i];
            if (e->flags2 & 0x10000)
                continue;
            if (kind != -1 && e->category != kind)
                continue;
            if (level < e->level)
                continue;
            if (e->flags2 & (0x8000LL << 20))
                continue;
            if (flagA && e->category == 1 && !(e->flags2 & 0x80000) && !strstr(e->name, D_00483258))
                continue;
            if (e->category == 0 && getWeaponType(e) != pickWeapon)
                continue;
            if (e->category == 1 && getArmorType(e) != pickArmor)
                continue;
            if (flagB && e->category == 1 && (e->flags2 & 0x80000))
                continue;
            if (--pick >= 0)
                continue;
            break;
        }
        suffixIdx = syncRand() % suffixCount;
        while (level < suffixTable[suffixIdx].level)
            suffixIdx = syncRand() % suffixCount;
        suffixEntry *s = &suffixTable[suffixIdx];
        char *suffixText = s->fileSuffix[e->category];

        if (kind == 2) {
            strcpy(nameJewel, e->name);
            if (suffixMode > 0 && suffixText && !strstr(e->name, D_00483250))
                strcat(nameJewel, suffixText);
            else
                strcat(nameJewel, suffixTable[0].fileSuffix[e->category]);
            create(nameJewel, &cur, -1, 0);
            cur.prefix = -1;
            if (suffixMode > 0 && suffixText && !strstr(e->name, D_00483250))
                cur.suffix = suffixIdx;
            else
                cur.suffix = 0;
            int value = getValue(&cur);
            if (!strstr(e->name, D_00483250))
                addValueBonus(&cur, value, D_0047FB30);
            if (value >= best && value <= maxValue) {
                *out = cur;
                best = value;
            }
        } else {
            for (p = 0; p < prefixCount; p++) {
                prefixEntry *pe = &prefixTable[p];
                if (level < pe->level)
                    continue;
                strcpy(nameOther, e->name);
                if (iter != 0) {
                    if ((e->flags2 & pe->itemMask) || !pe->itemMask) {
                        if (pe->fileSuffix[e->category])
                            strcat(nameOther, pe->fileSuffix[e->category]);
                    }
                    if (suffixMode > 0 && suffixText && !strstr(e->name, D_00483250))
                        strcat(nameOther, suffixText);
                }
                create(nameOther, &cur, -1, 0);
                if (iter != 0) {
                    if (((e->flags2 & pe->itemMask) || !pe->itemMask) && pe->fileSuffix[e->category])
                        cur.prefix = p;
                    if (pe->flagMask) {
                        if (e->flags & pe->flagMask)
                            cur.prefix = p;
                        else
                            cur.prefix = -1;
                    }
                    if (suffixMode > 0 && suffixText && !strstr(e->name, D_00483250))
                        cur.suffix = suffixIdx;
                }
                int value = getValue(&cur);
                if (!strstr(e->name, D_00483250))
                    addValueBonus(&cur, value, D_0047FB34);
                if (value >= best && value <= maxValue) {
                    *out = cur;
                    best = value;
                }
            }
        }
    }
    if (best < 0)
        return 0;
    int rarity = (int)((out->entry->flags2 >> 11) & 0x1F);
    if (rarity > 0)
        rarity = syncRand() % rarity;
    out->flags = (out->flags & 0xFFFF07FF) | ((long long)rarity << 11);
    return 1;
}
#endif

float item::getDamageMultiplier(description *d)
{
    return 1.0f;
}

int item::getEnchantmentValue(description *d)
{
    return (d->flags & (1LL << 33)) ? 7 : 0;
}

int item::getWeaponType(itemTableEntry *e)
{
    if (e->category != 0)
        return -1;
    if (e->weaponKind == 6)
        return 0;
    if (e->weaponKind == 3 && (e->flags & 8))
        return 1;
    return 2;
}

int item::getArmorType(itemTableEntry *e)
{
    if (e->category != 1)
        return -1;
    if (e->armorKind == 11)
        return 0;
    if (e->armorKind == 4)
        return 1;
    if (e->armorKind == 9)
        return 2;
    if (e->armorKind == 12)
        return 3;
    return e->armorKind == 3 ? 4 : 5;
}

#ifdef NONMATCHING
// 15/55: retail copies the inlined level (movz result in a0) into v0 before the
// `bgtz`; the rest follows from that one move. Needs the static `halos.1138`.
void item::setupHalo(description *d, float size)
{
    static HaloDef halos;
    int level = enchantLevel(d);
    float glow;

    if (level <= 0) {
        modelSetHalo(&halos, 0);
        return;
    }
    glow = level * D_0047FB4C + D_0047FB50;
    if (glow > 1.0f)
        glow = 1.0f;
    halos.size = size * 200.0f;
    halos.fade = size * 100.0f;
    halos.r = (int)(glow * 64.0f);
    halos.g = (int)(glow * 72.0f);
    modelSetHalo(&halos, 2);
}
#endif

void item::pack(description *d)
{
    d->entry = (itemTableEntry *)(d->entry - itemTable);
}

void item::unpack(description *d)
{
    d->entry = &itemTable[(int)d->entry];
}

void item::getPicSize(int size, description *d, int *width, int *height)
{
    char name[64];
    pic *p;

    getPicName(name, size, d);
    p = picFind(name);
    if (!p) {
        *width = 0;
        *height = 0;
    } else {
        *width = p->width;
        *height = p->height;
    }
}

void *item::getPic(int size, description *d)
{
    char name[64];
    void *tex;

    getPicName(name, size, d);
    tex = picGet(name);
    if (!tex)
        tex = lumpFindResource((char *)D_00454330, (char *)D_004606E8);
    return tex;
}


#ifdef NONMATCHING
// NONMATCHING (89/291, same size): `% 18` needs `div` without the zero-divisor check (-mno-check-zero-division);
// the rest differs in register numbering only (variant/rarity in s1/s0 in retail, string base in s0).
// Name of the inventory picture of an item (`size` is the picture size class); weapons and armor
// pick a variant digit from the prefix and the rarity, circlets map to the cloth helmets.
void item::getPicName(char *out, int size, description *d)
{
    static char *raceArmorPrefix[10] = {
        (char *)D_00483728, (char *)D_00483730, (char *)D_00483738, (char *)D_00483740, (char *)D_00483748,
        (char *)D_00483750, (char *)D_00483758, (char *)D_00483760, (char *)D_00483768, (char *)D_00483770};
    char buf[256];
    int n;
    int variant, odd, small;

    if (d->entry->texture)
        sprintf(buf, D_00483778, d->entry->texture);
    else
        strcpy(buf, globalItem[d->entry->proxyMeshId].name1);
    sprintf(out, D_00483780, buf);

    if (d->entry->category == 0 && !(d->flags & (1LL << 34))) {
        int prefix = d->prefix;

        variant = 1;
        if (prefix != 0xFF)
            variant = prefixTable[prefix].picVariantA;
        if (d->entry->weaponKind == 4)
            variant = 1;
        if (prefix != 0xFF && (d->flags & 0x800000))
            variant = prefixTable[prefix].picVariantC;
        if (strstr(d->entry->name, D_00483788))
            variant = (d->entry->damageMin + d->entry->damageMax) % 18;
        if (!variant)
            variant = 1;
        if (d->entry->texture)
            sprintf(buf, D_00483778, d->entry->texture);
        else
            strcpy(buf, globalItem[d->entry->proxyMeshId].name1);
        sprintf(out, D_00483780, buf);
        sprintf(out + strlen(out) - 5, D_00460640, (int)(((d->flags >> 11) + 1) & 0x1F), variant);
    } else if (d->entry->category == 1) {
        if (d->entry->armorKind == 3)
            return;
        odd = size & 1;
        small = (unsigned)(size - 6) < 2;
        if (!strstr(d->entry->name, D_00483258)) {
            if (d->flags & 0x80000) {
                if (!odd && !small)
                    size = 6;
                else if (odd == 1 && !small)
                    size = 7;
            } else {
                if (odd) {
                    if (small)
                        size = 1;
                } else if (small) {
                    size = 0;
                }
            }
        }
        if (strstr(d->entry->name, D_00483258) && (unsigned)(size - 6) < 2) {
            if (strstr(d->entry->name, D_00460650)) {
                sscanf(d->entry->name, D_00460660, &n);
                sprintf(buf, D_00460670, n);
            } else if (strstr(d->entry->name, D_00460688)) {
                sscanf(d->entry->name, D_00460698, &n);
                sprintf(buf, D_004606A8, n);
            } else {
                sscanf(d->entry->name, D_004606C0, &n);
                sprintf(buf, D_004606D0, n);
            }
        }
        sprintf(out, D_00483790, raceArmorPrefix[size], buf);
        variant = prefixTable[d->prefix].picVariantB;
        if (strstr(d->entry->name, D_00483788))
            variant = getValue(d) % 4;
        if (d->prefix == 0xFF)
            variant = 1;
        sprintf(out + strlen(out) - 4, D_00483798, variant);
    } else if (strstr(out, D_004837A0)) {
        sprintf(out + strlen(out) - 5, D_00483798, (int)(((d->flags >> 11) + 1) & 0x1F));
    }
}
#endif

#ifdef NONMATCHING
// 72/158: same size and structure (scaleTo writes through pointers like retail's inlined
// Point3 helpers); only the callee-saved register assignment differs (retail keeps `amount`
// in s8 and the Point3 slot addresses in s4-s7).
// Scatter `amount` gold around `pos`: a random direction (rejection sampled in the unit
// sphere) is tried up to ten times until the floor height there is close to pos.z.
void item::dropGold(Point3 pos, int amount)
{
    int tries;
    Gold *g;

    if (amount <= 0)
        return;
    tries = 0;
    do {
        Point3 b, a, t, v, at;
        float len;
        float h;

        do {
            v.x = syncRand() * 0.0000152587890625f * 2.0f - 1.0f;
            v.y = syncRand() * 0.0000152587890625f * 2.0f - 1.0f;
            v.z = syncRand() * 0.0000152587890625f * 2.0f - 1.0f;
            len = v.x * v.x + v.y * v.y + v.z * v.z;
        } while (len > 1.0f);
        t = v;
        scaleTo(&a, &t, 12.0f);
        scaleTo(&b, &a, 3.0f);
        b.z = 0.0f;
        at.x = b.x + pos.x;
        at.y = b.y + pos.y;
        at.z = pos.z;
        h = worldFindHeight(world, at, 12.0f);
        if (fabsf(h - pos.z) < 6.0f) {
            pos.x += b.x;
            pos.y += b.y;
            pos.z = h;
            break;
        }
        tries++;
    } while (tries < 10);
    g = (Gold *)blockAlloc(sizeof(Gold));
    if (g)
        new (g) Gold(pos, amount);
}
#endif

// Builds the prop that shows item `d` lying at `pos` (+ height up).
static inline PhProp *makeItemProp(Point3 pos, float height, item::description *d)
{
    PhProp *p = (PhProp *)blockAlloc(sizeof(PhProp));
    if (p) {
        Point3 off, at;
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = height;
        at.x = pos.x + off.x;
        at.y = pos.y;
        at.z = pos.z + off.z;
        new (p) PhProp(at, (char *)D_00454330, item::globalItem[item::getProxyMeshId(d)].name0,
                       item::globalItem[item::getProxyMeshId(d)].name1, 1, 0x441, d, 1.0f);
    }
    return p;
}

#ifdef NONMATCHING
// 2/93: retail keeps the +0.0 offset add (off lives in memory at sp+0x90, the sum
// in a Point3 at sp+0x80) and 0x20 more stack; GCC folds the zero here.
// Drop the item `name` as a prop at `pos`.
void item::dropItem(Point3 pos, char *name)
{
    description d;

    create(name, &d, -1, 0);
    makeItemProp(pos, 36.0f, &d);
}
#endif

#ifdef NONMATCHING
// Blocked by tooling: the unsigned `%` needs -mno-check-zero-division (see docs/decompiling.md).
// What a dying monster leaves: up to three piles of gold, sometimes arrows or a potion, a
// combineable item and a random (or named) item that is thrown out at `angle`. `quality` (0-9)
// picks the row of the odds table; two or more players raise the gold and item odds.
void item::dropTreasure(Point3 pos, int angle, float height, float scale, float goldScale, float goldChance,
                        float quality, float itemChance, char *kind, int extra)
{
    static float tab[12][3] = {
        {0.99f, 0.009f, 0.001f}, {0.9f, 0.09f, 0.01f}, {0.7f, 0.26f, 0.04f}, {0.5f, 0.43f, 0.07f},
        {0.3f, 0.6f, 0.1f},      {0.2f, 0.6f, 0.2f},   {0.1f, 0.5f, 0.4f},   {0.0f, 0.3f, 0.7f},
        {0.0f, 0.1f, 0.9f},      {0.0f, 0.0f, 1.0f},   {0.0f, 0.0f, 1.0f},   {0.0f, 0.0f, 1.0f},
    };
    int row, count, i;
    float t, bad, normal, mult;

    if (nmPlayers >= 2) {
        goldChance = goldChance * 1.5;
        goldScale += goldScale;
        itemChance += itemChance;
    }
    if (quality < 0.0f)
        quality = 0.0f;
    if (quality > 9.0f)
        quality = 9.0f;
    row = (int)quality;
    t = quality - row;
    bad = tab[row][0] * (1.0f - t) + tab[row + 1][0] * t;
    normal = tab[row][1] * (1.0f - t) + tab[row + 1][1] * t;
    mult = 1.0f;
    {
        float r = syncRand() * 0.0000152587890625f;
        if (r < bad)
            mult = 0.5f;
        if (bad + normal < r)
            mult = 3.0f;
    }

    {
        int roll = syncRand();
        count = 1;
        if (roll > 0xEE47)
            count = roll > 0xF9FF ? 3 : 2;
    }
    goldScale *= gameTreasureRamp();
    goldChance *= 65536.0f;
    for (i = count; i > 0; i--) {
        if (syncRand() < goldChance)
            dropGold(pos, (int)((syncRand() % 40 + 40) * goldScale * D_0047FA00));
    }

    if ((nmPlayers - 1) * D_0047FA04 + 0.125f > 0.0f && syncRand() < ((nmPlayers - 1) * D_0047FA04 + 0.125f) * 65536.0f) {
        description d;
        if (syncRand() < 8000)
            create((char *)D_00483218, &d, -1, 0);
        else
            makeRandomPotion(&d);
        makeItemProp(pos, height, &d);
    }

    if (syncRand() < D_0047FA08) {
        description d;
        if (kind == 0) {
            if (!createRandomCombineableItem(&d, (short)(int)worldDifficulty, 0))
                return;
        } else {
            if (!createRandomCombineableItem(&d, (short)(int)worldDifficulty, kind))
                return;
        }
        makeItemProp(pos, height, &d);
    }

    if (syncRand() < itemChance * 65536.0f) {
        description d;
        float ramp = gameItemTreasureRamp();
        float level = mult * (syncRand() * 0.0000152587890625f * D_0047FA0C + D_0047FA10) * (ramp * 200.0f);
        int r = syncRand();
        int category, ok;
        if (r < D_0047FA14)
            level = level * 3.0f;
        else if (r < D_0047FA18)
            level = level + level;
        category = 0;
        if ((unsigned)syncRand() >= 0x7530) {
            category = 1;
            if (syncRand() > 0xEA5F)
                category = 2;
        }
        if (syncRand() < D_0047FA1C || extra != 0)
            ok = createNamedRandom(&d, (int)level * 7, category, (int)worldDifficulty);
        else
            ok = createRandom(&d, (int)level, category, -1, (int)worldDifficulty);
        if (ok) {
            PhProp *p = makeItemProp(pos, height, &d);
            if (p) {
                int a = (syncRand() & 0x3FFF) - 0x2000 + angle;
                Point3 v;
                v.x = icos(a);
                v.y = isin(a);
                v.z = 0.0f;
                p->velX = v.x * 24.0f * scale;
                p->velY = v.y * 24.0f * scale;
                p->initStuff(0x441);
            }
        }
    }
}
#endif

// Picks a random potion for a drop: mana, health or (rarely) recall, with the
// strength depending on the world and game difficulty.
void item::makeRandomPotion(description *d)
{
    static char *manaPotions[9] = {
        (char *)D_0045E618, (char *)D_0045E5F0, (char *)D_0045E5D0,
        (char *)D_0045E5A0, (char *)D_0045E578, (char *)D_0045E558,
        (char *)D_0045E540, (char *)D_0045E528, (char *)D_0045E518
    };
    static char *healthPotions[9] = {
        (char *)D_0045E4F8, (char *)D_0045E4D8, (char *)D_0045E4C8,
        (char *)D_0045E4A8, (char *)D_0045E488, (char *)D_0045E478,
        (char *)D_0045E468, (char *)D_0045E458, (char *)D_0045E440
    };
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

#ifdef NONMATCHING
// 75/83: the three stores of the new entry load/store in another order (retail
// loads entry, quantity, flags and stores flags, quantity, entry).
// Adds a random item to `l` that isn't in it yet (gives up after two tries).
void item::createUniqueRandom(list *l, int level, int unused, int c)
{
    description d;
    int tries = 0;
    int unique, i, n;

again:
    tries++;
    unique = 1;
    if (tries < 3) {
        createRandom(&d, level, c, -1, 1);
        n = l->count;
        for (i = 0; i < n; i++) {
            if (l->items[i].entry && d.entry == l->items[i].entry && d.flags == l->items[i].flags)
                unique = 0;
        }
        if (!unique)
            goto again;
        l->count = n + 1;
        l->items[n].flags = d.flags;
        l->items[n].entry = d.entry;
        l->items[n].quantity = d.quantity;
    }
}
#endif

#ifdef NONMATCHING
// 4/135: register allocation differs from the start (retail keeps `found` in s0 and reuses
// the register of `id` for the result pointer, ours needs a third saved register).
// Name of attribute `id` (-1: the whole text) from the text `key`, whose
// variants are separated by '|'.
unsigned short *item::getAttributeName(int id, char *key)
{
    static unsigned short und[128];
    unsigned short fmt[128];
    unsigned short out[128];
    unsigned short *p, *o;
    unsigned short *text = textGetString(key);
    int found = 0;
    int n;

    unsigned short *res;

    usprintf(fmt, text, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    if (id == -1) {
        res = out;
        usprintf(res, fmt, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    } else {
        if (fmt[0]) {
            p = fmt;
            do {
                if (*p == '|')
                    found = 1;
                p++;
            } while (*p);
        }
        if (!found) {
            res = out;
            ustrcpy(res, fmt);
        } else {
            p = fmt;
            n = id;
            res = out;
            if (n) {
                do {
                    if (*p == '|')
                        n--;
                    p++;
                } while (n);
            }
            o = res;
            if (*p) {
                if (*p == '|') {
                    *o = 0;
                } else {
                    *o = *p;
                    for (;;) {
                        p++;
                        if (!*p)
                            break;
                        o++;
                        if (*p == '|')
                            break;
                        *o = *p;
                    }
                    *o = 0;
                }
            } else {
                *o = 0;
            }
        }
    }
    if (language == 3 && found)
        res[ustrlen(res) - 3] = 0;
    if (undEnable && res[0] == 'd' && res[1] == 'e' && res[3] == ' ') {
        if (undEnable != 2) {
            undEnable = 2;
            return res;
        }
        ustrcpy(und, (char *)D_00483228);
        ustrcat(und, res);
        return und;
    }
    return res;
}
#endif

#ifdef NONMATCHING
// Attribute `type`'s k-th value halfword (an attribute is {type, v0, v1, v2}, 8 bytes from d + 0x24).
inline int attrOf(item::description *d, short *w, int type, int k = 0)
{
    int i;
    for (i = 0; i < 4; i++)
        if (w[16 + 4 * i] == type)
            return (&d->attributes[i].value)[k];
    return 0;
}

#define getAttribute(d, args...) attrOf(d, w, args)
// NONMATCHING (794/1432, size 0x179c vs 0x17a0; case 0x14 calls the plain (getAttribute) like retail; an identity inline on mn (a fake match, not allowed) would fix one add order,
// while sameFloat on mx merges the case tails differently and drops the score to 225): the semantics follow the asm (both jump tables, constants, call order).
// In the weapon half retail's inlined attribute loops compare through `w[16 + 4 * i]` (w = &d->quantity, i.e. d + 4) and read
// the value through `d + i * 8` (no offset induction variable); attrOf mimics that exactly (the plain getAttribute from item.h
// gives 76/1432 there, a source-level pointer walk hoists `w + 32`). The price half uses the plain getAttribute; attribute types
// 0-4 and 13 evaluate it twice in retail (a discarded first loop), which the `getAttribute(d, T);` statements reproduce.
// The price half's types 0-4 / 13 share one powf call, and the flat bonus is added after the call (the bonus test
// follows the powf, so the result stays in f0 across it). Open: the weapon-half prologue (retail fills the `beq` delay
// slot with the call's `move a3,zero` and reuses a3 as the loop counter; ours branches-likely with `lb`), the delay slot
// after the final `strstr` (retail leaves a `nop`), and the shared `add.s f4,f4,f0` tail of the weapon cases.
// value += powf(attribute, k), plus a flat bonus when the item has the attribute (tested after the call, as in retail).
#define BONUS(type, k, bonus)                                    \
    arg = powf(getAttribute(d, type), k);                        \
    if (getAttribute(d, type))                                   \
        value = value + arg + bonus;                             \
    else                                                         \
        value = value + arg
// Gold value of an item: a fixed price, or a formula over the base damage (weapons) / armor / magic attributes.
int item::getValue(description *d)
{
    static float typeScaleTab[7] = {1.1f, 0.85f, 0.85f, 1.1f, 1.0f, 1.0f, 1.0f};
    float base;
    float value;
    int lo, hi, i, j;
    short *w;
    float arg, expo;

    if (d->entry->price > 0)
        return d->quantity * d->entry->price;
    base = 0.0f;
    w = &d->quantity;

    if (d->entry->category == 0 && d->entry->weaponKind != 5) {
        float mn, mx;

        getDamageRangeAll(d, &lo, &hi, 0);
        mn = lo;
        mx = hi;
        mn *= D_0047FA20;
        mx *= D_0047FA20;
        for (i = 0; i < 4; i++) {
            switch (d->attributes[i].type) {
            case 0x1D:
                mn += getAttribute(d, 0x1D) * D_0047FA24 * 2.0f * mn * D_0047FA28;
                mx += getAttribute(d, 0x1D, 1) * D_0047FA2C * 2.0f * mx * D_0047FA30;
                break;
            case 0x15:
                mn += getAttribute(d, 0x15) * D_0047FA34;
                mx += getAttribute(d, 0x15, 1) * D_0047FA38;
                break;
            case 0x16:
                mn += getAttribute(d, 0x16) * D_0047FA3C;
                mx += getAttribute(d, 0x16, 1) * D_0047FA40;
                break;
            case 0x17:
                mn += getAttribute(d, 0x17) * D_0047FA44;
                mx += getAttribute(d, 0x17, 1) * D_0047FA48;
                break;
            case 0x26:
                mn += getAttribute(d, 0x26) * D_0047FA4C;
                mx += getAttribute(d, 0x26, 1) * D_0047FA50;
                break;
            case 0x18:
                mn += getAttribute(d, 0x18) * D_0047FA54;
                mx += getAttribute(d, 0x18, 1) * D_0047FA58;
                break;
            case 0x19:
                mn += getAttribute(d, 0x19) * D_0047FA5C;
                mx += getAttribute(d, 0x19, 1) * D_0047FA60;
                break;
            case 0x1B:
                mn += getAttribute(d, 0x1B) * D_0047FA64 * mn * D_0047FA68;
                mx += getAttribute(d, 0x1B, 1) * D_0047FA6C * mx * D_0047FA70;
                break;
            case 0x1F: {
                float t = getAttribute(d, 0x1F) * D_0047FA74;
                mn += getAttribute(d, 0x1F, 1) * t * D_0047FA78;
                mx += getAttribute(d, 0x1F, 2) * t * D_0047FA7C;
                break;
            }
            case 0x20: {
                float t = getAttribute(d, 0x20) * D_0047FA80;
                mn += getAttribute(d, 0x20, 1) * t * D_0047FA84;
                mx += getAttribute(d, 0x20, 2) * t * D_0047FA88;
                break;
            }
            case 0x21: {
                float t = getAttribute(d, 0x21) * D_0047FA8C;
                mn += getAttribute(d, 0x21, 1) * t * D_0047FA90;
                mx += getAttribute(d, 0x21, 1) * t * D_0047FA94;
                break;
            }
            case 0x22: {
                float t = getAttribute(d, 0x22) * D_0047FA98;
                mn += getAttribute(d, 0x22, 1) * t * D_0047FA9C;
                mx += getAttribute(d, 0x22, 2) * t * D_0047FAA0;
                break;
            }
            case 0x14:
                mn = (getAttribute)(d, 0x14) * D_0047FAA4 * mn + mn;
                mx = (getAttribute)(d, 0x14) * D_0047FAA8 * mx + mx;
                break;
            }
        }
        float t = typeScaleTab[d->entry->weaponKind];
        mn *= t;
        mx *= t;
        base = (mn + mx) * 0.5f - (mx - mn) * D_0047FAAC;
    }
    if (d->entry->category == 1) {
        base = getArmorBonus(d) * D_0047FAB0;
    } else if (d->entry->category == 2) {
        base = 5.0f;
    }

#undef getAttribute
    value = powf(base, D_0047FAB4);
    for (j = 0; j < 4; j++) {
        switch (d->attributes[j].type) {
        case 0:
            getAttribute(d, 0);
            arg = getAttribute(d, 0);
            expo = D_0047FAB8;
            goto power;
        case 1:
            getAttribute(d, 1);
            arg = getAttribute(d, 1);
            expo = D_0047FABC;
            goto power;
        case 2:
            getAttribute(d, 2);
            arg = getAttribute(d, 2);
            expo = D_0047FAC0;
            goto power;
        case 3:
            getAttribute(d, 3);
            arg = getAttribute(d, 3);
            expo = D_0047FAC4;
            goto power;
        case 4:
            getAttribute(d, 4);
            arg = getAttribute(d, 4);
            expo = D_0047FAC8;
            goto power;
        case 5:
            BONUS(5, D_0047FACC, 66.0f);
            break;
        case 6:
            BONUS(6, D_0047FAD0, 66.0f);
            break;
        case 7:
            BONUS(7, D_0047FAD4, 66.0f);
            break;
        case 8:
            BONUS(8, D_0047FAD8, 66.0f);
            break;
        case 9:
            BONUS(9, D_0047FADC, 66.0f);
            break;
        case 10:
            BONUS(10, D_0047FAE0, 66.0f);
            break;
        case 11:
            BONUS(11, D_0047FAE4, 53.0f);
            break;
        case 12:
            BONUS(12, D_0047FAE8, 53.0f);
            break;
        case 13:
            if (d->entry->category == 1)
                goto armorPower;
            getAttribute(d, 13);
            arg = getAttribute(d, 13);
            expo = D_0047FAEC;
        power:
            value += powf(arg, expo);
            break;
        case 26:
        armorPower:
            BONUS(26, D_0047FAF0, 48.0f);
            break;
        case 28:
            BONUS(28, D_0047FAF4, 67.0f);
            break;
        case 30:
            BONUS(30, D_0047FAF8, 80.0f);
            break;
        case 37:
            value = getAttribute(d, 37) * D_0047FAFC * value + value;
            break;
        }
    }
    value *= 40.0f;
    if (strstr(d->entry->name, D_00483248))
        value *= D_0047FB00;
    return (int)(value + 0.5f) * d->quantity;
}
#undef getAttribute
#endif

#ifdef NONMATCHING
// NONMATCHING: retail uses `%` (div without the zero check; tools/eecc.py does not pass -mno-check-zero-division).
// Picks a random combineable item (category 2, flagged bit 35), optionally of one `kind` (texture
// key), up to `maxLevel` and above the difficulty's minimum level, and creates it into `d`.
int item::createRandomCombineableItem(description *d, short maxLevel, char *kind)
{
    description tmp;
    char name[256];
    int minLevel = gameDifficulty == 2 ? 0x11 : gameDifficulty == 3 ? 0x1B : -1;
    int count = 0;
    int pick, i, rarity;

    for (i = 0; itemTable[i].name; i++) {
        itemTableEntry *e = &itemTable[i];
        if (!kind) {
            if (e->flags2 & 0x10000)
                continue;
            if (e->category == 2 && (e->flags2 & (0x8000LL << 20)) && e->level <= maxLevel && e->level >= minLevel)
                count++;
        } else if (e->category == 2 && (e->flags2 & (0x8000LL << 20)) && strcmp(e->texture, kind) == 0 &&
                   e->level <= maxLevel && e->level >= minLevel) {
            count++;
        }
    }
    if (!count)
        return 0;

    pick = syncRand() % count;
    for (i = 0;; i++) {
        itemTableEntry *e = &itemTable[i];
        if (!kind) {
            if (e->flags2 & 0x10000)
                continue;
            if (!(e->category == 2 && (e->flags2 & (0x8000LL << 20)) && e->level <= maxLevel &&
                  e->level >= minLevel))
                continue;
        } else if (!(e->category == 2 && (e->flags2 & (0x8000LL << 20)) && strcmp(e->texture, kind) == 0 &&
                     e->level <= maxLevel && e->level >= minLevel)) {
            continue;
        }
        if (--pick >= 0)
            continue;
        strcpy(name, e->name);
        create(name, &tmp, -1, 0);
        *d = tmp;
        break;
    }
    rarity = (d->entry->flags2 >> 11) & 0x1F;
    if (rarity > 0)
        rarity = syncRand() % rarity;
    d->flags = (d->flags & ~0xF800LL) | ((long long)rarity << 11);
    return 1;
}
#endif

#ifdef NONMATCHING
// NONMATCHING (80/337; 93 with `int a = -1; if (g == 1) a = 0; ...` instead of the arms, but that makes movz selects):
// the language switch layout (case 4, 3, default), the register assignment of name/d and the arm structure match;
// retail keeps the gender `g` in s0 (live across the calls, we use a2) and puts the buffer in s5, and is 0x60 bytes longer.
// Display name of an item: prefix, base name, suffix; `full` 0 gives the base name only.
unsigned short *item::getName(description *d, int full)
{
    static unsigned short name[240];
    int gender;

    name[0] = 0;
    if (!full || (d->flags & 0x200)) {
        char buf[208];
        sprintf(buf, D_00483230, d->entry->name);
        ustrcat(name, textGetString(buf));
        findAndStripGender(name);
    } else {
        char buf[208];
        strcpy(buf, d->entry->name);
        char *plus = strchr(buf, '+');
        if (plus)
            *plus = 0;
        sprintf(buf, D_00483230, buf);
        ustrcat(name, textGetString(buf));
        gender = findAndStripGender(name);
        name[0] = 0;
        if (!d->entry)
            return name;
        if (!d->entry->name)
            return name;
        int lang = language;
        switch (lang) {
        case 4: {
            char buf2[208];
            strcpy(buf2, d->entry->name);
            plus = strchr(buf2, '+');
            if (plus)
                *plus = 0;
            sprintf(buf2, D_00483230, buf2);
            ustrcat(name, textGetString(buf2));
            int g = findAndStripGender(name);
            if (d->prefix != 0xFF) {
                char *key = prefixTable[d->prefix].name;
                if (g == 1) {
                    usprintf(name, getAttributeName(0, key), 0, 0, 0, 0, 0, 0, 0, 0);
                    ustrcat(name, (char *)D_00483238);
                } else if (g == 2) {
                    usprintf(name, getAttributeName(1, key), 0, 0, 0, 0, 0, 0, 0, 0);
                    ustrcat(name, (char *)D_00483238);
                } else if (g == lang) {
                    usprintf(name, getAttributeName(3, key), 0, 0, 0, 0, 0, 0, 0, 0);
                    ustrcat(name, (char *)D_00483238);
                } else {
                    usprintf(name, getAttributeName(2, key), 0, 0, 0, 0, 0, 0, 0, 0);
                    ustrcat(name, (char *)D_00483238);
                }
                ustrcat(name, textGetString(buf2));
                findAndStripGender(name);
            }
            break;
        }
        case 3: {
            char buf3[208];
            strcpy(buf3, d->entry->name);
            plus = strchr(buf3, '+');
            if (plus)
                *plus = 0;
            sprintf(buf3, D_00483230, buf3);
            ustrcat(name, textGetString(buf3));
            int g = findAndStripGender(name);
            if (d->prefix != 0xFF) {
                ustrcat(name, (char *)D_00483238);
                char *key = prefixTable[d->prefix].name;
                if (g == 4)
                    ustrcat(name, getAttributeName(3, key));
                else if (g == 2)
                    ustrcat(name, getAttributeName(1, key));
                else if (g == lang)
                    ustrcat(name, getAttributeName(2, key));
                else if (g == 1)
                    ustrcat(name, getAttributeName(0, key));
                else
                    ustrcat(name, getAttributeName(-1, key));
            }
            break;
        }
        default: {
            if (d->prefix != 0xFF) {
                ustrcat(name, getAttributeName(gender, prefixTable[d->prefix].name));
                ustrcat(name, (char *)D_00483238);
            }
            char buf4[208];
            strcpy(buf4, d->entry->name);
            plus = strchr(buf4, '+');
            if (plus)
                *plus = 0;
            sprintf(buf4, D_00483230, buf4);
            ustrcat(name, textGetString(buf4));
            findAndStripGender(name);
            if (d->suffix != 0xFF) {
                ustrcat(name, (char *)D_00483238);
                ustrcat(name, textGetString((char *)D_00483240));
                ustrcat(name, (char *)D_00483238);
                ustrcat(name, getAttributeName(gender, suffixTable[d->suffix].name));
            }
            return name;
        }
        }
        if (d->suffix != 0xFF) {
            ustrcat(name, (char *)D_00483238);
            ustrcat(name, textGetString(suffixTable[d->suffix].name));
        }
    }
    return name;
}
#endif

// Sets attribute `type` of `d` to the three values, in the first slot that is free or already has that type.
static inline void setAttribute(item::description *d, int type, int v0, int v1, int v2)
{
    int i;
    for (i = 0; i < 4; i++) {
        item::attribute *a = &d->attributes[i];
        if (a->type == -1 || a->type == type) {
            a->type = type;
            a->v2 = v2;
            a->value = v0;
            a->v1 = v1;
            break;
        }
    }
}

#ifdef NONMATCHING
// Blocked by tooling: the final `%` needs -mno-check-zero-division (see docs/decompiling.md).
// Builds item `name` ("sword+firedamage3-9+mesh2": the base item, then '+'-separated attribute
// tokens) in `d`; `named` looks the base up in the named-item table, `rarity` (-1: random up to
// the item's own rarity) goes to flag bits 11-15 unless a "mesh%d" token overrides it.
void item::create(char *name, description *d, int rarity, int named)
{
    char buf[0xD0];
    description blank;
    int v[3];
    char *rest, *tok, *next;
    itemTableEntry *entry;
    int i;

    strcpy(buf, name);
    *d = blank;
    rest = strchr(buf, '+');
    if (rest) {
        *rest = 0;
        rest++;
    }
    i = 0;
    if (named == 0) {
        while (itemTable[i].name && strcmp(itemTable[i].name, buf) != 0)
            i++;
        entry = &itemTable[itemTable[i].name == 0 ? 0 : i];
    } else {
        while (namedItemTable[i].name && strcmp(namedItemTable[i].name, name) != 0)
            i++;
        entry = &namedItemTable[namedItemTable[i].name == 0 ? 0 : i];
    }
    d->quantity = entry->quantity;
    d->flags = entry->flags2;
    d->entry = entry;
    if (rest) {
        tok = rest;
        do {
            next = strchr(tok, '+');
            if (next) {
                *next = 0;
                next++;
            }
            memset(v, 0, sizeof(v));
            if (sscanf(tok, D_00454428, &v[0]) != 0)
                setAttribute(d, 0x23, v[0], 0, 0);
            else if (sscanf(tok, D_00454440, &v[0]) != 0)
                setAttribute(d, 0x1E, v[0], 0, 0);
            else if (sscanf(tok, D_00454458, &v[0]) != 0)
                setAttribute(d, 0x1D, v[0], 0, 0);
            else if (sscanf(tok, D_00454468, &v[0]) != 0)
                setAttribute(d, 0x1C, v[0], 0, 0);
            else if (sscanf(tok, D_00454478, &v[0]) != 0)
                setAttribute(d, 0x1B, v[0], 0, 0);
            else if (sscanf(tok, D_00454488, &v[0]) != 0)
                setAttribute(d, 0x1A, v[0], 0, 0);
            else if (sscanf(tok, D_00454498, &v[0], &v[1]) != 0)
                setAttribute(d, 0x19, v[0], v[1], 0);
            else if (sscanf(tok, D_004544A8, &v[0], &v[1]) != 0)
                setAttribute(d, 0x15, v[0], v[1], 0);
            else if (sscanf(tok, D_004544B8, &v[0], &v[1]) != 0)
                setAttribute(d, 0x16, v[0], v[1], 0);
            else if (sscanf(tok, D_004544C8, &v[0], &v[1]) != 0)
                setAttribute(d, 0x18, v[0], v[1], 0);
            else if (sscanf(tok, D_004544E0, &v[0], &v[1]) != 0)
                setAttribute(d, 0x17, v[0], v[1], 0);
            else if (sscanf(tok, D_004544F8, &v[0]) != 0)
                setAttribute(d, 0x14, v[0], 0, 0);
            else if (sscanf(tok, D_00454508, &v[0]) != 0)
                setAttribute(d, 0xE, v[0], 0, 0);
            else if (sscanf(tok, D_00454518, &v[0]) != 0)
                setAttribute(d, 0xF, v[0], 0, 0);
            else if (sscanf(tok, D_00454530, &v[0]) != 0)
                setAttribute(d, 0x10, v[0], 0, 0);
            else if (sscanf(tok, D_00454548, &v[0]) != 0)
                setAttribute(d, 0x11, v[0], 0, 0);
            else if (sscanf(tok, D_00454560, &v[0]) != 0)
                setAttribute(d, 0x12, v[0], 0, 0);
            else if (sscanf(tok, D_00454578, &v[0]) != 0)
                setAttribute(d, 0x13, v[0], 0, 0);
            else if (sscanf(tok, D_00454588, &v[0]) != 0)
                setAttribute(d, 0xD, v[0], 0, 0);
            else if (sscanf(tok, D_00454598, &v[0]) != 0)
                setAttribute(d, 0xB, v[0], 0, 0);
            else if (sscanf(tok, D_004545B0, &v[0]) != 0)
                setAttribute(d, 0xC, v[0], 0, 0);
            else if (sscanf(tok, D_004545C8, &v[0]) != 0)
                setAttribute(d, 5, v[0], 0, 0);
            else if (sscanf(tok, D_004545D8, &v[0]) != 0)
                setAttribute(d, 6, v[0], 0, 0);
            else if (sscanf(tok, D_004545E8, &v[0]) != 0)
                setAttribute(d, 7, v[0], 0, 0);
            else if (sscanf(tok, D_004545F8, &v[0]) != 0)
                setAttribute(d, 8, v[0], 0, 0);
            else if (sscanf(tok, D_00454610, &v[0]) != 0)
                setAttribute(d, 9, v[0], 0, 0);
            else if (sscanf(tok, D_00454628, &v[0]) != 0)
                setAttribute(d, 0xA, v[0], 0, 0);
            else if (sscanf(tok, D_00454638, &v[0]) != 0)
                setAttribute(d, 0, v[0], 0, 0);
            else if (sscanf(tok, D_00454648, &v[0]) != 0)
                setAttribute(d, 1, v[0], 0, 0);
            else if (sscanf(tok, D_00454658, &v[0]) != 0)
                setAttribute(d, 2, v[0], 0, 0);
            else if (sscanf(tok, D_00454668, &v[0]) != 0)
                setAttribute(d, 3, v[0], 0, 0);
            else if (sscanf(tok, D_00454678, &v[0]) != 0)
                setAttribute(d, 4, v[0], 0, 0);
            else if (sscanf(tok, D_00454688, &v[0], &v[1]) != 0)
                setAttribute(d, 0x21, v[0], v[1], 0);
            else if (sscanf(tok, D_004546A0, &v[0], &v[1], &v[2]) != 0)
                setAttribute(d, 0x1F, v[0], v[1], v[2]);
            else if (sscanf(tok, D_004546B8, &v[0], &v[1], &v[2]) != 0)
                setAttribute(d, 0x20, v[0], v[1], v[2]);
            else if (sscanf(tok, D_004546D0, &v[0], &v[1], &v[2]) != 0)
                setAttribute(d, 0x22, v[0], v[1], v[2]);
            else if (sscanf(tok, D_004546E8, &v[0]) != 0)
                setAttribute(d, 0x24, v[0], 0, 0);
            else if (sscanf(tok, D_00454700, &v[0]) != 0)
                setAttribute(d, 0x25, v[0], 0, 0);
            else if (sscanf(tok, D_00454710, &v[0]) != 0)
                setAttribute(d, 0x27, v[0], 0, 0);
            else if (sscanf(tok, D_00454720, &v[0]) != 0)
                setAttribute(d, 0x28, v[0], 0, 0);
            else if (sscanf(tok, D_00483260, &v[0]) != 0)
                rarity = v[0];
            else if (sscanf(tok, D_00454738, &v[0], &v[1]) != 0)
                setAttribute(d, 0x26, v[0], v[1], 0);
            tok = next;
        } while (next);
    }
    if (rarity == -1) {
        long long levels = (d->entry->flags2 >> 11) & 0x1F;
        if (levels > 0)
            levels = syncRand() % levels;
        rarity = (int)levels;
    }
    d->flags = ((long long)rarity << 11) | (d->flags & 0xFFFF07FF);
}
#endif

// Cuts a gender suffix ("_m", "_f", "_n", "_p"; German "_ms", "_fs", "_mp",
// "_fp") off the end of `s` and returns which it was (1-4; 0 if unrecognised,
// -1 if there is none).
int item::findAndStripGender(unsigned short *s)
{
    int n = ustrlen(s);
    unsigned short c;

    if (language == 4) {
        if (s[n - 2] != '_')
            return 0;
        c = s[n - 1];
        if (c == 'm' || c == 'M') {
            s[n - 2] = 0;
            return 1;
        }
        if (c == 'f' || c == 'F') {
            s[n - 2] = 0;
            return 2;
        }
        if (c == 'n' || c == 'N') {
            s[n - 2] = 0;
            return 3;
        }
        if (c == 'p' || c == 'P') {
            s[n - 2] = 0;
            return 4;
        }
        s[n - 2] = 0;
        return 0;
    }
    if (language == 3) {
        if (s[n - 3] != '_')
            return -1;
        if ((s[n - 2] == 'm' || s[n - 2] == 'M') && (s[n - 1] == 's' || s[n - 1] == 'S')) {
            s[n - 3] = 0;
            return 1;
        }
        if ((s[n - 2] == 'f' || s[n - 2] == 'F') && (s[n - 1] == 's' || s[n - 1] == 'S')) {
            s[n - 3] = 0;
            return 2;
        }
        if ((s[n - 2] == 'm' || s[n - 2] == 'M') && (s[n - 1] == 'p' || s[n - 1] == 'P')) {
            s[n - 3] = 0;
            return 3;
        }
        if ((s[n - 2] == 'f' || s[n - 2] == 'F') && (s[n - 1] == 'p' || s[n - 1] == 'P')) {
            s[n - 3] = 0;
            return 4;
        }
        s[n - 3] = 0;
        return 0;
    }
    return 0;
}

void item::init()
{
    int i;

    for (i = 0; globalItem[i].name0; i++) {
        globalItem[i].resource0 = lumpFindResource((char *)D_00454330, globalItem[i].name0);
        globalItem[i].resource1 = lumpFindResource((char *)D_00454330, globalItem[i].name1);
    }
    for (i = 0; itemTable[i].name; i++) {
        description d;
        create(itemTable[i].name, &d, -1, 0);
        d.quantity = 1;
        if (itemTable[i].weaponKind == 4)
            itemTable[i].shotAnim = lumpFindResource((char *)D_00454330, (char *)D_004606F8);
    }
}

void item::createNamedList()
{
    int i;

    for (i = 0; namedItemTable[i].name; i++) {
        description d;
        char name[256];
        strcpy(name, namedItemTable[i].name);
        create(name, &d, -1, 1);
        getValue(&d);
    }
}

int item::getProxyMeshId(description *d)
{
    int id;
    if (d->flags & (1LL << 36))
        id = d->entry->proxyMeshId + (int)((d->flags >> 11) & 0x1F);
    else
        id = d->entry->proxyMeshId;
    return id;
}

static inline long long seedOf(item::description *d)
{
    return *(unsigned int *)&d->prefix;     // prefix, suffix and the halfword after them
}

// The seed is compared as a zero-extended 64-bit value (lwu).
bool item::description::compareToItem(description *other)
{
    if (other->entry && flags == other->flags && entry == other->entry
        && seedOf(this) == seedOf(other))
        return true;
    return false;
}
