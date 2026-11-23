// Unit main/Player: the player character and the per-player data (skills, feats, ammunition, armor caches).
#include "net.h"
#include "item.h"
#include "player.h"
#include "pad.h"

extern const float D_00480548;

extern float lightIntensity[];          // per player: the glow of the spell effect and how fast it changes
extern float lightInc[];
extern float spellAlpha[];              // the effect's opacity
extern float spellAlphaInc[];

// Matched by the permuter farm (1 changed lines from the draft).
void playerClearSpellEffect(void) {
    for (int i = 0; i < nmPlayers; i++) {
        lightIntensity[i] = 0;
        lightInc[i] = 0;
        spellAlpha[i] = 0;
        lightInc[i] = 0;
        spellAlphaInc[i] = 0;
    }
}

void playerPlaySound(int slot, int sound);
void gameBuildCollisionPlanes(Point3 *p);
float distanceToPlane(Point3 *a, Point3 *b, Point3 *c);
extern Point3 gameFlatCollidePoints[];      // the four planes of the view frustum, as points and normals
extern Point3 gameFlatCollideNormals[];

// Spends `cost` of the player's energy; when there is not enough, the special attack in progress is cancelled and the
// "not enough" sound plays. Returns whether it was paid.
int Player::consumeEnergy(float cost)
{
    PlayerGold::Energy *e = &player[slot].energy;
    if (cost <= e->current) {
        e->current -= cost;
        return 1;
    }
    f470 = 0;
    if (f578 == 5)
        f578 = 2;
    playerPlaySound(slot, 4);
    return 0;
}

// Whether `p` is outside the view frustum (behind one of its four planes).
int Player::outsideFrustum(Point3 *p)
{
    gameBuildCollisionPlanes(p);
    for (int i = 0; i < 4; i++) {
        if (distanceToPlane(&gameFlatCollidePoints[i], &gameFlatCollideNormals[i], p) < 0.0f)
            return 1;
    }
    return 0;
}

// Whether the player may attack `other`: a creature that is not charmed, not an ally or a player-side object and not
// invulnerable (flags 8, 0x40, 0x1000000, flags64 0x4000000), unless the creature is marked friendly (flags64 0x800).
int Player::isEnemy(GameObject *other)
{
    int f = other->flags;
    Creature *c = (Creature *)other;
    if (!(f & 0x20))
        return 0;
    if (f & 8)
        return 0;
    if (f & 0x40)
        return 0;
    if (f & 0x1000000)
        return 0;
    if (c->charmTimer)
        return 0;
    long long state = c->flags64;
    if (state & 0x4000000)
        return 0;
    if (state & 0x800)
        return 0;
    return 1;
}

// Gets the player off a mount: the last animation slot is reset and the state returns to 2.
void Player::dismount()
{
    animation.slots[animation.count - 1].f10 = 1.0f;
    f578 = 2;
    f440 = frameNm;
    animation.slots[animation.count - 1].f14 = D_00480548;
}

// Whether the animation `name` of the player's resources is playing in one of its animation slots.
int Player::playerIsAnimPlaying(char *name)
{
    void *anim = lumpFindResource((char *)resources->id, name);
    for (int i = 0; i < animation.count; i++) {
        if (animation.slots[i].anim == anim)
            return 1;
    }
    return 0;
}

extern PlayerGold player[];

// The sound of a step: the flags of the item in hand (the first equipped one) pick the sound; 0x80000 when there is none.
void Player::footFallSound()
{
    int flags = 0x80000;
    item::description *d = player[slot].equipped[4];
    if (d || (d = player[slot].equipped[10]))
        flags = d->flags;
    gameFootstepSound(pos, quiet, 0, flags);
}

extern "C" {
char *strcpy(char *dst, const char *src);
char *strrchr(const char *s, int c);
unsigned int strlen(const char *s);
int strcmp(const char *a, const char *b);
int atoi(const char *s);
}

// Finds an entry of the equipment (or weapon) tables from a name like "helmet12": the name without its extension and trailing
// number picks the group, the number the entry of it. Returns 0 when there is none.
EqEntry *eqFind(char *name, int weapon)
{
    char buf[80];
    int nmGroups;
    EqGroup *groups;
    if (weapon) {
        nmGroups = nmWGroups;
        groups = wGroup;
    } else {
        nmGroups = nmEqGroups;
        groups = eqGroup;
    }
    strcpy(buf, name);
    if (strrchr(buf, '.'))
        *strrchr(buf, '.') = 0;
    if (!buf[0])
        return 0;
    char *p = buf + strlen(buf) - 1;
    while (p > buf && *p >= '0' && *p <= '9')
        p--;
    p++;
    int num = atoi(p);
    if (!*p)
        num = -1;
    *p = 0;
    for (int i = 0; i < nmGroups; i++) {
        if (!strcmp(buf, groups[i].name)) {
            for (int j = 0; j < groups[i].count; j++) {
                if (groups[i].entries[j].id == num)
                    return &groups[i].entries[j];
            }
        }
    }
    return 0;
}

// Whether player `p` can block with `action` (11 never): not with a bow in the hand, and only while holding something.
int playerCanBlock(int p, int action)
{
    item::description *weapon = player[p].equipped[2];
    if (action == 11)
        return 0;
    if (weapon && weapon->entry->weaponKind == 4)
        return 0;
    PlayerGold *g = &player[p];
    if (player[p].equipped[2])
        return 1;
    if (g->equipped[0])
        return 1;
    return player[p].equipped[3] != 0;
}

void gameNetKick(int a);

extern const char D_00464BA8[];         // "eqcache2.hdr"
extern const char D_00464BB8[];         // "eqcache.hdr"
extern const char D_00464BC8[];         // "eqCache header"
extern const char D_00464BD8[];         // "wcache.hdr"
extern const char D_00464BE8[];         // "wCache header"

extern "C" void *memset(void *dst, int c, unsigned int n);

extern const char D_004845C8[];         // "%s"
extern const char D_00464CA8[];         // "wcache.dat"
extern const char D_00464CB8[];         // "eqcache2.dat"
extern const char D_00464CC8[];         // "eqcache.dat"
extern "C" int sprintf(char *dst, const char *fmt, ...);
extern int drawFrameNm;
extern int cacheLoadValid;
extern int cacheLoadDelayTime;
extern char cacheLoadName[];
int cdIsBusy(void);
void cdLoadAsync(char *name, void *dest, char *result, int size, int offset);

extern const char D_004845B0[];         // "cloth"
extern const char D_004845B8[];         // "%s_%s"
extern const char D_00464BF8[], D_00464C08[], D_00464C18[], D_00464C28[], D_00464C38[];
extern const char D_00464C48[], D_00464C58[], D_00464C68[], D_00464C80[], D_00464C98[];
extern char *racePrefix[10];
extern "C" char *strstr(const char *s, const char *sub);

#ifdef NONMATCHING
// Draft, 166/237 aligned (0x39c vs 0x3b4): the logic is right (data statics, loops, memAlloc part); retail keeps the item
// table pointer in a3 at first and the race on the stack, and orders the callee-saved registers differently (s6 first), so
// the register assignment and the layout of the two strstr branches differ.
// Sizes the armour caches of player `p` for the race `race`: for each cache slot, the largest piece of equipment any item could
// put there, then a memAlloc block of that size for it.
void playerAllocateArmorCache(int p, int race)
{
    static int equipmentSlot2Cache[18] = {7, 8, 6, 9, 0, -1, -1, -1, -1, 2, 1, 3, 4, 5, -1, -1, -1, -1};  // .1137
    static char *armorName[10] = {(char *)D_00464BF8, (char *)D_00464C08, (char *)D_00464C18, (char *)D_00464C28,
                                  (char *)D_00464C38, (char *)D_00464C48, (char *)D_00464C58, (char *)D_00464C68,
                                  (char *)D_00464C80, (char *)D_00464C98};  // .1138
    int need[10];
    char buf[160];
    memset(need, 0, sizeof(need));
    for (item::itemTableEntry *e = item::itemTable; e->name; e++) {
        if (!e->texture)
            continue;
        int slot = equipmentSlot2Cache[e->armorKind];
        if (slot == -1)
            continue;
        if ((unsigned)(slot - 6) < 4)
            strcpy(buf, e->texture);
        else {
            if ((unsigned)(race - 6) < 2) {
                if (!strstr(e->texture, D_004845B0))
                    continue;
            } else if (strstr(e->texture, D_004845B0))
                continue;
            sprintf(buf, (char *)D_004845B8, racePrefix[race], e->texture);
        }
        while (buf[strlen(buf) - 1] >= '0' && buf[strlen(buf) - 1] <= '9')
            buf[strlen(buf) - 1] = 0;
        EqGroup *group = 0;
        if (cache_007CB770[slot][p].isWeapon) {
            for (int i = 0; i < nmWGroups; i++) {
                if (!strcmp(buf, wGroup[i].name)) {
                    group = &wGroup[i];
                    break;
                }
            }
        } else {
            for (int i = 0; i < nmEqGroups; i++) {
                if (!strcmp(buf, eqGroup[i].name)) {
                    group = &eqGroup[i];
                    break;
                }
            }
        }
        if (!group)
            continue;
        for (int j = 0; j < group->count; j += 2) {
            int bytes = ((group->entries[j].size + group->entries[j + 1].size) << 11) + 0x7FF & ~0x7FF;
            if (need[slot] < bytes)
                need[slot] = bytes;
        }
    }
    if (need[7] > need[8])
        need[8] = need[7];
    for (int i = 0; i < 10; i++) {
        ArmorCache *c = &cache_007CB770[i][p];
        c->mem = memAlloc(need[i], armorName[i]);
        c->size = need[i];
        c->texIndex = race + 1;
        c->small = nmPlayers >= 2 || coreForceSmallCharacters;
    }
}
#endif

#ifdef NONMATCHING
// Draft, 90/134 aligned, same size: the logic and layout agree; retail keeps `c` in s0 and the texture pointer in s1 (shared
// with `loading`), we have them swapped (rasolve: 123/134 by allocating `c` first; swapping the two stores to *model / *tex
// does not do it), and the weapon/equipment cdLoadAsync branches are laid out differently.
// Gives the model and texture of the piece of equipment `name` if the cache `c` holds it; otherwise asks for it to be loaded
// from the cache file (one cache at a time, a few frames apart) and returns nothing until it has arrived.
void cacheEquipment(char *name, ArmorCache *c, _modelHeader **model, _texture **tex)
{
    if (c->loaded && !strcmp(name, c->name)) {
        *tex = (_texture *)c->mem;
        *model = (_modelHeader *)((char *)c->mem + c->modelOffset);
        return;
    }
    *model = 0;
    *tex = 0;
    ArmorCache *loading = cacheLoadCache;
    if (!loading) {
        char buf[64];
        if (c->retryDelay) {
            c->retryDelay--;
            return;
        }
        sprintf(buf, (char *)D_004845C8, name);
        if (eqFind(buf, c->isWeapon)) {
            cacheLoadValid = c->loaded;
            cacheLoadDelayTime = drawFrameNm;
            cacheLoadCache = c;
            strcpy(cacheLoadName, name);
            c->loading = 0;
            c->loaded = 0;
        } else
            c->retryDelay = 600;
    } else {
        if (drawFrameNm - cacheLoadDelayTime < 4)
            return;
        if (!loading->loading) {
            if (cdIsBusy())
                return;
            if (cacheLoadValid)
                textureFreeTexture((_texture *)loading->mem);
            loading->loading = 1;
            EqEntry *e = eqFind(cacheLoadName, loading->isWeapon);
            int modelOffset = (e[1].offset << 11) - (e[0].offset << 11);
            int size = modelOffset + (e[1].size << 11);
            if (loading->isWeapon) {
                cdLoadAsync((char *)D_00464CA8, loading->mem, &cacheCdDone, size, e[0].offset << 11);
                loading->modelOffset = modelOffset;
            } else {
                cdLoadAsync(loading->small ? (char *)D_00464CB8 : (char *)D_00464CC8, loading->mem, &cacheCdDone, size,
                            e[0].offset << 11);
                loading->modelOffset = modelOffset;
            }
        } else {
            if (!cacheCdDone)
                return;
            textureInitTexture((_texture *)loading->mem);
            modelInitModel((char *)loading->mem + loading->modelOffset);
            strcpy(loading->name, cacheLoadName);
            loading->loaded = 1;
            cacheLoadCache = 0;
        }
    }
}
#endif

extern int gamePlayersPresent;
extern char interfaceOn;

// Asks for the piece `d` of the armour in `cache` (its picture name, without the extension, names it).
static inline void loadPiece(ArmorCache *cache, char (*names)[0x80], int k, PlayerGold *g, item::description *d,
                             _modelHeader **model, _texture **tex)
{
    if (gamePlayersPresent && d->entry->texture) {
        char *name = names[k];
        item::getPicName(name, g->texIndex, d);
        name[strlen(name) - 4] = 0;
        cacheEquipment(name, cache, model, tex);
    }
}

