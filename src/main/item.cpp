#include "item.h"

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
// Attribute loop: retail addresses attributes[i] as (d + 4) + (0x20 + 8 * i), ours as a pointer IV.
int item::getArmorBonus(description *d)
{
    int armor = d->entry->armor;
    if (getAttribute(d, 13))
        armor += (int)(armor * (getAttribute(d, 13) * D_0047FB04));
    return armor;
}
#endif

#ifdef NONMATCHING
// Attribute loop addressing, see getArmorBonus.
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

#ifdef NONMATCHING
// Attribute loop addressing, see getArmorBonus; everything else matches.
float item::getWeight(description *d)
{
    float weight = d->entry->weight;
    if (weight > 15.0f)
        weight -= (weight - 15.0f) * D_0047FB44;
    weight *= d->quantity;
    return getAttribute(d, 36) * D_0047FB48 * weight + weight;
}
#endif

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
// 80/93: the inlined description() constructor gets different registers (counter v1/a0 swapped).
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
#endif

#ifdef NONMATCHING
// 46/58: same description() constructor register swap as init(); permuter can't parse namespaces.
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
#endif

int item::getProxyMeshId(description *d)
{
    int id;
    if (d->flags & (1LL << 36))
        id = d->entry->proxyMeshId + (int)((d->flags >> 11) & 0x1F);
    else
        id = d->entry->proxyMeshId;
    return id;
}

#ifdef NONMATCHING
// Retail loads `seed` with lwu (a zero-extended 64-bit compare); ours uses lw.
bool item::description::compareToItem(description *other)
{
    if (other->entry && flags == other->flags && entry == other->entry
        && *(unsigned int *)&attributes[0] == *(unsigned int *)&other->attributes[0])
        return true;
    return false;
}
#endif