#ifdef NONMATCHING
// Draft, 178/289 aligned (0x484 vs 0x434): the cases are laid out like retail's (each tests gamePlayersPresent and the texture
// itself, then jumps to a shared getPicName/strlen/cacheEquipment tail) but retail keeps `&tex` in s3 from the start of each
// case, the player's slot in s5 and the pointer to the player in s4, and its tail is merged more tightly (smaller).
// Asks for the model and texture of every piece of equipment the player wears to be loaded into its armour cache, and
// returns whether one of them is not there yet.
int Player::preCacheArmor()
{
    _modelHeader *model = 0;
    _texture *tex = 0;
    int missing = 0;
    char names[7][0x80];
    PlayerGold *g = &player[slot];
    for (int i = 0; i < 16; i++) {
        if (!g->equipped[i])
            continue;
        item::description *weapon = g->weaponSets[g->weaponSet];
        if (weapon && i == 3 && weapon->entry->weaponKind == 4)
            continue;
        item::description *d = g->equipped[i];
        item::itemTableEntry *e = d->entry;
        int kind = e->armorKind;
        if (kind == 8 || kind == 5 || kind == 6 || kind == 7)
            continue;
        if (!interfaceOn && (levelFlags & 0x10000000)) {
            if (kind == 2 || kind == 0 || kind == 3)
                continue;
        }
        char *name;
        ArmorCache *cache;
        switch (i) {
        case 3:
            cache = &cache_007CB770[9][slot];
            name = names[6];
            if (!gamePlayersPresent) {
                tex = 0;
                model = 0;
            } else if (e->texture) {
                item::getPicName(name, g->texIndex, d);
                name[strlen(name) - 4] = 0;
                cacheEquipment(name, cache, &model, &tex);
            } else {
                model = (_modelHeader *)item::globalItem[e->proxyMeshId].resource0;
                tex = (_texture *)item::globalItem[e->proxyMeshId].resource1;
            }
            break;
        case 4:
            loadPiece(&cache_007CB770[0][slot], names, 0, g, d, &model, &tex);
            break;
        case 9:
            loadPiece(&cache_007CB770[2][slot], names, 2, g, d, &model, &tex);
            break;
        case 10:
            loadPiece(&cache_007CB770[1][slot], names, 1, g, d, &model, &tex);
            break;
        case 11:
            loadPiece(&cache_007CB770[3][slot], names, 3, g, d, &model, &tex);
            break;
        case 12:
            loadPiece(&cache_007CB770[4][slot], names, 4, g, d, &model, &tex);
            break;
        case 13:
            loadPiece(&cache_007CB770[5][slot], names, 5, g, d, &model, &tex);
            break;
        default:
            model = (_modelHeader *)item::globalItem[item::getProxyMeshId(d)].resource0;
            tex = (_texture *)item::globalItem[item::getProxyMeshId(d)].resource1;
            break;
        }
        if (!model || !tex)
            missing = 1;
    }
    return missing;
}
#endif

// Frees the armour caches of the four players, waiting for a load that is still running, and the equipment headers.
void playerDeallocateArmorCaches(void)
{
    if (cacheLoadCache) {
        while (!cacheCdDone)
            cdWait();
        cacheLoadCache = 0;
    }
    for (int p = 0; p < 4; p++) {
        for (int s = 0; s < 10; s++) {
            ArmorCache *c = &cache_007CB770[s][p];
            if (c->mem) {
                memFree(c->mem);
                c->mem = 0;
                c->loaded = 0;
            }
            memset(c, 0, sizeof(ArmorCache));
        }
    }
    if (eqLumpHeader) {
        memFree(eqLumpHeader);
        eqLumpHeader = 0;
    }
    if (wLumpHeader) {
        memFree(wLumpHeader);
        wLumpHeader = 0;
    }
}

// Whether every player's cached armour was built for the player's texture set and for the current character size.
int playerCheckArmorCacheRaces(void)
{
    for (int i = 0; i < nmPlayers; i++) {
        if (cache_007CB770[0][i].texIndex != player[i].texIndex + 1)
            return 0;
        if (cache_007CB770[0][i].small != (nmPlayers >= 2 || coreForceSmallCharacters))
            return 0;
    }
    return 1;
}

// Loads the headers of the equipment and weapon caches from the disc and turns their offsets into pointers.
void playerInitArmorCache(void)
{
    int size;
    int small = nmPlayers >= 2 || coreForceSmallCharacters;
    char *name = small ? (char *)D_00464BA8 : (char *)D_00464BB8;
    cdDirectoryLookup(name, 0, &size, 0);
    size = (size + 0x7FF) & ~0x7FF;
    eqLumpHeader = (char *)memAlloc(size, (char *)D_00464BC8);
    cdLoad(name, eqLumpHeader, size, 0);
    nmEqGroups = *(int *)eqLumpHeader;
    eqGroup = (EqGroup *)(eqLumpHeader + 4);
    for (int i = 0; i < nmEqGroups; i++) {
        eqGroup[i].name += (int)eqLumpHeader;
        eqGroup[i].entries = (EqEntry *)((char *)eqGroup[i].entries + (int)eqLumpHeader);
    }
    char *wname = (char *)D_00464BD8;
    cdDirectoryLookup(wname, 0, &size, 0);
    size = (size + 0x7FF) & ~0x7FF;
    wLumpHeader = (char *)memAlloc(size, (char *)D_00464BE8);
    cdLoad(wname, wLumpHeader, size, 0);
    nmWGroups = *(int *)wLumpHeader;
    wGroup = (EqGroup *)(wLumpHeader + 4);
    for (int i = 0; i < nmWGroups; i++) {
        wGroup[i].name += (int)wLumpHeader;
        wGroup[i].entries = (EqEntry *)((char *)wGroup[i].entries + (int)wLumpHeader);
    }
    for (int p = 0; p < 4; p++) {
        cache_007CB770[6][p].isWeapon = 1;
        cache_007CB770[5][p].isWeapon = 1;
        cache_007CB770[9][p].isWeapon = 1;
        cache_007CB770[7][p].isWeapon = 1;
        cache_007CB770[8][p].isWeapon = 1;
    }
}

// Brings player `p` back to life at `at`: the old player object is replaced by a new one built on a free spot nearby, facing a
// random way, with half of its maximum health.
void playerRaisePlayer(int p, Point3 at)
{
    if (netPlayerIsLocal(p))
        gameNetKick(1);
    delete player[p].creature;
    Player *np = (Player *)blockAlloc(sizeof(Player));
    if (np)
        new (np) Player(objectFindEmptySpot(at, 0x60, 0x18, 0), syncRand(), p, 0);
    player[p].hp = player[p].hpv.maxHp * 0.5f;
    ((Player *)player[p].creature)->resurectEffect();
}

extern int localPlayersAlive[4];
extern int localNmPlayersAlive;
extern int actionButton[4];
extern pad netLocalPad[4];
extern const char D_00464E18[];         // "jumpgate"
extern const char D_004662D8[];         // "pausemenu"
extern int gameControlPaused;
extern char hudNetWaiting;
extern char recallOn;
int gameIsPaused(void);
int DLG_Active(void);
int engineTaskActive(char *name);
int netGetCameraCustomControl(int player);
void msgHudRecall(char c);

// Reads the recall key of every local player: pressing the action button together with button 0x100 calls the recall menu, as
// long as nothing else (a pause, a dialog, a jump gate, a camera cut...) has the player's attention.
void playerCheckRecallHotKey(void)
{
    for (int i = 0; i < localNmPlayersAlive; i++) {
        int p = localPlayersAlive[i];
        Player *pl = (Player *)player[p].creature;
        if (gameControlPaused)
            continue;
        if (gameIsPaused())
            continue;
        if (DLG_Active())
            continue;
        if (pl->f4A4)
            continue;
        if (recallOn)
            continue;
        if (hudNetWaiting)
            continue;
        if (netGetCameraCustomControl(p))
            continue;
        if (engineTaskActive((char *)D_00464E18))
            continue;
        if (engineTaskActive((char *)D_004662D8))
            continue;
        if (pl->f530)
            continue;
        if (pl->flags & 0x400000)
            continue;
        if (!(netLocalPad[p].buttons & actionButton[p]))
            continue;
        if (!(netLocalPad[p].pressed & 0x100))
            continue;
        msgHudRecall(p);
    }
}

extern const char D_00466248[], D_00466230[], D_00466220[], D_00466208[], D_004661F0[], D_004661E0[];
extern const char D_004661C8[], D_004661B0[], D_00465F20[], D_004661A0[], D_00466190[], D_00466180[];
extern const char D_00466170[], D_00466160[], D_00466150[], D_00466140[], D_00466130[], D_00465F08[];
extern int manaPotionsLeft[4];
extern int healthPotionsLeft[4];

// How many potions of the nine kinds of mana (`mana` = 1) or health potions player `p` carries on the third inventory page.
int playerGetPotionsLeft(int p, int mana)
{
    static char *potionType[18] = {
        (char *)D_00466248, (char *)D_00466230, (char *)D_00466220, (char *)D_00466208, (char *)D_004661F0,
        (char *)D_004661E0, (char *)D_004661C8, (char *)D_004661B0, (char *)D_00465F20, (char *)D_004661A0,
        (char *)D_00466190, (char *)D_00466180, (char *)D_00466170, (char *)D_00466160, (char *)D_00466150,
        (char *)D_00466140, (char *)D_00466130, (char *)D_00465F08};  // .1289
    int left = 0;
    int first = mana ? 0 : 9;
    PlayerGold *g = &player[p];
    for (int i = first; i < first + 9; i++) {
        for (int j = 0; j < g->pages[2].used; j++) {
            PlayerGold::InvEntry *d = &g->invEntries(2)[j];
            if (!strcmp(d->entry->name, potionType[i]))
                left += d->quantity;
        }
    }
    if (mana == 1)
        manaPotionsLeft[p] = left;
    else
        healthPotionsLeft[p] = left;
    return left;
}

extern char netPrediction;
extern char thereIsACutPlayer;
void enumerateAlivePlayers(void);

#ifdef NONMATCHING
// Draft, 63/89 aligned (0x164 vs 0x15c): the body matches; the member destructors are laid out as in retail (list574,
// anim54C, light4F4, light4B8, list4A8, then slots3C8 backwards) but retail keeps `this` in s1 and computes the array pointer
// (this + 0x3C8, s2) before the first member destructor, so its null check stays a compare against s2; ours holds `this` in s2
// and folds the check into `this == -968`.
// Takes the player's object out of the player table (unless the net prediction owns it) and refreshes the alive list.
Player::~Player()
{
    if (!netPrediction) {
        if (!f452)
            player[slot].creature = 0;
        else
            thereIsACutPlayer = 0;
        for (int i = 0; i < 5; i++)
            player[slot].f5574[i] = 0;
    }
    enumerateAlivePlayers();
}
#endif

extern const float D_004803C0;
extern const float D_004803C4;
extern const float D_004803C8;
extern const float D_004803CC;

#ifdef NONMATCHING
// Draft, 109/119 aligned, same size: the attribute search is the inlined getAttribute (item.h); only the two float registers
// differ (retail: 0.0 in f21 and the rate constant in f22, ours the other way round). tools/regalloc/rasolve.py says an
// allocation order alone gives retail (two temporaries swapped). Player::playerRegenerateEnergy (0x200 feat, attribute 12,
// fields 0xC4-0xD0, byte 0x465) has the same shape.
// The health the player regenerates in a frame: a share of the maximum health that the regeneration feat (0x10), the gear
// bonus and the equipped items' attribute 11 raise; then the pool of health a potion left is paid out.
void Player::playerRegenerateHealth()
{
    if (flags & 0x20000)
        return;
    PlayerGold *g = &player[slot];
    if (g->hp <= 0)
        return;
    if (g->hp < g->hpv.maxHp) {
        float rate = g->hpv.maxHp * D_004803C0;
        float rank = playerGetFeatRank(slot, 0x10);
        if (rank > 0)
            rate *= rank * D_004803C4 + D_004803C8;
        rate += healthRegenBonus * D_004803C0;
        for (int i = 0; i < 16; i++) {
            item::description *d = g->equipped[i];
            if (!d || !d->entry)
                continue;
            rate *= getAttribute(d, 11) * D_004803CC + 1.0f;
        }
        g->hp += rate;
        if (g->hp > g->hpv.maxHp)
            g->hp = g->hpv.maxHp;
    }
    if (g->hpv.healthPool > 0) {
        g->hp += g->healthPoolStep;
        if (g->hp > g->hpv.maxHp) {
            g->hp = g->hpv.maxHp;
            g->hpv.healthPool = 0;
        }
        g->hpv.healthPool -= g->healthPoolStep;
        if (g->hpv.healthPool < 0)
            g->hpv.healthPool = 0;
    }
}
#endif

int playerGetSkillRank(int p, int id);
extern const float D_004803A8,D_004803AC, D_004803B0, D_004803B4, D_004803B8, D_004803BC;

#ifdef NONMATCHING
// Draft, 141/152 aligned, same size: only the float registers differ, as in playerRegenerateHealth (retail: 0.0 in f21 and
// the rate constant in f22; ours the other way round).
// The energy the player regenerates in a frame: a share of the maximum energy that the energy feat (0x200), the gear bonus,
// the equipped items' attribute 12, the Blessed spell and the regeneration skill raise; then the pool of energy left is paid out.
void Player::playerRegenerateEnergy()
{
    if (flags & 0x20000)
        return;
    PlayerGold *g = &player[slot];
    if (g->hp <= 0)
        return;
    if (g->energy.current < g->energy.max) {
        float rate = g->energy.max * D_004803A8;
        float rank = playerGetFeatRank(slot, 0x200);
        if (rank > 0)
            rate *= rank * D_004803AC + D_004803B0;
        rate += energyRegenBonus * D_004803A8;
        if (g->charClass == 0)
            rate = 0;
        for (int i = 0; i < 16; i++) {
            item::description *d = g->equipped[i];
            if (!d || !d->entry)
                continue;
            rate *= getAttribute(d, 12) * D_004803B4 + 1.0f;
        }
        SpellBlessed *blessed = (SpellBlessed *)checkIfSpellIsRunning(typeid(SpellBlessed));
        if (blessed)
            rate += rate * (blessed->getRegenAmount() * D_004803B8);
        int regen = playerGetSkillRank(slot, 0x13);
        if (regen)
            rate += rate * (skills[19]->getRegenAmount(regen) * D_004803BC);
        g->energy.current += rate;
        if (g->energy.current > g->energy.max)
            g->energy.current = g->energy.max;
    }
    if (g->energy.pool > 0) {
        g->energy.current += g->energyPoolStep;
        if (g->energy.current > g->energy.max) {
            g->energy.current = g->energy.max;
            g->energy.pool = 0;
        }
        g->energy.pool -= g->energyPoolStep;
        if (g->energy.pool < 0)
            g->energy.pool = 0;
    }
}
#endif

extern int fadeTimer[4][7];           // per player: the countdowns and heights of the fading HUD icons
extern int fadeIconY[4][7];
extern int abilityTable[5][4];          // per class: the starting attributes
void playerRecomputeWeight(int p);
void setupDefaultEquipment(int p);

#ifdef NONMATCHING
// Draft, 74/393 aligned (0x4b8 vs 0x664): all stores and offsets are retail's, but retail recomputes `&player[p]` for every block
// of stores where ours keeps one pointer, so it is 0x1ac bytes shorter. Spelling every access `player[p].x` (no local pointer)
// gets 118/393 at 0x550; the rest is the stores' scheduling. Not done as is: the real source is probably a chain of inlined
// initialisers.
// The state of a new character in slot p: everything cleared, the starting values of its class (hit points and energy by
// class, 10 energy, 500 gold, 125 weight capacity), the attributes from `stats` or from the class table.
void playerInit(int p, int race, char *name, signed char look0, signed char look1, signed char look2, signed char look3,
                char *stats)
{
    PlayerGold *g = &player[p];
    memset(g, 0, sizeof(PlayerGold));
    g->f0A8 = 0xAA;
    g->f0E7 = 0xAA;
    *(char *)&g->skills[67].rank = 0xAA;
    for (int i = 0; i < 64; i++) {
        g->skills[i].id = -1;
        g->skills[i].rank = -1;
    }
    g->texIndex = race;
    if (race < 2)
        g->charClass = 0;
    else if (race == 8 || race == 9)
        g->charClass = 2;
    else if (race == 4 || race == 5)
        g->charClass = 1;
    else if (race == 2 || race == 3)
        g->charClass = 3;
    else if (race == 6 || race == 7)
        g->charClass = 4;
    else
        g->charClass = 3;
    for (int i = 0; i < 7; i++) {
        fadeTimer[p][i] = 0;
        fadeIconY[p][i] = 0;
    }
    for (int i = 0; i < 64; i++)
        for (int page = 2; page >= 0; page--)
            g->invEntries(page)[i].entry = 0;
    g->pages[0].used = 0;
    g->pages[1].used = 0;
    g->pages[2].used = 0;
    strcpy(g->savedLevel, "None");
    g->energy.max = 10.0f;
    g->energy.pool = 0;
    g->energy.current = 10.0f;
    g->gold = 500;
    g->energyPoolStep = 0.075f;
    g->healthPoolStep = 0.075f;
    g->carry.maxWeight = 125.0f;
    g->carry.weight = 0;
    g->f0F2 = 1;
    g->abilityPoints = 0;
    g->f0F1 = 0;
    for (int i = 63; i >= 0; i--)
        g->featRank[i] = 0;
    g->f0E4[0] = 0;
    g->f0E4[1] = 0;
    g->f0E4[2] = 0;
    g->f0E0 = 0;
    g->attack = 11;
    g->damageMax = 2;
    g->damageMin = 1;
    g->f0DC = 1;
    g->hpv.healthPool = 0;
    g->f05C = 0;
    g->level = 1;
    g->f058 = 1;
    g->f4560 = 0;
    g->creature = 0;
    g->f556C = -1;
    g->f5568 = 0;
    g->animSet = 5;
    for (int i = 15; i >= 0; i--)
        g->equipped[i] = 0;
    g->f5BF0 = 0;
    g->f5C16 = 0;
    g->f5BF4 = 0;
    g->spellButtons = 0;
    g->weaponSet = 0;
    g->f5C1C = 0;
    g->f5C1D = 1;
    g->f5C00[3] = 0;
    g->f5C00[0] = 0;
    for (int i = 1; i >= 0; i--)
        g->weaponSets[i] = 0;
    for (int i = 14; i >= 0; i--) {
        g->timers()[i].active = 0;
        g->timers()[i].id = -1;
    }
    g->f5C00[1] = 0;
    g->quickSpellStep = 0;
    g->hp = g->hpv.maxHp;
    g->f5C00[2] = 0;
    g->energy.current = g->energy.max;
    g->carry.weight = 0;
    if (stats) {
        g->baseAttr[0] = stats[0];
        g->baseAttr[1] = stats[1];
        g->baseAttr[2] = stats[2];
        g->baseAttr[3] = stats[3];
    } else {
        g->baseAttr[0] = abilityTable[g->charClass][0];
        g->baseAttr[1] = abilityTable[g->charClass][1];
        g->baseAttr[2] = abilityTable[g->charClass][2];
        g->baseAttr[3] = abilityTable[g->charClass][3];
    }
    playerRecomputeWeight(p);
    strcpy(g->name, name);
    g->look3 = look3;
    g->look0 = look0;
    g->look1 = look1;
    g->look2 = look2;
    if (g->charClass == 0) {
        g->hp = 53.0f;
        g->energy.current = 16.0f;
    } else if (g->charClass == 1) {
        g->hp = 53.0f;
        g->energy.current = 25.0f;
    } else if (g->charClass == 2) {
        g->hp = 53.0f;
        g->energy.current = 35.0f;
    } else if (g->charClass == 3) {
        g->hp = 53.0f;
        g->energy.current = 21.0f;
    } else if (g->charClass == 4) {
        g->hp = 53.0f;
        g->energy.current = 40.0f;
    }
    playerRecomputeAbilityModifiers();
    setupDefaultEquipment(p);
}
#endif

extern const char D_00464B48[];         // "dhs_idled.anm"
extern const char D_00464B58[];         // "dha_idled.anm"
extern const char D_00464B68[];         // "l_idled.anm"
extern const char D_00464B78[];         // "b_idled.anm"
extern const char D_00464B88[];         // "dw_idled.anm"
extern const char D_00464B98[];         // "ohw_idled.anm"

#ifdef NONMATCHING
// Draft, 62/115 aligned (0x1cc vs 0x1c0), up from 36/116: retail has no loop (the three slots are unrolled; a `for k` loop was
// 0x1d0), the call is written in every name arm (`lumpFindResource(player[p].creature->resources->id, name)`; the first arm,
// animSet 1, uses the saved `c` instead) and the creature is read again after the call through `g` (the callee-saved pointer).
// What is left is the register numbering of the prologue (retail: p * 0x5DB0 in a2, &player in a3, creature in t0).
// (older notes, with a local PlayerGold *g for the reads before the call): the logic and field offsets agree (slot 0 f08/f10 = 1, flags 0x1205, slots 1-3 get
// resources[8 + 13 * animSet + k], slot 4 f08/f10 cleared); retail keeps the creature pointer in t0 (a caller-saved register,
// re-read after the lumpFindResource call) with the player base and index kept in a3/a2, and its stores run in a scheduled order.
// An earlier version with the stores in retail's order and a local PlayerGold pointer was 41/112 at 0x1b4.
// Puts the first four animation slots of a living player back to its idle set (weapon style `animSet`) and clears the rest.
void resetPlayerAnimations(int p)
{
    PlayerGold *g = &player[p];
    Player *c = (Player *)g->creature;
    if (!c)
        return;
    if (g->hp <= 0)
        return;
    int base = g->animSet * 13;
    c->animation.slots[0].f08 = 1.0f;
    c->animation.slots[0].f10 = 1.0f;
    c->animation.slots[0].flags = 0x1205;
    if (c->f452) {
        void *idle;
        if (g->animSet == 1)
            idle = lumpFindResource((char *)c->resources->id, (char *)D_00464B48);
        else if (g->animSet == 2)
            idle = lumpFindResource((char *)player[p].creature->resources->id, (char *)D_00464B58);
        else if (g->animSet == 3)
            idle = lumpFindResource((char *)player[p].creature->resources->id, (char *)D_00464B68);
        else if (g->animSet == 4)
            idle = lumpFindResource((char *)player[p].creature->resources->id, (char *)D_00464B78);
        else if (g->animSet == 7)
            idle = lumpFindResource((char *)player[p].creature->resources->id, (char *)D_00464B88);
        else
            idle = lumpFindResource((char *)player[p].creature->resources->id, (char *)D_00464B98);
        c = (Player *)g->creature;
        c->animation.slots[0].anim = (AnimData *)idle;
    } else
        c->animation.slots[0].anim = c->resources[base + 8].anim;
    c->animation.slots[1].anim = c->resources[base + 9].anim;
    c->animation.slots[1].f08 = 0;
    c->animation.slots[1].f10 = 0;
    c->animation.slots[1].flags = 0x1205;
    c->animation.slots[2].anim = c->resources[base + 10].anim;
    c->animation.slots[2].f08 = 0;
    c->animation.slots[2].f10 = 0;
    c->animation.slots[2].flags = 0x1205;
    c->animation.slots[3].anim = c->resources[base + 11].anim;
    c->animation.slots[3].f08 = 0;
    c->animation.slots[3].f10 = 0;
    c->animation.slots[3].flags = 0x1205;
    c->animation.slots[4].f08 = 0;
    c->animation.slots[4].f10 = 0;
    animResetFramestates(&c->animation);
}
#endif

extern const float D_004804E8;

#ifdef NONMATCHING
// Draft, 43/62 aligned (0xf0 vs 0xf8): the same near miss as Creature::creatureAdvanceAnimation (two calls give retail's argument
// set-ups; `at = &pos; if (flags & 0x200000) at = 0;` gives retail's movn where the ternary gave a movz; retail merges the two
// calls into one jal (nop in its delay slot) and keeps `at` in a2 and the mask in a1; a single call is 19/62).
// Plays the animation for `dt` (slowed by the slow effect) and turns the velocity it produced to the player's heading.
int Player::playerAdvanceAnimation(float dt)
{
    Point3 *at = &pos;
    if (flags & 0x200000)
        at = 0;
    int result;
    if ((unsigned char)(slowPct - 1) < 60) {
        dt = dt * (float)(60 - slowPct) * D_004804E8;
        result = animAdvanceAnimationTime(&animation, dt, at, &vel, 0);
    } else
        result = animAdvanceAnimationTime(&animation, dt, at, &vel, 0);
    float c = icos(heading - 0x4000);
    float s = isin(heading - 0x4000);
    float x = vel.x;
    float y = vel.y;
    vel.x = -x * c + y * s;
    vel.y = -x * s - y * c;
    return result;
}
#endif

extern const float D_00480490;
extern const float D_00480494;
extern const float D_00480498;

// Changes the player's state: 0 goes to the idle animation, 1 to the ready stance (speed 80).
void Player::setState(int state)
{
    int base = player[slot].animSet * 13;
    switch (state) {
    case 0:
        if (levelFlags & 0x10000000) {
            animAddTransitionTo(&animation, (AnimationHeader *)resources[4].anim, D_00480490, 3);
        } else {
            animAddTransitionTo(&animation, (AnimationHeader *)resources[base + 8].anim, D_00480494, 3);
        }
        f578 = 0;
        break;
    case 1:
        moveSpeed = 80.0f;
        resetRouting();
        if (f578 != state)
            animAddTransitionTo(&animation, (AnimationHeader *)resources[base + 9].anim, D_00480498, 3);
        animGlobalSync(&animation);
        f578 = state;
        break;
    }
}

// While charging (state 9) the player runs into things with its charge spell: the enemy in front of it at about the same height
// is hit, anything else only ends the charge.
void Player::msg_collision(GameObject *other)
{
    if (flags & 0x20000)
        return;
    if (f578 != 9)
        return;
    SpellCharge *charge = (SpellCharge *)checkIfSpellIsRunning(typeid(SpellCharge));
    if ((other->flags & 0x1000220) == 0x20 && fabsf(other->pos.z - pos.z) < 60.0f) {
        charge->hitSomething(other);
        return;
    }
    charge->hitSomething(0);
}

extern int weaponToggleButton[4];
extern int blockButton[4];
extern const float D_0048054C;
extern const float D_00480550;

// Dodging: the weapon-toggle button went down while the block button is held.
void Player::playerEvadeHandler(pad *p)
{
    if (levelFlags & 0x10000000)
        return;
    if (!canEvade)
        return;
    if ((p->pressed & weaponToggleButton[slot]) && (p->buttons & blockButton[slot])) {
        f578 = 11;
        int set = player[slot].animSet;
        f476 = 0x2F;
        AnimationHeader *evade = (AnimationHeader *)resources[set * 13 + 20].anim;
        animAddOneShot(&animation, evade, D_0048054C, D_00480550, 0x808);
    }
}

extern int spellButton1[4];
extern int spellButtonUp[4];
extern int spellButtonDown[4];

// Quick spell selection: unless the spell button is held, the player is in state 5 or a step is already waiting, the up and
// down buttons ask for the previous or the next spell.
void Player::playerNewQuickSpellToggle(pad *p)
{
    PlayerGold *g = &player[slot];
    if (p->buttons & spellButton1[slot])
        return;
    if (((Player *)player[slot].creature)->f578 == 5)
        return;
    if (g->quickSpellStep)
        return;
    if (p->pressed & spellButtonUp[slot])
        g->quickSpellStep = -1;
    else if (p->pressed & spellButtonDown[slot])
        g->quickSpellStep = 1;
}

void equipItem(int slot, item::description *d, int a);

#include "vec.h"
extern int gameMultiPlayerMarkersOn;
extern _texture *haloTexture5;
extern const float D_00480518, D_0048051C, D_00480520;

#ifdef NONMATCHING
// Draft, 136/178 aligned, same size: retail keeps the outgoing Point3 at sp+0 and `off` at sp+0x10 (ours the other way round)
// and numbers the colour/alpha/texture registers differently. `pos + off` (vec.h) is what puts `off` in memory.
// In a multi-player game, a ring of 45 sprites around the player's feet in the player's marker colour (white-flashing when the
// health is low), pulsing in size and opacity.
void Player::maybeDrawMultiPlayerMarkers()
{
    if (f530 || nmPlayers == 1 || !gameMultiPlayerMarkersOn)
        return;
    if (netGetCameraCustomControl(slot) && !(flags & 0x400000))
        return;
    if (DLG_Active())
        return;
    if (player[slot].hp <= 0)
        return;
    Point3 off;
    off.z = 0;
    float degrees = D_00480518;
    float pulse = isin((slot * 500 + frameNm % 0x10000) * 0x232);
    float radius = pulse + 20.0f;
    int alpha = (int)(pulse * 14.0f + 57.0f);
    PlayerGold *g = &player[slot];
    _texture *tex = haloTexture5;
    int r, gr, b;
    if (g->hp / g->hpv.maxHp < D_0048051C && (frameNm & 2)) {
        r = 0;
        gr = 0;
        b = 0;
    } else if (slot == 0) {
        r = 0xB6;
        gr = 0x2F;
        b = 0x3A;
    } else if (slot == 1) {
        r = 0x18;
        gr = 0xD9;
        b = 0x1E;
    } else if (slot == 2) {
        r = 0xD8;
        gr = 0xDB;
        b = 0x21;
    } else {
        r = 0x47;
        gr = 0x3D;
        b = 0xD1;
    }
    for (int i = 0; i < 360; i += 8) {
        short angle = (short)(int)(i * degrees);
        off.x = radius * isin(angle);
        off.y = radius * icos(angle);
        Point3 at = pos + off;
        P_FaceSprite(at, 6.0f, D_00480520, r, gr, b, alpha, tex, 0, 0);
    }
}
#endif

#ifdef NONMATCHING
// Draft, 140/185 aligned (0x2c4 vs 0x2e4): retail keeps the pad in t2 and re-reads the state and `player` base (t3) in the
// block-button test, and ours spends fewer instructions there; the later weapon-set loops line up. equipItem takes three
// arguments (its mangled name) although retail leaves the `busy` flag in a3 when it calls it.
// Switches between the two weapon sets (toggle button; backwards when pressed with no request pending) and equips the first
// set that has an item, then recomputes the damage. While block is held the weapons are not touched when one is in use.
void Player::playerNewQuickToggle(pad *p)
{
    PlayerGold *g = &player[slot];
    int busy;
    int tries = 0;
    if (f578 == 11 || f578 == 8)
        g->weaponToggle = 0;
    if (p->buttons & blockButton[slot]) {
        busy = 0;
        if (f578 != 11 && (!player[slot].equipped[2] || player[slot].equipped[2]->entry->weaponKind != 4)) {
            busy = 1;
            if (!player[slot].equipped[2] && !player[slot].equipped[0])
                busy = player[slot].equipped[3] != 0;
        }
        if (busy)
            return;
    }
    if (!(levelFlags & 0x10000000)) {
        if ((unsigned)(f578 - 2) >= 2) {
            if (p->pressed & weaponToggleButton[slot])
                g->weaponToggle = 1;
        }
        if (f578 == 2) {
            if (g->weaponToggle) {
                g->weaponToggle = 0;
                do {
                    g->weaponSet++;
                    if (g->weaponSet >= 2)
                        g->weaponSet = 0;
                    tries++;
                } while (!g->weaponSets[g->weaponSet] && tries < 3);
            } else if (p->pressed & weaponToggleButton[slot]) {
                busy = 1;
                do {
                    g->weaponSet--;
                    if (g->weaponSet < 0)
                        g->weaponSet = 1;
                    tries++;
                } while (!g->weaponSets[g->weaponSet] && tries < 3);
            }
            int active = g->weaponSet;
            item::description *set = g->weaponSets[active];
            if (set) {
                if (g->equipped[2] != set && g->equipped[0] != set)
                    equipItem(slot, set, 0);
                if (active == 0) {
                    item::description *off = g->weaponSets[2];
                    if (off && g->equipped[1] != off)
                        equipItem(slot, off, 0);
                }
            }
        }
    }
    playerRecomputeDamage(g->weaponSets[g->weaponSet], 1);
}
#endif

// The rank player `p` has in the feat `featId` of its class's skill tree, 0 when it is unlearned or not in the tree.
int playerGetFeatRank(int p, long long featId)
{
    if ((unsigned)p >= 5)
        return 0;
    PlayerGold *g = &player[p];
    for (int i = 0; i < 64; i++) {
        if (gSkillTree[g->charClass].nodes[i].props.featId == featId) {
            if (g->featRank[i] < 0)
                return 0;
            return g->featRank[i];
        }
    }
    return 0;
}

// Raises the rank of the feat `featId` of player `p` to `rank` (it never lowers it).
void playerSetFeatRank(int p, long long featId, int rank)
{
    PlayerGold *g = &player[p];
    for (int i = 0; i < 64; i++) {
        if (gSkillTree[g->charClass].nodes[i].props.featId == featId) {
            if (g->featRank[i] < rank)
                g->featRank[i] = rank;
            return;
        }
    }
}

// Adds up the weight of everything player `p` carries; ammunition counts for half with the feat 0x10000.
void playerRecomputeWeight(int p)
{
    PlayerGold *g = &player[p];
    g->carry.weight = 0;
    int *used = &g->pages[0].used;
    for (int page = 0; page < 3; used += sizeof(PlayerGold::InventoryPage) / 4, page++) {
        for (int i = 0; i < *used; i++) {
            item::description *d = (item::description *)&g->pages[page].slots[i];
            if (d) {
                float scale = 1.0f;
                if (d->entry->armorKind == 8 && playerGetFeatRank(p, 0x10000))
                    scale = 0.5f;
                g->carry.weight += item::getWeight(d) * scale;
            }
        }
    }
}

extern int nmPlayersAlive;
extern int playersAlive[];              // the numbers of the players that are alive

// Whether no local player is alive (the game is over for this machine).
int playerNetDead(void)
{
    for (int i = 0; i < nmPlayersAlive; i++) {
        if (netPlayerIsLocal(playersAlive[i]))
            return 0;
    }
    return 1;
}

struct LightColor {
    int r, g, b, a;
};
extern LightColor haloColor[];          // per player: the colours of the recall effect's halo and light
extern LightColor castLightColor[];
extern const float D_0048049C;
extern char levelName[];
extern "C" int strcmp(const char *a, const char *b);
extern "C" char *strcpy(char *dst, const char *src);
extern char cutMode;
extern signed char playerRecalled;
extern signed char recallEnter;
extern Point3 recallPos[];              // where each player stood when the recall began
extern const char D_00465FE8[];         // "kelethin"
extern const char D_00464DB8[];         // "gnomehub"
extern const char D_00465FF8[];         // "beachhub"
extern const char D_004846E0[];         // "elfhub"
extern const char D_004846E8[];         // "airhub"
extern void gameGetFullLevelName(char *name);

// Runs the recall spell: the lights of the effect are set when it starts (60 frames), and when it ends the players go
// back to the hub of the area they are in (or to the level they were saved in, if they are in a hub already).
void playerRecallSpell(void)
{
    if (!recallOn)
        return;
    if (recallOn == 60) {
        for (int i = 0; i < nmPlayers; i++) {
            haloColor[i].r = 100;
            haloColor[i].g = 200;
            haloColor[i].b = 255;
            castLightColor[i].r = 0x56;
            castLightColor[i].g = 0x7E;
            castLightColor[i].b = 0xFA;
            castLightColor[i].a = -0x60;
            lightIntensity[i] = 0;
            lightInc[i] = D_0048049C;
        }
    }
    recallOn--;
    if (recallOn)
        return;
    for (int i = 0; i < nmPlayers; i++) {
        lightIntensity[i] = 0;
        lightInc[i] = 0;
        Creature *c = player[i].creature;
        if (c)
            lightDeactivate(&((Player *)c)->light4F4);
    }
    if (cutMode || !nmPlayersAlive)
        return;
    char *level = levelName + 0x51;
    if (strcmp(D_00465FE8, level) && strcmp(D_00464DB8, level) && strcmp(D_00465FF8, level) &&
        strcmp(D_004846E0, level) && strcmp(D_004846E8, level)) {
        for (int i = 0; i < nmPlayers; i++) {
            Creature *c = player[i].creature;
            if (c && player[i].hp > 0) {
                player[i].savedPos = c->pos;
            } else {
                player[i].savedPos = objectFindEmptySpot(player[playersAlive[0]].creature->pos, 0x48, 0x18, 0);
            }
            gameGetFullLevelName(player[i].savedLevel);
        }
        recallEnter = 1;
        if (levelFlags & 0x20000)
            memcpy(levelName, D_00465FE8, 9);
        else if (levelFlags & 0x10000)
            memcpy(levelName, D_00464DB8, 9);
        else if (levelFlags & 0x8000)
            memcpy(levelName, D_00465FF8, 9);
        else if (levelFlags & 0x400)
            memcpy(levelName, D_004846E0, 7);
        else if (levelFlags & 0x200)
            memcpy(levelName, D_004846E8, 7);
    } else {
        playerRecalled = 1;
        for (int i = 0; i < nmPlayers; i++)
            recallPos[i] = player[i].savedPos;
        strcpy(levelName, player[0].savedLevel);
    }
    levelName[0x50] = -3;
}

// The colour (ABGR) of the map marker of player `p`, with `alpha` as its alpha.
unsigned playerGetMarkerColor(int p, int alpha)
{
    if (p == 0)
        return alpha << 24 | 0x3A2FB6;
    if (p == 1)
        return alpha << 24 | 0x1ED918;
    if (p == 2)
        return alpha << 24 | 0x21DBD8;
    if (p == 3)
        return alpha << 24 | 0xD13D47;
    return alpha << 24 | 0x808080;
}

// Whether the first local player alive is busy (flag 0x400000 of its creature).
int playerLocalPlayerBusy(void)
{
    for (int i = 0; i < nmPlayersAlive; i++) {
        if (netPlayerIsLocal(playersAlive[i])) {
            Creature *c = player[playersAlive[i]].creature;
            unsigned busyFlag = 0x400000;
            return (c->flags & busyFlag) != 0;
        }
    }
    return 0;
}

// playerLogInventory moved to isolated.cpp (layout dependent).

// The rank of skill `id` of player `p`, 0 when it is not learned.
int playerGetSkillRank(int p, int id)
{
    PlayerGold *g = &player[p];
    for (int i = 0; g->skills[i].id != -1; i++) {
        if (g->skills[i].id == id)
            return g->skills[i].rank;
    }
    return 0;
}

// Sets the rank of skill `id`, adding the skill at the end of the list when it is new.
void playerSetSkillRank(int p, int id, int rank)
{
    PlayerGold *g = &player[p];
    int i;
    for (i = 0; g->skills[i].id != -1; i++) {
        if (g->skills[i].id == id) {
            g->skills[i].rank = rank;
            return;
        }
    }
    g->skills[i].id = id;
    g->skills[i].rank = rank;
}

// playerAmmoRemaining (the first ammunition item of the first page) is in isolated.cpp: layout dependent.

#include "gameobject.h"

void matMakeTransYaw(Matrix34 *m, Point3 at, short yaw);
void matRot(Matrix34 *m, int axis, short angle);
struct fxWeaponState;
void fxRunWeapon(item::description *d, _modelHeader *m, fxWeaponState *st, Point3 at, short heading, _modelHeader *m2,
                 AnimationState *a, float f0, int i0, int i1, float f1, Matrix34 *mat);

// A weapon thrown by a player: it spins at 2000 (the other way when `f` is 0) and is linked to its owner.
playerProjectile::playerProjectile(_modelHeader *model, _texture *tex, Point3 at, Point3 dir, int h, Creature *owner,
                                   _vagHeader *shot, _vagHeader *hit, int a, int b, int c, int d, int e, char f,
                                   item::description *desc)
    : MissileWeapon(0, model, tex, at, dir, h, owner, shot, hit, a, b, c, d, e, 4, desc)
{
    ListHead *links = &f1C4;
    links->first = 0;
    f1C8 = 2000;
    f1CA = f;
    if (!f)
        f1C8 = -2000;
    if (owner)
        listOnewayLink(links, &owner->list00, owner);
}

// Draws a thrown weapon of a player: spun by f1C8 around the x axis; the weapon's effects run first unless f1CA is set.
void playerProjectile::msg_draw()
{
    Matrix34 mat;
    matMakeTransYaw(&mat, pos, heading);
    matRot(&mat, 0, f1C8);
    if (!f1CA) {
        if (fF8) {
            fF8 = 0;
            fxRunWeapon((item::description *)f128, (_modelHeader *)f1BC, (fxWeaponState *)&f12C, pos, heading, 0, 0, 0.0f, 0, 0,
                        1.0f, &mat);
        } else {
            fxRunWeapon((item::description *)f128, (_modelHeader *)f1BC, (fxWeaponState *)&f12C, pos, heading, 0, 0, 1.0f, 1, 0,
                        1.0f, &mat);
        }
    }
    modelDraw((_modelHeader *)f1BC, (_texture *)f1C0, 3, pos, &mat, 0, -1, 0, 0);
}

// From here on the global `pad` array hides the type name `pad`.
extern struct pad pad[4];
extern const float D_00480524;
extern const float D_00480528;
extern const char D_004662C8[];         // "nw_idled.anm"
extern const char D_00464B58[], D_00464B68[], D_00464B78[], D_00464B88[], D_00464B98[];

#ifdef NONMATCHING
// Draft, 149/156 aligned, same size 0x278 (was 91/156): every name arm makes its own lumpFindResource / animAddTransitionTo
// call as retail does (the arms are cross-jumped), `idling = 1` once after the chain. Only the stick expression is left: ours
// folds `pad + slot*88 + 0x10` where retail uses the base plus 0x14/0x18; with a local `struct pad *pd = &pad[slot]` that
// is retail's (154/156) but the function shrinks by two instructions (the reload of animation.count after the loop is gone).
// While standing still with all four animation slots in use, now and then (226 in 65536 frames) starts an idle animation of
// the weapon style; moving ends it and gives the extra slots their blend weights back.
void Player::playerPlayRandomIdle()
{
    if (D_00480524 < sqrtf(pad[slot].leftX * pad[slot].leftX + pad[slot].leftY * pad[slot].leftY)) {
        if (idling) {
            idling = 0;
            for (int i = 4; i <= animation.count - 1; i++) {
                animation.slots[i].f10 = 1.0f;
                animation.slots[i].f14 = D_00480528;
            }
        }
    } else if (animation.count == 4) {
        if (syncRand() % 0x10000 < 0xE2 && !idling) {
            int set = player[slot].animSet;
            if (set == 1)
                animAddTransitionTo(&animation,
                                    (AnimationHeader *)lumpFindResource((char *)player[slot].creature->resources->id,
                                                                        (char *)D_00464B48), 0.5f, 1);
            else if (set == 2)
                animAddTransitionTo(&animation,
                                    (AnimationHeader *)lumpFindResource((char *)player[slot].creature->resources->id,
                                                                        (char *)D_00464B58), 0.5f, 1);
            else if (set == 3)
                animAddTransitionTo(&animation,
                                    (AnimationHeader *)lumpFindResource((char *)player[slot].creature->resources->id,
                                                                        (char *)D_00464B68), 0.5f, 1);
            else if (set == 4)
                animAddTransitionTo(&animation,
                                    (AnimationHeader *)lumpFindResource((char *)player[slot].creature->resources->id,
                                                                        (char *)D_00464B78), 0.5f, 1);
            else if (set == 5)
                animAddTransitionTo(&animation,
                                    (AnimationHeader *)lumpFindResource((char *)player[slot].creature->resources->id,
                                                                        (char *)D_004662C8), 0.5f, 1);
            else if (set == 7)
                animAddTransitionTo(&animation,
                                    (AnimationHeader *)lumpFindResource((char *)player[slot].creature->resources->id,
                                                                        (char *)D_00464B88), 0.5f, 1);
            else
                animAddTransitionTo(&animation,
                                    (AnimationHeader *)lumpFindResource((char *)player[slot].creature->resources->id,
                                                                        (char *)D_00464B98), 0.5f, 1);
            idling = 1;
        }
    }
}
#endif

extern const float D_004803D0;

// Player::outsideFrustum as retail inlines it into clipVelocityToFrustum.
inline int frustumTest(Point3 *p)
{
    gameBuildCollisionPlanes(p);
    for (int i = 0; i < 4; i++) {
        if (distanceToPlane(&gameFlatCollidePoints[i], &gameFlatCollideNormals[i], p) < 0.0f)
            return 1;
    }
    return 0;
}

#ifdef NONMATCHING
// Draft, 113/162 aligned (0x288 vs 0x270): the control flow and the inlined frustum test agree; retail keeps `1 << i` in a
// fresh register (ours hoists the constant 1 into s8, which shifts the dot product's schedule and the register numbers).
// Slides the player's velocity (scaled by D_004803D0 for the test, 60 for the result) along the view frustum: when the
// player is outside it, each plane it is behind goes into *planeMask and a velocity heading into the plane loses that part;
// a second such plane stops it. Returns 1 when *vel was replaced by the clipped velocity.
int Player::clipVelocityToFrustum(Point3 *vel, int *planeMask)
{
    Point3 v;
    int clipped = 0;
    *planeMask = 0;
    v = Point3(vel->x * D_004803D0, vel->y * D_004803D0, vel->z * D_004803D0);
    if (frustumTest(&pos)) {
        for (int i = 0; i < 4; i++) {
            Point3 *n = &gameFlatCollideNormals[i];
            if (distanceToPlane(&gameFlatCollidePoints[i], n, &pos) < 0.0f) {
                *planeMask |= 1 << i;
                float d = v.x * n->x + v.y * n->y + v.z * n->z;
                if (d < 0.0f) {
                    if (!clipped) {
                        clipped = 1;
                        Point3 part = Point3(n->x * d, n->y * d, n->z * d);
                        v = Point3(v.x - part.x, v.y - part.y, v.z - part.z);
                    } else {
                        v.x = 0.0f;
                        v.y = 0.0f;
                        v.z = 0.0f;
                    }
                }
            }
        }
        if (clipped) {
            *vel = Point3(v.x * 60.0f, v.y * 60.0f, v.z * 60.0f);
            return 1;
        }
    }
    return 0;
}
#endif

extern const float D_0048048C;

// Adds up what the worn items give player `p`: the armour total (returned, with half of attribute 2) and, written into the
// creature, the five resistances (attributes 0-4) and into the player's maximum health and energy (attributes 5 and 6).
// The off-hand slot (3) is skipped while the active weapon set holds a bow.
int recomputePaperDollModifiers(int p)
{
    PlayerGold *g = &player[p];
    if (!g->creature)
        return 0;
    int armor = 0;
    for (int i = 4; i >= 0; i--)
        g->creature->f58[i] = 0.0f;
    item::description *held = g->weaponSets[g->weaponSet];
    for (int slot = 0; slot < 16; slot++) {
        if (held && slot == 3 && held->entry->weaponKind == 4)
            continue;
        item::description *d = g->equipped[slot];
        if (!d)
            continue;
        if (d->entry->category == 1)
            armor += item::getArmorBonus(d);
        for (int k = 0; k < 5; k++)
            g->creature->f58[k] += getAttribute(d, k) * D_0048048C;
        if (g->equipped[slot]->entry->category != 1)
            armor += getAttribute(d, 13);
        g->hpv.maxHp += getAttribute(d, 5);
        g->energy.max += getAttribute(d, 6);
    }
    return armor + g->attr[2] / 2;
}

#ifdef NONMATCHING
// Draft, 196/236 aligned, 8 bytes off: retail folds `player + 0x54` into the offset of the first read of texIndex and computes
// the address again (mult) for the two later reads; ours forms `player + 0x50` for all and some of the branch layouts differ.
// Picks the animation that follows the last attack animation (f451, 1-5) for an attack of kind `type` (0 light, 1 and 5
// heavy, 2 and 3 ranged, 7 special): a table of transitions, some of them chosen by chance (r is a 16-bit random number);
// the characters of texture set 9 have their own transitions.
void Player::playerFindRandomAttackAnim(int type)
{
    int r = syncRand() % 0x10000;
    if (player[slot].texIndex == 9) {
        if (type == 5) {
            if (f451 == 1)
                f451 = 2;
            else if (f451 == 2)
                f451 = 3;
            else if (f451 == 3)
                f451 = 1;
        } else if (type == 0) {
            if (f451 == 1) {
                if (r < 0x5555)
                    f451 = 2;
                else if (r > 0xAAA9)
                    f451 = 1;
                else
                    f451 = 3;
            } else if (f451 == 2) {
                if (r < 0x7FFF)
                    f451 = 1;
                else
                    f451 = 3;
            } else if (f451 == 3) {
                f451 = 4;
            } else if (f451 == 4) {
                if (r < 0x7FFF)
                    f451 = 2;
                else
                    f451 = 1;
            } else if (f451 == 5) {
                f451 = 4;
                if (r >= 0x5555) {
                    if (r > 0xAAA9)
                        f451 = 1;
                    else
                        f451 = 3;
                }
            }
        } else if (type == 1) {
            if (f451 == 1)
                f451 = 2;
            else if (f451 == 2) {
                if (r < 0x7FFF)
                    f451 = 1;
                else
                    f451 = 3;
            } else if (f451 == 3)
                f451 = 2;
        }
    }
    if (type == 0) {
        if (player[slot].texIndex != 9) {
            if (f451 == 1) {
                f451 = r < 0x7FFF ? 2 : 4;
            } else if (f451 == 2) {
                if (r < 0x5555)
                    f451 = 1;
                else if (r > 0xAAA9)
                    f451 = 5;
                else
                    f451 = 3;
            } else if (f451 == 3) {
                f451 = r < 0x7FFF ? 2 : 4;
            } else if (f451 == 4) {
                if (r < 0x5555)
                    f451 = 1;
                else if (r > 0xAAA9)
                    f451 = 5;
                else
                    f451 = 3;
            } else {
                f451 = r < 0x7FFF ? 2 : 4;
            }
        }
    } else if (type == 2 || type == 3) {
        if (f451 == 1) {
            f451 = r < 0x7FFF ? 2 : 4;
        } else if (f451 == 2) {
            f451 = r < 0x7FFF ? 1 : 3;
        } else if (f451 == 3) {
            f451 = r < 0x7FFF ? 2 : 4;
        } else if (f451 == 4) {
            f451 = r < 0x7FFF ? 1 : 3;
        }
    } else {
        if (type == 5 || type == 1) {
            if (player[slot].texIndex != 9) {
                if (f451 == 1 || f451 == 3)
                    f451 = 2;
                else if (f451 == 2)
                    f451 = r < 0x7FFF ? 1 : 3;
            }
        }
        if (type == 7) {
            if (f451 == 1)
                f451 = 2;
            else
                f451 = 1;
        }
    }
}
#endif

extern const float D_004804A0;
extern const float D_004804A4;
extern const float D_004804A8;
extern int cheatMode;

#ifdef NONMATCHING
// Draft, 240/336 aligned, 0x4 bytes over: the logic agrees; retail strength-reduces two addresses of the player (s1 = &player[p]
// for the attribute copy and the item loop, s0 = &player[p].energy for everything else, both stepped by 0x5DB0) where ours
// forms one base from the index (or, with a stepped pointer, a single base). Works out from the attributes (the character's own
// plus what the worn items give) what the creature gets: the bonus of each attribute, the maximum health, energy and weight,
// the armour (statE); the current health and energy are cut to the new maximum.
void playerRecomputeAbilityModifiers(void)
{
    for (int p = 0; p < nmPlayers; p++) {
        PlayerGold *g = &player[p];
        if (!g->creature)
            continue;
        for (int i = 0; i < 4; i++)
            g->attr[i] = g->baseAttr[i];
        g->f0E0 = 0.0f;
        for (int i = 0; i < 16; i++) {
            item::description *d = g->equipped[i];
            if (!d)
                continue;
            g->attr[0] += getAttribute(d, 7);
            g->attr[1] += getAttribute(d, 8);
            g->attr[2] += getAttribute(d, 9);
            g->attr[3] += getAttribute(d, 10);
            g->f0E0 += getAttribute(d, 0x1E) * D_004804A0;
        }
        for (int k = 0; k < 4; k++) {
            ((Player *)g->creature)->abilityBonus[k] = g->attr[k] - 5;
            if (k == 0 || k == 2)
                ((Player *)g->creature)->abilityBonus[k] = g->attr[k] - 0x1E;
            if (((Player *)g->creature)->abilityBonus[k] < 0)
                ((Player *)g->creature)->abilityBonus[k] = 0;
        }
        int c = g->charClass;
        if (c == 0) {
            g->energy.perLevel = 0x12;
            g->energy.max = 4.0f;
        } else if (c == 2) {
            g->energy.perLevel = 0xE;
            g->energy.max = 5.0f;
        } else if (c == 1) {
            g->energy.perLevel = 0x10;
            g->energy.max = 7.0f;
        } else if (c == 4) {
            g->energy.perLevel = 0xC;
            g->energy.max = 10.0f;
        } else if (c == 3) {
            g->energy.perLevel = 0xE;
            g->energy.max = 6.0f;
        }
        g->hpv.maxHp = g->energy.perLevel * (g->level + 1);
        g->hpv.maxHp = g->hpv.maxHp + playerGetFeatRank(p, 0x80) * 3 + g->attr[3] / 2;
        int base;
        if (c == 0)
            base = 6;
        else if (c == 2)
            base = 8;
        else if (c == 1)
            base = 10;
        else
            base = c == 4 ? 14 : c == 3 ? 9 : 0;
        g->energy.max = base * g->level;
        g->energy.max = g->energy.max + playerGetFeatRank(((Player *)g->creature)->slot, 0x100) * 5 + g->attr[1] / 2;
        g->carry.maxWeight = g->attr[0] + 0x7D;
        g->carry.maxWeight += playerGetFeatRank(((Player *)g->creature)->slot, 0x40) * 15.0f;
        if (cheatMode)
            g->carry.maxWeight += D_004804A4;
        if (D_004804A8 < g->carry.maxWeight)
            g->carry.maxWeight = D_004804A8;
        if (g->creature)
            g->creature->statE = recomputePaperDollModifiers(p);
        if (g->energy.max < g->energy.current)
            g->energy.current = g->energy.max;
        if (g->hpv.maxHp < g->hp)
            g->hp = g->hpv.maxHp;
    }
}
#endif

#ifdef NONMATCHING
// Draft, 435/439 aligned, same size: only the scheduling differs, in the archery step retail loads damageMax into the register
// damageMin just freed (ours loads it earlier into a0; playerAttackEnemy's slam bonus has the same pair). Tried: addScaled
// helper, local lo/hi, unsigned p / rank variable (all worse). The feat id as an `int` parameter (not `long long`) put the `lui`
// of 0x40000 where retail has it. Both differences are one thing: retail keeps a store of the damage pair before the next
// load (sw damageMin before lw damageMax, sw damageMax before the reload of weapon->entry) where ours hoists the load. Also
// tried (2026-11-23): ref/pointer helpers, `int *d` into the pair (it is how the early part keeps &damageMin/&damageMax in
// s2/s3, but not this step), temporaries, a value-returning helper; the permuter (now able to parse Player) 104k random
// iterations and 80k with PERM_RANDOMIZE around the archery and off-hand blocks: nothing below its 135 base score.
// The player's attack rating and damage range from the weapon in hand (`flag` is passed on to getDamageRangeAll): the
// weapon's own range and attack bonus plus a quarter of strength (dexterity for bows), the archery and one/two-handed feat
// scales, an Ancestral Call aura of any player, then the Charm and Confuse-like status timers.
static inline int roundHalf(float v)
{
    return v >= 0.0f ? (int)(v + 0.5f) : (int)(v - 0.5f);
}

// playerGetFeatRank, inlined by the compiler here.
static inline int featRankOf(int p, int featId)
{
    if ((unsigned)p >= 5)
        return 0;
    PlayerGold *g = &player[p];
    for (int i = 0; i < 64; i++) {
        if (gSkillTree[g->charClass].nodes[i].props.featId == featId) {
            if (g->featRank[i] < 0)
                return 0;
            return g->featRank[i];
        }
    }
    return 0;
}

void Player::playerRecomputeDamage(item::description *weapon, int flag)
{
    PlayerGold *g = &player[slot];
    int strBonus = g->attr[0] / 4;
    int dexBonus = g->attr[2] / 4;
    g->damageMin = 1;
    g->damageMax = 2;
    g->attack = g->f058 * 20;
    if (weapon) {
        item::getDamageRangeAll(weapon, &g->damageMin, &g->damageMax, flag);
        g->attack += item::getAttackBonus(weapon);
        if (weapon->entry->weaponKind != 4 && weapon->entry->weaponKind != 6) {
            g->damageMin += strBonus;
            g->damageMax += strBonus;
            g->attack += strBonus;
        } else {
            g->damageMin += dexBonus;
            g->damageMax += dexBonus;
            g->attack += dexBonus;
        }
        float oneHand = 1.0f;
        float twoHand = 1.0f;
        if (playerGetSkillRank(slot, 0x3C))
            oneHand = playerGetSkillRank(slot, 0x3C) * 0.05f + 1.15f;
        if (playerGetSkillRank(slot, 0x3D))
            twoHand = playerGetSkillRank(slot, 0x3D) * 0.05f + 1.15f;
        if (weapon->entry->weaponKind == 4) {
            float scale = ((SkillArchery *)skills[48])->getDamageScale(playerGetSkillRank(slot, 0x30));
            g->damageMin += roundHalf(g->damageMin * scale);
            g->damageMax += roundHalf(g->damageMax * scale);
        }
        if (g->weaponSets[2]) {
            if (weapon->entry->flags == 1)
                oneHand *= (featRankOf(slot, 0x40000) * 2.0f + 60.0f) * 0.01f;
            else if (weapon->entry->flags == 8)
                twoHand *= (featRankOf(slot, 0x40000) * 2.0f + 60.0f) * 0.01f;
        }
        if (weapon->entry->flags == 1) {
            g->damageMin = (int)(g->damageMin * oneHand + 0.5f);
            g->damageMax = (int)(g->damageMax * oneHand + 0.5f);
        } else if (weapon->entry->flags == 8) {
            g->damageMin = (int)(g->damageMin * twoHand + 0.5f);
            g->damageMax = (int)(g->damageMax * twoHand + 0.5f);
        }
    } else {
        g->damageMin = strBonus + 1;
        g->damageMax = strBonus + 2;
        g->attack = g->f058 * 20 + strBonus;
    }
    float boost = 0;
    for (int i = 0; i < nmPlayersAlive; i++) {
        SpellAncestralCall *aura = (SpellAncestralCall *)player[playersAlive[i]].creature->checkIfSpellIsRunning(
            typeid(SpellAncestralCall));
        if (aura) {
            float amount;
            if (aura->posInAura(&pos, &amount, 0) || aura->caster == this) {
                if (boost < amount)
                    boost = amount;
            }
        }
    }
    if (boost != 0) {
        g->damageMin = roundHalf(g->damageMin * boost);
        g->damageMax = roundHalf(g->damageMax * boost);
        g->attack = roundHalf(g->attack * boost);
    }
    if (timers[2]) {
        g->damageMin = (int)(g->damageMin * 1.5f);
        g->damageMax = (int)(g->damageMax * 1.5f);
        g->attack = (int)(g->attack * 1.5f);
    }
    if (timers[4]) {
        g->damageMin = (int)(g->damageMin * 1.2f);
        g->damageMax = (int)(g->damageMax * 1.2f);
        g->attack = (int)(g->attack * 1.2f);
    }
}
#endif

#ifdef NONMATCHING
// Draft, 147/431 aligned as the method (0x62c vs 0x6bc: retail builds the by-value Point3 arguments of worldHitscan in two
// 12-byte temporaries each and keeps `&player[slot]` in a register across the whole function). A free function, as
// playerDamageHandlerDraft; the real one is Player::playerAttackEnemy(GameObject *, int, float, int), whose int is unused. One attack of the player on `enemy`: with a weight of 0 a ray from the
// player's chest to it must not be blocked (unless it is an AutoProp); the weapon of the attacking hand (the off-hand one while
// the feat 0x40000 is learned and the off-hand weapon is in use), its damage, the attack kind bits of the animation set, the
// slam bonus of the feat 0x20000, the Harm Touch spell; then the attack is resolved and the weapon effect told how it went.
float playerGetSlamDamageAdd(int rank);

void playerAttackEnemyDraft(Player *self, GameObject *enemy, int unused, float weight, int extraFlags)
{
    if (self->flags & 0x20000)
        return;
    if (weight == 0) {
        Point3 up;
        up.x = 0;
        up.y = 0;
        up.z = 36.0f;
        Point3 from;
        from.x = self->pos.x + up.x;
        from.y = self->pos.y + up.y;
        from.z = self->pos.z + up.z;
        Point3 dir;
        dir.x = enemy->pos.x - self->pos.x;
        dir.y = enemy->pos.y - self->pos.y;
        dir.z = enemy->pos.z - self->pos.z;
        int blocked = 0;
        if (worldHitscan(world, from, dir, 1.0f, 0) >= 0)
            blocked = !(typeid(*enemy) == typeid(AutoProp));
        if (blocked)
            return;
    }
    PlayerGold *g = &player[self->slot];
    int bonus = 0;
    int weaponFlags = 0;
    int kind = 1;
    int hand = 0;
    item::description *weapon;
    if (g->equipped[0] && g->equipped[1] && featRankOf(self->slot, 0x40000) > 0 && (self->f450 & 1)) {
        weapon = g->weaponSets[2];
        hand = 1;
    } else
        weapon = g->weaponSets[g->weaponSet];
    self->playerRecomputeDamage(weapon, 0);
    if (weapon) {
        kind = weapon->entry->flags;
        bonus = item::getAttackBonus(weapon);
        weaponFlags = (int)weapon->flags;
    }
    if (g->animSet == 1) {
        if ((float)(frameNm - self->f440) >= 60.0f)
            kind |= 0x1000;
    }
    int bit;
    if (weight != 0)
        bit = 0x80000;
    else if (g->animSet != 3)
        bit = 0x40000;
    else if ((float)(frameNm - self->f440) >= 60.0f)
        bit = 0x80000;
    else
        bit = 0x40000;
    kind |= bit;
    if (weapon) {
        if (g->animSet == 4 || weapon->entry->weaponKind == 6) {
            self->playerRecomputeDamage(0, 0);
            kind |= 0x200000;
        }
    }
    if (self->f444 == 2) {
        kind |= 0x200000;
        float add = playerGetSlamDamageAdd(featRankOf(self->slot, 0x20000));
        g->damageMin += roundHalf(g->damageMin * add);
        g->damageMax += roundHalf(g->damageMax * add);
        if (enemy->flags & 0x20)
            self->doSlamEffect((Creature *)enemy);
    }
    if (weight != 0) {
        g->damageMin = roundHalf(g->damageMin * weight);
        g->damageMax = roundHalf(g->damageMax * weight);
    }
    int range[2];
    range[0] = g->damageMin;
    range[1] = g->damageMax;
    SpellHarmTouch *touch = (SpellHarmTouch *)self->checkIfSpellIsRunning(typeid(SpellHarmTouch));
    if (touch) {
        touch->attack(enemy, &range[0], &range[1]);
        kind |= 0x200000;
    }
    if (gameAttackResolver(enemy, self, (float)range[0], (float)range[1], g->attack, bonus, weaponFlags, kind | extraFlags,
                           weapon, 0)) {
        if (enemy->flags & 0x20) {
            long long state = ((Creature *)enemy)->flags64;
            char *fx = (char *)g + 0x5C20 + hand * 0x40;    // the weapon effect state of the hand
            if (state & 0x2000)
                fx[0x3D] = 3;
            else if (state & 0x1000)
                fx[0x3D] = 2;
            else if (state & 0x40000)
                fx[0x3D] = 1;
            else
                fx[0x3D] = 0;
            fx[0x3E] = 5;
        }
    }
}
#endif

extern SkillTree::Node WarriorSkillTree[];      // each class's feats as the game ships them, ended by the name "END"
extern SkillTree::Node ClericSkillTree[];
extern SkillTree::Node ShadowKnightSkillTree[];
extern SkillTree::Node WizardSkillTree[];
extern SkillTree::Node RangerSkillTree[];

// Copies the fields after the name of a feat node.
inline void copyProps(SkillTree::Node::Props *to, SkillTree::Node::Props *from)
{
    to->f20 = from->f20;
    to->f21 = from->f21;
    to->f22 = from->f22;
    to->featId = from->featId;
    to->f24 = from->f24;
}

#ifdef NONMATCHING
// Draft. Builds gSkillTree from the five classes' feat tables: every node starts unused, then each table's nodes are copied
// up to the "END" node, whose name is copied too as the terminator. Draft, 64/232 aligned, same size: retail keeps
// `i * 56 + 0x20` in one register and adds the two table bases to it (the fields are not folded into the load offsets), with
// the table pointers kept per class; ours forms a pointer to each node's fields. The tables end in "END" (D_00484608).
void playerGlobalInit(void)
{
    for (int i = 0; i < 64; i++) {
        for (int c = 0; c < 5; c++) {
            gSkillTree[c].nodes[i].props.f20 = -1;
            gSkillTree[c].nodes[i].props.f21 = 1;
            gSkillTree[c].nodes[i].f30 = 0;
        }
    }
    int i = 0;
    while (strcmp(WarriorSkillTree[i].name, "END") != 0) {
        strcpy(gSkillTree[0].nodes[i].name, WarriorSkillTree[i].name);
        copyProps(&gSkillTree[0].nodes[i].props, &WarriorSkillTree[i].props);
        i++;
    }
    strcpy(gSkillTree[0].nodes[i].name, "END");
    i = 0;
    while (strcmp(ClericSkillTree[i].name, "END") != 0) {
        strcpy(gSkillTree[1].nodes[i].name, ClericSkillTree[i].name);
        copyProps(&gSkillTree[1].nodes[i].props, &ClericSkillTree[i].props);
        i++;
    }
    strcpy(gSkillTree[1].nodes[i].name, "END");
    i = 0;
    while (strcmp(ShadowKnightSkillTree[i].name, "END") != 0) {
        strcpy(gSkillTree[2].nodes[i].name, ShadowKnightSkillTree[i].name);
        copyProps(&gSkillTree[2].nodes[i].props, &ShadowKnightSkillTree[i].props);
        i++;
    }
    strcpy(gSkillTree[2].nodes[i].name, "END");
    i = 0;
    while (strcmp(WizardSkillTree[i].name, "END") != 0) {
        strcpy(gSkillTree[4].nodes[i].name, WizardSkillTree[i].name);
        copyProps(&gSkillTree[4].nodes[i].props, &WizardSkillTree[i].props);
        i++;
    }
    strcpy(gSkillTree[4].nodes[i].name, "END");
    i = 0;
    while (strcmp(RangerSkillTree[i].name, "END") != 0) {
        strcpy(gSkillTree[3].nodes[i].name, RangerSkillTree[i].name);
        copyProps(&gSkillTree[3].nodes[i].props, &RangerSkillTree[i].props);
        i++;
    }
    strcpy(gSkillTree[3].nodes[i].name, "END");
}
#endif

// The timed attributes of worn items (types 0x15, 0x16 and 0x18) count down in their last halfword.
inline int attributeV1(item::description *d, int type)
{
    int i;
    for (i = 0; i < 4; i++)
        if (d->attributes[i].type == type)
            return d->attributes[i].v1;
    return 0;
}

inline int attributeV2(item::description *d, int type)
{
    int i;
    for (i = 0; i < 4; i++)
        if (d->attributes[i].type == type)
            return d->attributes[i].v2;
    return 0;
}

// Stores the attribute in the slot that already holds `type`, else in the first free one.
inline void setAttribute(item::description *d, int type, int value, int v1, int v2)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (d->attributes[i].type == -1 || d->attributes[i].type == type) {
            d->attributes[i].type = type;
            d->attributes[i].value = value;
            d->attributes[i].v1 = v1;
            d->attributes[i].v2 = v2;
            break;
        }
    }
}

inline void clearAttribute(item::description *d, int type)
{
    int i;
    for (i = 0; i < 4; i++)
        if (d->attributes[i].type == type)
            d->attributes[i].type = -1;
}

// One tick of a timed attribute: the remaining time drops by one, and the attribute goes away when it runs out.
inline void tickAttribute(item::description *d, int type)
{
    int left = attributeV2(d, type);
    if (left > 0) {
        left--;
        int value = getAttribute(d, type);
        int v1 = attributeV1(d, type);
        setAttribute(d, type, value, v1, left);
        if (left <= 0)
            clearAttribute(d, type);
    }
}

#ifdef NONMATCHING
// Draft, 104/305 aligned (0x4e8 vs 0x4bc): the logic is right (read the time, value and v1 of the attribute, store it back with
// the time minus one, clear it at 0); retail's search loops walk two pointers (type and field, both += 8) where the
// index loops of getAttribute-style inlines use one offset register. A pointer-walk spelling is worse (100/294).
// Counts down the timed effects on the items the player wears.
void Player::playerProcessEffectTimers()
{
    if (flags & 0x20000)
        return;
    for (int i = 0; i < 16; i++) {
        item::description *d = player[slot].equipped[i];
        if (d && d->entry) {
            tickAttribute(d, 0x15);
            tickAttribute(d, 0x16);
            tickAttribute(d, 0x18);
        }
    }
}
#endif

extern const float D_00480210;
extern const float D_00480214;
// (declared here, not in creature.h: one more prototype there changed how compareStatePackets compiles)
void modelGetCharAttachmentPos(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Point3 *pos,
                               Point3 *dir, float scale);

inline Point3 pointAdd(Point3 *a, Point3 *b) { return Point3(a->x + b->x, a->y + b->y, a->z + b->z); }
inline Point3 pointScale(Point3 *a, float s) { return Point3(a->x * s, a->y * s, a->z * s); }

#ifdef NONMATCHING
// Draft, 52/171 aligned (0x27c vs 0x2ac): the logic of the second half agrees instruction for instruction (animation component
// test, min.s cap, spell delete); the difference is the frame: retail has 208 bytes (eight 16-byte Point3 slots: two
// attachment points, two argument copies of `pos`, the sum, the middle and the argument copy for vfn16, with two slots
// unused) where ours has 192; the sum/middle Point3 values come back from inline helpers here (without them 176).
// While a special attack is held, the weapon's two attachment points (their middle is handed to vfn16) are followed;
// when it is let go (or the energy ran out) the glow of the spell effect starts to fade, its animation component is capped
// and the spell that was running is deleted.
void Player::runNewStyleSpells(struct pad *p)
{
    Point3 a;
    Point3 b;
    modelGetCharAttachmentPos(modelHeader, pos, heading, &animation, 0, &a, 0, 1.0f);
    modelGetCharAttachmentPos(modelHeader, pos, heading, &animation, 1, &b, 0, 1.0f);
    Point3 sum = pointAdd(&a, &b);
    vfn16(pointScale(&sum, 0.5f));
    PlayerGold *g = &player[slot];
    if ((p->buttons & g->spellButtons) && f578 == 5 && g->energy.current > 0.0f)
        return;
    int comp = animFindComponentWithFlags(&animation, 0x8000);
    if (comp >= 0 && animation.slots[comp].f08 < 1.0f)
        return;
    spellAlphaInc[slot] = -1;
    lightInc[slot] = D_00480210;
    if (comp >= 0) {
        float f10 = animation.slots[comp].f10;
        animation.slots[comp].f10 = f10 < 1.0f ? f10 : 1.0f;
        animation.slots[comp].f14 = D_00480214;
    }
    f470 = 0;
    if (f578 == 5)
        f578 = 2;
    if (list574.first && list574.first->object)
        delete (Spell *)list574.first->object;
}
#endif

void objectGetSortedCreatureList(Point3 pos, short heading, float radius, float arc, ListHead *out, Creature *who);

// Layout dependent: it matches (221/221) in some layouts of the file but not in others: with other text before it, the last
// statement comes out as `mult v0,v1; mflo v0` and the call register differs (tools/fragile.py: 7 of 8 layouts differ; the same
// with `cost` in a local, with a pointer to `energy` or with a `PlayerGold *`). Moving it to isolated.cpp needs Player/Creature
// stand-ins with the vtable layout. It matches with the PlayerGold names of playerInit in net.h.
// Casts a skill of the player's list: when the skill can be used, the spell is made at the middle of the weapon, turned to the
// nearest enemy in front of the player (or straight ahead), and the energy it costs is taken.
void Player::castNewStyle(spellStruct *spell)
{
    if (f49E > 0 || !spell || strcmp(spell->name, "newstyle"))
        return;
    SkillHead *skill = skills[spell->skill];
    if (!(skill->f04 & 1) && (flags & 0x20000))
        return;
    if (!skill->canUse(this))
        return;
    Point3 mid;
    Point3 a;
    Point3 b;
    modelGetCharAttachmentPos(modelHeader, pos, heading, &animation, 0, &a, 0, 1.0f);
    modelGetCharAttachmentPos(modelHeader, pos, heading, &animation, 1, &b, 0, 1.0f);
    mid.x = (a.x + b.x) * 0.5f;
    mid.y = (a.y + b.y) * 0.5f;
    mid.z = (a.z + b.z) * 0.5f;
    ListHead list;
    ListHead *out = &list;
    out->first = 0;
    objectGetSortedCreatureList(pos, heading, 340.0f, 20.0f, out, 0);
    Creature *target = 0;
    for (__listNode *n = list.first; n; n = n->next) {
        if (isEnemy((GameObject *)n->object)) {
            target = (Creature *)n->object;
            break;
        }
    }
    short ang = target ? 0x41C2 - iatan2(target->pos.x - pos.x, target->pos.y - pos.y) : heading;
    Spell *s = skill->makeSpell(getSkillRank(spell->skill), this, &mid, ang);
    if (s) {
        if (flags & 0x20000) {
            delete s;
        } else {
            addSpell(s);
            if (skill->f08 == 1)
                listOnewayLink(&list574, (ListHead *)((char *)s + 4), s);
        }
    }
    f49E = skill->cooldown;
    player[slot].energy.current -= skill->getEnergyCost(getSkillRank(spell->skill));
}

extern char recallOn;
extern char interfaceOn;
extern int gameControlPaused;
extern int gameFlags[];
int jumpGateJumping(void);
void soundPlaySequence(AnimationHeader *h, Point3 at, float volume);
extern const float D_00480484;
extern const float D_00480488;
extern char D_00465FB8[];       // "actintro"
extern char D_00465FC8[];       // "hit_mtlplate_bludg_med.anm"
extern char D_004845F8[];       // "fx.lmp"

inline float dotXY(Point3 *a, Point3 *b) { return a->x * b->x + a->y * b->y; }

// The player is hit: nothing happens during a recall, a jump or a pause. A blocking player (states 8 and 11) who faces the
// attacker hears the block and loses all of the damage of a physical hit (half of the spell kinds); the Holy Shield takes a
// share out of the mana; then the damage and the direction of the hit are recorded like Creature::msg_hurt does.
void Player::msg_hurt(float damage, GameObject *from, int kind)
{
    PlayerGold *g = &player[slot];
    if (recallOn || f4A4 || f530 || !strcmp(levelName + 0x51, D_00465FB8) || jumpGateJumping() || gameControlPaused)
        return;
    if (interfaceOn && netPlayerIsLocal(slot))
        engineSetScreenColor(0x40, 0, 0, 0);
    if (from && (f578 == 8 || f578 == 11) && !(kind & 0x40)) {
        int base = g->animSet * 13;
        if (syncRand() % 0x10000 < 0xAFC8)
            animAddOneShot(&animation, (AnimationHeader *)resources[base + 18].anim, D_00480484, D_00480484, 0x812);
        else
            animAddOneShot(&animation, (AnimationHeader *)resources[base + 17].anim, D_00480488, D_00480488, 0x812);
        float c = icos(heading);
        float s = isin(heading);
        Point3 fwd(c, s, 0.0f);
        Point3 rel(from->pos.x - pos.x, from->pos.y - pos.y, 0.0f);
        if (dotXY(&fwd, &rel) > 0.0f) {
            char name[0x40];
            sprintf(name, D_00465FC8);
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_004845F8, name), pos, 1.0f);
            playerBlockSparks(0);
            if (kind & 0x20000)
                damage *= 0.5f;
            else
                damage = 0.0f;
        }
    }
    Spell *shield = checkIfSpellIsRunning(typeid(SpellHolyShield));
    if (shield && g->energy.current > 0.0f) {
        float absorbed = damage * ((SpellHolyShield *)shield)->manaAbsorbOnHit();
        damage -= absorbed;
        g->energy.current -= absorbed;
        if (damage < 0.0f)
            damage = 0.0f;
        if (g->energy.current < 0.0f)
            g->energy.current = 0.0f;
    }
    hurtFlags |= kind;
    damageTaken += damage;
    if (from) {
        if (!(hurtFlags & 0x800000))
            hurtDir = 0x4000 - iatan2(pos.x - from->pos.x, pos.y - from->pos.y);
        listDestroy(&hurtBy);
        GameObject *o = from;
        if (o->flags & 0x80) {
            ListNode *n = ((LinkedObject *)o)->link;
            if (n)
                o = (GameObject *)n->object;
        }
        if (o)
            listOnewayLink(&hurtBy, &o->list00, o);
    }
    if (damageTaken > 0.0f)
        gameFlags[slot] |= 1;
}

extern ParticleDef playerSlamParticle asm("slamParticle_007CB6E0");     // static in the unit; its initialiser is not decompiled yet

#ifdef NONMATCHING
// 133/150 aligned, same size: the loop counter and &to swap registers (s4/s5) and the four loop-invariant addresses
// (pos, animation of both objects) are spilled to the stack in another slot order (retail: this.pos 0x68, this.anim 0x60,
// other.anim 0x64, other.pos 0x6c). Same shape as Creature::creatureSlamEffect.
// The ground slam: sparks fly from points on the player's model towards points on the victim's.
void Player::doSlamEffect(Creature *other)
{
    int nSrc = modelGetNmShadowPoints(modelHeader);
    int nDst = modelGetNmShadowPoints(other->getModel());
    int i = 99;
    do {
        Point3 dir, from, to;
        float f0, f1;
        i--;
        modelGetShadowPos(modelHeader, &animation, pos, heading, syncRand() % nSrc, &from, &f0, 0, 1.0f);
        modelGetShadowPos(other->getModel(), &other->animation, other->pos, other->heading, syncRand() % nDst, &to, &f1, 0, 1.0f);
        Point3 *pto = &to, *pdir = &dir;
        pdir->x = pto->x - from.x;
        dir.y = to.y - from.y;
        dir.z = to.z - from.z;
        float inv = 1.0f / sqrtf(pdir->x * pdir->x + dir.y * dir.y + dir.z * dir.z);
        pdir->x *= inv;
        dir.y *= inv;
        dir.z *= inv;
        pdir->x *= 30.0f;
        dir.y *= 30.0f;
        dir.z *= 30.0f;
        P_AddParticle(&playerSlamParticle, pto, pdir, 0.0f);
    } while (i >= 0);
}
#endif

extern const float D_00480514;      // the worst score a target can have

#ifdef NONMATCHING
// Picks the enemy the player is most nearly facing within `r`: in front of them (cosine of at least 0.5), in sight
// (nothing in the way of a hitscan from the player's chest), and the nearest once the angle is taken off the distance.
// It becomes the only member of the player's enemies list.
// 82/199 aligned, 0x310 vs 0x32c: retail keeps the five vector addresses (d, n, off, from, dir) and &pos in saved registers
// and spills the two indices (idx, bestIdx) to the stack; ours leaves &d out of the registers and keeps idx in one.
void Player::playerFindTarget(float r)
{
    float best = D_00480514;
    int bestIdx = -1;
    int idx = 0;
    Point3 fwd;
    fwd.x = icos(heading);
    fwd.y = isin(heading);
    fwd.z = 0.0f;
    Point3 lo, hi;
    lo.x = pos.x - r;
    lo.y = pos.y - r;
    lo.z = pos.z - 72.0f;
    hi.x = pos.x + r;
    hi.y = pos.y + r;
    hi.z = pos.z + 72.0f;
    GameObject *list[256];
    Point3 d, n, off, from, dir;
    Point3 *pd = &d, *pn = &n, *poff = &off, *pfrom = &from, *pdir = &dir;
    Point3 *me = &pos;
    objectFindInBox(lo, hi, list, 256);
    listDestroy(&list4A8);
    for (int i = 0; list[i]; i++, idx++) {
        GameObject *o = list[i];
        if (o == this)
            continue;
        if (o->flags & 0x49)
            continue;
        if (!(o->flags & 0x20))
            continue;
        if (((Creature *)o)->charmTimer)
            continue;
        pd->x = o->pos.x - pos.x;
        d.y = o->pos.y - pos.y;
        d.z = 0.0f;
        float len = sqrtf(pd->x * pd->x + d.y * d.y);
        float inv = 1.0f / len;
        pn->x = pd->x * inv;
        n.y = d.y * inv;
        n.z = 0.0f;
        float dot = pn->x * fwd.x + n.y * fwd.y;
        if (dot < 0.5f)
            continue;
        float dist = len - o->radius;
        if (r <= dist)
            continue;
        poff->x = 0.0f;
        off.y = 0.0f;
        off.z = 36.0f;
        pfrom->x = me->x + poff->x;
        from.y = me->y;
        from.z = me->z + 36.0f;
        Point3 *op = &o->pos;
        pdir->x = op->x - me->x;
        dir.y = op->y - me->y;
        dir.z = op->z - me->z;
        float score = dist - dot * 32.0f;
        if (worldHitscan(world, from, dir, 1.0f, 0) >= 0.0f)
            continue;
        if (best < score)
            continue;
        best = score;
        bestIdx = idx;
    }
    listDestroy(&enemies);
    if (bestIdx != -1)
        listOnewayLink(&enemies, &list[bestIdx]->list00, list[bestIdx]);
}
#endif

#ifdef NONMATCHING
// Draft, 272/300 aligned, same size (measured as the method Player::playerDrawWeaponEffects(float)), same frame and stack
// layout as retail (model/tex shared at sp+0x10, one name buffer and one by-value Point3 per slot). What made the difference:
// `model`/`tex` are locals of the function that the three slots fill through a helper (retail reads them straight from the
// stack, a helper that read `*model` reloaded them through the pointer). What is left: retail loads texIndex (`lw a1,84(s5)`)
// before the gamePlayersPresent test in every slot (passing g->texIndex by value gets that load but costs 8 bytes elsewhere).
extern char netPredictionFastForward;
int inventoryItemCheckSlot(int p, item::description *d);

// Gets the model and texture of the weapon `d` from the cache slot `cache` (loading it), or the proxy model of its item.
static inline void loadWeaponModel(PlayerGold *g, item::description *d, ArmorCache *cache, _modelHeader **model,
                                   _texture **tex)
{
    char name[0x80];
    if (!gamePlayersPresent) {
        *model = 0;
        *tex = 0;
    } else if (d->entry->texture) {
        item::getPicName(name, g->texIndex, d);
        name[strlen(name) - 4] = 0;
        cacheEquipment(name, cache, model, tex);
    } else {
        *model = (_modelHeader *)item::globalItem[d->entry->proxyMeshId].resource0;
        *tex = (_texture *)item::globalItem[d->entry->proxyMeshId].resource1;
    }
}

// Draws the effects of the weapons the player holds: the one of the active weapon set and the one in the second hand, each
// with the model cached for the slot (0, 1 or 2) it is worn in. Not for a local player of a network game that is not
// being predicted.
// (Written as a free function: declaring `void playerDrawWeaponEffects(float)` in Player changes how Player::msg_hurt compiles.
// The real function is Player::playerDrawWeaponEffects(float).)
void playerDrawWeaponEffectsDraft(Player *self, float f)
{
    if (netNetworkMode && netPlayerIsLocal(self->slot)) {
        if (!(self->flags & 0x20000) || netPredictionFastForward)
            return;
    }
    PlayerGold *g = &player[self->slot];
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
#endif

#ifdef NONMATCHING
// Draft, 483/509 aligned (0x7f4 vs 0x7dc, measured as the method Player::playerDamageHandler(); the rest is the order of the
// stores and a register of the player base: retail keeps `lui s2,%hi(player)` for several uses and spells every access
// `player[slot].x`; the branch to knock down comes first (`hits >= 2`), race 0/1 is `(unsigned)race < 2`).
// Written as a free function for now, as playerDrawWeaponEffectsDraft is: declaring a new method in Player changes how
// Player::msg_hurt compiles. The real function is Player::playerDamageHandler().
// What the player does with the damage it received this frame (kinds in hurtFlags): knockback and the hurt or knockdown
// animation, the health lost with blood and gut chunks, the death (disintegration, falling animation, the other player's
// "ouch"), and the chance of a flinch.
extern int cheatInvulnerability;
extern int g_BloodLevel;
extern char netForceLocalUpdate;
extern "C" int sprintf(char *dst, const char *fmt, ...);
extern const char D_00465F60[];         // "knockdown2_"
extern const char D_00465F70[];         // "knockdown1_"
extern const char D_004846C0[];         // "a.anm"
extern const char D_004846C8[];         // "c.anm"
extern const char D_004846D0[];         // "b.anm"
extern const char D_004846D8[];         // "d.anm"
void animAddTransitionTo(AnimationState *a, AnimationHeader *h, float t, int mode);
void disintegrationEffect(GameObject *o, _modelHeader *m, AnimationState *a, Point3 at, short heading, float s, float t,
                          int flag);
void enumerateAlivePlayers(void);

// Eases the last playing animation out: it fades over `t`, and its weight is not above 1.
static inline void easeLastAnimation(Player *p, float t)
{
    if (p->animation.count >= 5) {
        p->animation.slots[p->animation.count - 1].f14 = t;
        if (p->animation.slots[p->animation.count - 1].f10 > 1.0f)
            p->animation.slots[p->animation.count - 1].f10 = 1.0f;
    }
}

void playerDamageHandlerDraft(Player *self)
{
    if (!(self->hurtFlags & 0x20000000)) {
        if (cutMode || DLG_Active()) {
            self->hurtFlags = 0;
            self->damageTaken = 0;
            return;
        }
    }
    int hits = 0;
    if (self->hurtFlags & 0x3C0000) {
        if (self->hurtFlags & 0x40000) {
            self->slideSpeed = 100.0f;
            hits = 1;
        } else if (self->hurtFlags & 0x80000) {
            self->slideSpeed = 150.0f;
            hits = 2;
        } else if (self->hurtFlags & 0x100000) {
            self->slideSpeed = 200.0f;
            hits = 3;
        } else if (self->hurtFlags & 0x200000) {
            self->slideSpeed = 250.0f;
            hits = 3;
        }
    }
    if (hits > 0) {
        short dir = self->hurtDir - self->heading;
        if (self->f578 == 8) {
            if (dir < -0x5FFF || dir >= 0x6000)
                hits = 1;
        }
        self->f578 = 3;
        self->f440 = frameNm;
        if (netPlayerIsLocal(self->slot))
            netForceLocalUpdate = 1;
        playerPlaySound(self->slot, 12);
        if (hits >= 2) {
            char name[0x40];
            if ((unsigned char)(player[self->slot].animSet - 2) < 2)
                sprintf(name, D_00465F60);
            else
                sprintf(name, D_00465F70);
            if (dir < -0x5FFF || dir >= 0x6000)
                strcat(name, D_004846C0);
            else if ((unsigned short)(dir + 0x6000) < 0x4001)
                strcat(name, D_004846C8);
            else if ((unsigned short)(dir + 0x2000) < 0x4001)
                strcat(name, D_004846D0);
            else
                strcat(name, D_004846D8);
            if (!self->playerIsAnimPlaying(name)) {
                easeLastAnimation(self, -0.083333328f);
                animAddOneShot(&self->animation, (AnimationHeader *)lumpFindResource((char *)self->resources->id, name), 0.1f,
                               0.1f, 0x80A);
            }
        } else {
            easeLastAnimation(self, -0.083333328f);
            animAddOneShot(&self->animation,
                           (AnimationHeader *)self->resources[8 + 13 * player[self->slot].animSet + 7].anim, 0.1f, 0.1f, 10);
        }
    }
    float damage = self->damageTaken;
    if (damage > 0 && self->f578 != 4) {
        if (cheatInvulnerability) {
            if (!(self->hurtFlags & 0x20000000)) {
                self->damageTaken = 0;
                damage = 0;
            }
        }
        player[self->slot].hp -= damage;
        Point3 at;
        at.x = self->pos.x;
        at.y = self->pos.y;
        at.z = self->pos.z + 36.0f;
        if (g_BloodLevel > 0 || netNetworkMode) {
            if (self->hurtFlags & 0xD) {
                if (g_BloodLevel > 0)
                    addEffect(0, at);
                if (!(syncRand() & 7)) {
                    void *mem = blockAlloc(0x268);
                    if (mem)
                        new (mem) GutChunk(at, 2, 1, 1.0f);
                }
            }
        }
        if (self->hurtFlags & 0x10) {
            if (player[self->slot].hp <= 0)
                disintegrationEffect(self, self->modelHeader, &self->animation, self->pos, self->heading, 1.0f, 0.0f, 0);
        }
        self->damageTaken = 0;
        self->flags |= 0x100;
        if (player[self->slot].hp <= self->damageTaken) {
            self->flags |= 0x8;
            player[self->slot].hp = self->damageTaken;
            int race = player[self->slot].texIndex;
            if ((unsigned)race < 2 || race == 4 || race == 5 || race == 8 || race == 9) {
                if (player[self->slot].animSet == 2)
                    animAddTransitionTo(&self->animation, (AnimationHeader *)self->resources[2].anim, 0.5f, 0x206);
                else
                    animAddTransitionTo(&self->animation, (AnimationHeader *)self->resources[1].anim, 0.5f, 0x206);
            } else
                animAddTransitionTo(&self->animation, (AnimationHeader *)self->resources[1].anim, 0.5f, 0x206);
            self->f578 = 4;
            self->f440 = frameNm;
            self->flags |= 1;
            enumerateAlivePlayers();
            if (netPlayerIsLocal(self->slot)) {
                gameNetKick(1);
                netForceLocalUpdate = 1;
            }
            if (nmPlayers >= 2) {
                int other = self->slot == 0;
                if (player[other].hp > 0)
                    playerPlaySound(other, 3);
            }
        } else if (!(self->hurtFlags & 0x400000)) {
            if (self->f578 != 3 && self->f578 != 7 && self->f444 != 2) {
                float chance = 0.04f - player[self->slot].f0E0 * 0.04f;
                if (chance < self->damageTaken)
                    chance = self->damageTaken;
                if ((float)syncRand() < chance * 65536.0f || (self->hurtFlags & 0x4000000)) {
                    self->f578 = 3;
                    self->f440 = frameNm;
                    if (netPlayerIsLocal(self->slot))
                        netForceLocalUpdate = 1;
                    playerPlaySound(self->slot, 12);
                    easeLastAnimation(self, -0.083333328f);
                    animAddOneShot(&self->animation,
                                   (AnimationHeader *)self->resources[8 + 13 * player[self->slot].animSet + 7].anim, 0.1f,
                                   0.1f, 10);
                }
            }
        }
    }
    self->hurtFlags = 0;
}
#endif

#include "particle.h"
extern const float D_004804C8, D_004804CC, D_004804D0, D_004804D4, D_004804D8, D_004804DC, D_004804E0, D_004804E4;
extern char D_00465130[];       // "spel_cas_curelw.anm"

#ifdef NONMATCHING
// Draft, 112/355 aligned (0x50c vs 0x58c): the logic, the LightEffect call (floats in f12-f19, 4 on the stack) and the function-
// local ParticleDef agree; retail keeps `off`, `at` and the particle vectors (q, dir, to, diff, fast, vel) as separate Point3
// temporaries in memory (frame 0x1C0 vs ours 0x190) and reloads each component through them, ours folds most away.
// The effect when the player rises from the dead: the recall key is locked for a while, a light flashes on the player, a sound
// plays, and a spray of particles bursts from the surface of the model (one more burst for every `D_004804DC` of cubed
// shadow-point scale).
void Player::resurectEffect()
{
    f4A4 = netNetworkMode ? 0x5A : 0x3C;
    if (recallOn)
        f4A4 = 1;
    flags |= 2;
    void *mem = blockAlloc(0xBC);
    if (mem) {
        Point3 off;
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 36.0f;
        Point3 at = pos;
        at.x += off.x;
        at.z += off.z;
        new (mem) LightEffect(at, 128.0f, 128.0f, 256.0f, -50.0f, 0.0f, 0.0f, 0.0f, 0.0f, 240.0f, 120.0f, 0.0f,
                              f4A4 * D_004804C8);
    }
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_004845F8, D_00465130), player[slot].creature, 1.0f);
    static ParticleDef resurectParticle(0x46, 0x53, 0x4A, 0x23, 0x1F, 0x2B, 0x4B, 0x37, 0.0f, D_004804CC, 0.0f, 3, 1, 8, 0);
    int n = modelGetNmShadowPoints(modelHeader);
    float acc = 0.0f;
    for (int i = 0; i < n; i++) {
        Point3 sp;
        float sf;
        modelGetShadowPos(modelHeader, &animation, pos, heading, i, &sp, &sf, 0, 1.0f);
        acc += sf * sf * sf;
        while (0.0f < acc) {
            float scale = sf * D_004804D8 * D_004804E0;
            acc -= D_004804DC;
            Point3 q;
            q.x = ((float)(int)eRand() * (1.0f / 65536.0f) - 0.5f) * scale;
            q.y = ((float)(int)eRand() * (1.0f / 65536.0f) - 0.5f) * scale;
            q.z = ((float)(int)eRand() * (1.0f / 65536.0f) - 0.5f) * scale;
            q.x += sp.x;
            q.y += sp.y;
            q.z += sp.z;
            Point3 v;
            do {
                v.x = (float)(int)eRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
                v.y = (float)(int)eRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
                v.z = (float)(int)eRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
            } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
            Point3 dir;
            dir.x = v.x * D_004804D0;
            dir.y = v.y * D_004804D0;
            dir.z = v.z * D_004804D0;
            Point3 to;
            to.x = q.x + dir.x;
            to.y = q.y + dir.y;
            to.z = q.z + dir.z;
            Point3 diff;
            diff.x = to.x - q.x;
            diff.y = to.y - q.y;
            diff.z = to.z - q.z;
            Point3 fast;
            fast.x = diff.x * D_004804D4;
            fast.y = diff.y * D_004804D4;
            fast.z = diff.z * D_004804D4;
            Point3 vel;
            vel.x = fast.x * 0.5f;
            vel.y = fast.y * 0.5f;
            vel.z = fast.z * 0.5f;
            P_AddParticle(&resurectParticle, &to, &vel, (float)(int)eRand() * (1.0f / 65536.0f) * D_004804E4);
        }
    }
}
#endif

extern const float D_004804EC, D_004804F0, D_004804F4;
extern const char D_004660D8[];         // "hit_mtlplate_slash_miss.anm"
extern ParticleDef trailParticleSpark asm("trailParticleSpark_007CB550");   // static in the unit; initialiser not decompiled
extern ParticleDef blueSpark;
extern ParticleDef redSpark;
void modelGetCharAttachmentPos(_modelHeader *m, Point3 at, short heading, AnimationState *a, int index, Point3 *out,
                               Point3 *out2, float scale);

#ifdef NONMATCHING
// Draft, 185/398 aligned (0x638 vs 0x5c8): the structure agrees (sound + two attachment points, the 50-spark fan of kind 0, the
// per-shadow-point loop of kinds 1 and 2) but ours is 0x70 bytes bigger: retail copies the hit point and `at`/`off` through
// separate Point3 temporaries once (fp-relative struct copies) where ours rebuilds them in every pass, and reuses one 0xC0 vector.
// The sparks of a blocked blow: kind 0 (the first call, with its sound) sprays 50 sparks from the middle of the player's two
// hands; kinds 1 and 2 (blue, red) throw five sparks from each point of the model.
void Player::playerBlockSparks(int kind)
{
    char name[0x50];
    if (kind == 0) {
        sprintf(name, D_004660D8);
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_004845F8, name), player[slot].creature, 1.0f);
    }
    Point3 a, b;
    modelGetCharAttachmentPos(modelHeader, pos, heading, &animation, 0, &a, 0, 1.0f);
    modelGetCharAttachmentPos(modelHeader, pos, heading, &animation, 1, &b, 0, 1.0f);
    Point3 mid;
    mid.x = (a.x + b.x) * 0.5f;
    mid.y = (a.y + b.y) * 0.5f;
    mid.z = (a.z + b.z) * 0.5f;
    if (kind == 0) {
        Point3 vel;
        vel.x = icos(heading) * 10.0f;
        vel.y = isin(heading) * 10.0f;
        vel.z = 10.0f;
        for (int i = 0; i < 50; i++) {
            Point3 v;
            do {
                v.x = (float)(int)eRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
                v.y = (float)(int)eRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
                v.z = (float)(int)eRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
            } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
            v.x *= 5.0f;
            v.y *= 5.0f;
            v.z *= 5.0f;
            vel.x += v.x;
            vel.y += v.y;
            vel.z += v.z;
            P_AddParticle(&trailParticleSpark, &mid, &vel, 0.0f);
        }
        return;
    }
    int n = modelGetNmShadowPoints(modelHeader);
    if (!n)
        return;
    for (int i = 0; i < n; i++) {
        Point3 hit;
        float w;
        modelGetShadowPos(modelHeader, &player[slot].creature->animation, pos, heading, i, &hit, &w, 0, 1.0f);
        Point3 off;
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 36.0f;
        Point3 at = pos;
        at.x += off.x;
        at.z += off.z;
        for (int k = 4; k >= 0; k--) {
            Point3 d;
            d.x = hit.x - at.x;
            d.y = hit.y - at.y;
            d.z = hit.z - at.z;
            Point3 vel;
            vel.x = d.x * D_004804EC;
            vel.y = d.y * D_004804EC;
            vel.z = d.z * D_004804EC;
            Point3 v;
            do {
                v.x = (float)syncRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
                v.y = (float)syncRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
                v.z = (float)syncRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
            } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
            v.x *= D_004804F0;
            v.y *= D_004804F0;
            v.z *= D_004804F0;
            vel.x += v.x;
            vel.y += v.y;
            vel.z += v.z;
            if (kind == 1)
                P_AddParticle(&blueSpark, &hit, &vel, (float)syncRand() * (1.0f / 65536.0f) * D_004804F4);
            else if (kind == 2)
                P_AddParticle(&redSpark, &hit, &vel, (float)syncRand() * (1.0f / 65536.0f) * D_004804F4);
        }
    }
}
#endif
