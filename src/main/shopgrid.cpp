// main/shopDaemon's shopInventoryGridRun, in a file of its own.
#ifdef NONMATCHING
#include "net.h"
#include "item.h"
#include "pad.h"
#define INVENTORY_STONE
#include "inventory.h"
#include "texture.h"
#include "gameobject.h"
#include "creature.h"
#include "vec.h"

extern int buySellVertSpacing;
extern int gameControlPaused;
extern struct pad netLocalPad[4];
extern struct pad zeroPad_007D03E8;     // a pad with nothing pressed
extern int shopDisableMouse[2];
extern int shopMouseDecay[2];
extern int hideAbilityAdjustMouse[2];
extern int sellMode[4];
extern char multiHelpMessageOn[4];
extern char helpMessageOn;
extern int padBackButton, padAcceptButton, infoButton, equipButton, dropButton;
extern InventoryState shop[];
extern _texture *rcursor;
extern int levelFlags;
extern int fullCount;
extern float maxDistance;
extern GameObject *itemToDestroy;
extern item::list shopList[3];
extern int shopMsgHandle;
struct Combine {                        // what a stone gives: its name, then the attributes for a weapon and for armour
    char *name;
    char *text[2];
};
extern Combine combineTable[];

extern "C" int strcmp(const char *a, const char *b);
extern "C" char *strstr(const char *a, const char *b);
extern "C" int sprintf(char *dst, const char *fmt, ...);
void *lumpFindResource(char *lump, char *name);
int soundPlaySequence(struct AnimationHeader *h, GameObject *at, float volume);
int netPlayerIsLocal(int p);
int netSendMessage(int handle, unsigned char *buf, int len);
int playerGetFeatRank(int p, long long feat);
void playerRecomputeWeight(int p);
void playerRecomputeAbilityModifiers(void);
void playerPlaySound(int who, int sound);
unsigned short *textGetString(char *name);
void multiHudAddHelpMessage(int p, unsigned short *title, unsigned short *body, int side);
int hudRunYesNo(unsigned short *text, int width, int who, int x, int y);
void updateTaskBar(int p, screenStruct *s);
void shopRunMouseLogic(int p, int side, screenStruct *s, int last);
void doHelpfulMessage(int p, int who, screenStruct *s, int a, int b, item::description *d);
int itemEquipped(int p, item::description *d);
void msgEquipItem(int slot, item::description *d, int hand);
void msgUnequipItem(int slot, item::description *d);
void msgInventoryGridDropItem(int a, int b, char c, int d, int e, int f, int g);
void msgInvItemSetAttributes(int p, int page, char *text, item::description *d);
int shopItemSetAttributes(int p, int page, char *text, item::description *d);
void objectFindInBox(Point3 lo, Point3 hi, GameObject **out, int max);
void objectIterateGrid(void (*f)(GameObject *));
void countItems(GameObject *o);

struct ItemPage {               // a page of the inventory: the items and how many there are
    item::description items[64];
    int count;                  // 0x1200
    int pad;
};
struct PlayerPages {            // the start of a PlayerGold, its inventory pages as the item lists they are
    char pad000[0x148];
    ItemPage pages[3];          // 0x148
};
typedef item::description GridPage[9][75];      // 9 columns of 75 cells
typedef GridPage ItemGrid[3];                   // a screen's item grid: a page for each category
struct Dropper {                // the player's object: one item at a time is on its way out of the inventory
    char pad000[0x46A];
    char dropping;              // 0x46A
    void setDropping(int on) { dropping = on; }
};

#define MSG_WRITE(T, v) (*(T *)m = (v), m += sizeof(T))

// Tells the other players that a player buys the shop's item that matches `item`.
inline void msgShopBuy(char who, item::description *item)
{
    unsigned char msg[0x190];
    unsigned char *m = msg;
    item::description *found = 0;
    item::list *list = shopList;
    for (int l = 0; l < 3; l++, list++) {
        for (int i = 0; i < list->count; i++) {
            if (((item::description *)list->items)[i].compareToItem(item))
                found = &((item::description *)list->items)[i];
        }
    }
    if (found) {
        MSG_WRITE(signed char, 0);
        MSG_WRITE(signed char, who);
        MSG_WRITE(short, 0);
        MSG_WRITE(item::description *, found);
        netSendMessage(shopMsgHandle, msg, m - msg);
    }
}

// Tells the other players that a player sells the item `index` of an inventory page, from cell (d, e) of the grid.
inline void msgShopSell(int a, int b, char c, int d, int e, int f, int g)
{
    unsigned char buf[0x190];
    buf[0] = 1;
    buf[1] = a;
    *(short *)(buf + 2) = d;
    *(int *)(buf + 4) = b;
    *(short *)(buf + 8) = e;
    buf[10] = c;
    buf[11] = f;
    buf[12] = g;
    netSendMessage(shopMsgHandle, buf, 13);
}

inline void clearMenu(screenStruct *s)
{
    s->f14 = 0;
    s->f24 = 0;
    s->f28 = 0;
    s->f18 = 0;
    s->f1C = 0;
    s->f3C = 0;
    s->f40 = 0;
}

// Draft, 1273 of 1280 with an empty debug macro between msgInvItemSetAttributes and msgInventoryGridDropItem (retail keeps the store of
// `mode`, 0x128c, between those two calls; without the macro it goes above both). Left: retail reads s->f68 before that store.
// Runs the item grid of a screen of player `p` for a frame. `mode`: 0 buying, 1 selling, 2 the inventory, 3 the inventory while a
// stone is chosen that is to be worked into the item picked next; `side` is the half of the screen. The cell under the mouse is what
// the buttons act on.
void shopInventoryGridRun(int p, int mode, int side, screenStruct *s)
{
    if (p < 0)
        return;
    PlayerGold *g = &player[p];
    struct pad *pd;
    if (gameControlPaused)
        pd = &zeroPad_007D03E8;
    else
        pd = &netLocalPad[p];
    int visible = s->f24 - buySellVertSpacing * 2;
    float offset = 0.0f;
    if (visible < 0)
        visible = 0;
    if (!shopDisableMouse[side] && !shopMouseDecay[side] && !hideAbilityAdjustMouse[side] && (pd->pressed & padBackButton)
            && !multiHelpMessageOn[p] && !helpMessageOn && !sellMode[side]) {
        if (netPlayerIsLocal(p))
            soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "menu_shop_back.anm"), 0, 1.0f);
        if (mode < 2) {
            shop[side].f4C = 3;
            clearMenu((screenStruct *)&shop[side]);
            int line = shop[side].f54;
            shop[side].f18 = line;
            shop[side].f24 = line * 39;
        }
        statsScreen[side].f24 = 0;
        statsScreen[side].f18 = 0;
    }
    if (s->f50 >= 4) {
        if (!statsScreen[side].f14)
            updateTaskBar(p, s);
    } else {
        updateTaskBar(p, s);
    }
    if (!shopDisableMouse[side] && !shopMouseDecay[side] && !hideAbilityAdjustMouse[side])
        shopRunMouseLogic(p, side, s, s->f50 == 5 ? 500 : 2239);
    int cellW = 32;
    int cellH = 34;
    int left = (int)(s->f44 - (float)s->f00 - 17.0f);
    offset = 140 - (rcursor->height >> 1) - visible;
    int above = (int)(s->f48 + offset + (float)s->f28 - 229.0f);
    int column = left / cellW;
    int row = above / cellH;
    if (above < 0)
        row = -1;
    if (left < -4)
        column = -4;
    int helped = 0;
    for (int r = 0; r < 75; r++) {
        for (int c = 0; c < 9; c++) {
            item::description *it;
            if (mode == 0)
                it = &((ItemGrid *)shopGrid)[side][s->f50][c][r];
            else
                it = &((ItemGrid *)invGrid)[side][s->f50][c][r];
            if (player[p].abilityPoints && s->f50 == 5)
                continue;
            if (s->f50 >= 3)
                continue;
            if (row != r || column != c)
                continue;
            if (!it->entry)
                continue;
            int hit[2];
            int many = 0;
            if (mode == 0 || mode == 1) {
                hit[0] = pd->pressed & infoButton;
                hit[1] = pd->repeat & infoButton;
            } else {
                hit[0] = pd->pressed & padAcceptButton;
                hit[1] = pd->repeat & padAcceptButton;
            }
            if (it->entry->armorKind == 8) {
                if (it->quantity > 20)
                    many = 1;
            } else if (it->quantity > 1) {
                many = 1;
            }
            if (mode == 0) {
                if (multiHelpMessageOn[p] || helpMessageOn)
                    continue;
                if (hit[many]) {
                    float scale = 1.0f;
                    if (it->entry->armorKind == 8 && playerGetFeatRank(p, 0x10000))
                        scale = 0.5f;
                    float weight = item::getWeight(it) * scale;
                    if (item::getValue(it) <= g->gold) {
                        if (player[p].pages[s->f50].used >= 64) {
                            if (netPlayerIsLocal(p))
                                soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "menu_shop_nobuy.anm"), 0, 1.0f);
                        } else if (g->carry.weight + weight <= g->carry.maxWeight) {
                            if (netPlayerIsLocal(p))
                                soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "menu_shop_buy.anm"), 0, 1.0f);
                            msgShopBuy(p, it);
                            playerRecomputeWeight(p);
                        } else {
                            if (netPlayerIsLocal(p))
                                soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "menu_shop_nobuy.anm"), 0, 1.0f);
                            unsigned short *title = textGetString("CantHoldTitle");
                            multiHudAddHelpMessage(p, title, textGetString("CantHold"), side);
                            playerPlaySound(p, 0);
                        }
                    } else {
                        if (netPlayerIsLocal(p))
                            soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "menu_shop_nobuy.anm"), 0, 1.0f);
                        unsigned short *title = textGetString("CantBuyTitle");
                        multiHudAddHelpMessage(p, title, textGetString("CantBuy"), side);
                    }
                }
            } else if (mode == 1) {
                float value = (float)item::getValue(it);
                if (it->entry->armorKind == 8 || strstr(it->entry->name, "spear"))
                    value *= 20.0f;
                value /= (float)it->quantity;
                int pay = (int)(value * 0.2f);
                if (pay < 1)
                    pay = 1;
                if (hit[many] && s->f3C == 0.0f)
                    sellMode[side] = 1;
                if (sellMode[side]) {
                    GridPage *page = &((ItemGrid *)invGrid)[side][s->f50];
                    int answer = 3;
                    if (it->flags & 0x4000000000LL) {
                        sellMode[side] = 0;
                        if (netPlayerIsLocal(p))
                            soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "menu_shop_nobuy.anm"), 0, 1.0f);
                        unsigned short *title = textGetString("CantSellTitle");
                        multiHudAddHelpMessage(p, title, textGetString("CantSell"), side);
                        return;
                    }
                    if (itemEquipped(p, &((PlayerPages *)g)->pages[s->f50].items[(*page)[c][r].pad22])) {
                        int x = -160;
                        if (side == 1)
                            x = 160;
                        shopMouseDecay[side] = 100;
                        answer = hudRunYesNo(textGetString("AreYouSure"), -150, p, x, 0);
                        if (answer == 2) {
                        } else if (answer == 1) {
                            shopMouseDecay[side] = 0;
                            sellMode[side] = 0;
                        }
                    }
                    if (answer >= 2) {
                        shopMouseDecay[side] = 0;
                        if (netPlayerIsLocal(p))
                            soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "menu_shop_buy.anm"), 0, 1.0f);
                        if (it->entry) {
                            if (!((Dropper *)player[p].creature)->dropping) {
                                ((Dropper *)player[p].creature)->setDropping(1);
                                msgShopSell(p, it->pad22, it->entry->category, c, r, side, 1);
                            }
                        }
                        playerRecomputeWeight(p);
                        playerRecomputeAbilityModifiers();
                        sellMode[side] = 0;
                    }
                }
            } else if (mode == 2) {
                if (multiHelpMessageOn[p] || helpMessageOn)
                    continue;
                helped = 1;
                doHelpfulMessage(side, p, (screenStruct *)&inventory[side], 2, 0, it);
                if (s->f3C == 0.0f) {
                    int drop = pd->pressed & dropButton;
                    if (many)
                        drop = pd->repeat & dropButton;
                    s->f70 = 0;
                    s->f60 = it;
                    if (pd->pressed & equipButton) {
                        if (it->flags & 0x800000000LL) {
                            s->f64 = it;
                            mode = 3;
                            s->f58 = helped;
                            s->f68 = c;
                            s->f6C = r;
                        } else {
                            ItemPage *pack = &((PlayerPages *)g)->pages[s->f50];
                            GridPage *page = &((ItemGrid *)invGrid)[side][s->f50];
                            item::description *own = &pack->items[(*page)[c][r].pad22];
                            if (itemEquipped(p, own))
                                msgUnequipItem(p, own);
                            else
                                msgEquipItem(p, own, 0);
                        }
                    } else if (drop) {
                        if (it->flags & 0x4000000000LL) {
                            if (netPlayerIsLocal(p))
                                soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "menu_shop_nobuy.anm"), 0, 1.0f);
                            unsigned short *title = textGetString("CantDropQuestTitle");
                            multiHudAddHelpMessage(p, title, textGetString("CantDropQuestBody"), side);
                            return;
                        }
                        GameObject *near[128];
                        int count = 0;
                        objectFindInBox(player[p].creature->pos - Point3(240.0f, 240.0f, 12000.0f), player[p].creature->pos + Point3(240.0f, 240.0f, 12000.0f), near, 128);
                        while (near[count])
                            count++;
                        fullCount = 0;
                        maxDistance = 0.0f;
                        itemToDestroy = 0;
                        objectIterateGrid(countItems);
                        if (levelFlags & 0x4000)
                            fullCount *= 4;
                        if (fullCount >= 128 && itemToDestroy) {
                            delete itemToDestroy;
                            itemToDestroy = 0;
                        }
                        if (count > 32) {
                            if (netPlayerIsLocal(p))
                                soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "menu_shop_nobuy.anm"), 0, 1.0f);
                            unsigned short *title = textGetString("CantDropTitle");
                            multiHudAddHelpMessage(p, title, textGetString("CantDrop"), side);
                        } else if (it->entry) {
                            if (!((Dropper *)player[p].creature)->dropping) {
                                ((Dropper *)player[p].creature)->setDropping(1);
                                msgInventoryGridDropItem(p, it->pad22, it->entry->category, c, r, side, 0);
                            }
                        }
                    }
                }
            } else if (mode == 3) {
                if (multiHelpMessageOn[p] || helpMessageOn)
                    continue;
                helped = 1;
                doHelpfulMessage(side, p, (screenStruct *)&inventory[side], 3, 0, it);
                if (s->f3C == 0.0f) {
                    GridPage *page = &((ItemGrid *)invGrid)[side][s->f50];
                    s->f70 = 0;
                    s->f60 = it;
                    if (pd->pressed & equipButton) {
                        if (it->suffix == 0xFF && it->entry->armorKind != 8 && (it->entry->category == 0 || it->entry->category == 1)
                                && !(it->flags & 0x1000000)) {
                            char text[208];
                            int k;
                            for (k = 0; combineTable[k].name; k++) {
                                if (!strcmp(s->f64->entry->name, combineTable[k].name)) {
                                    if (!combineTable[k].text[it->entry->category]) {
                                        if (netPlayerIsLocal(p))
                                            soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "menu_shop_nobuy.anm"), 0, 1.0f);
                                        unsigned short *title = textGetString("CantCombineTitle");
                                        multiHudAddHelpMessage(p, title, textGetString("CantCombine"), side);
                                        return;
                                    }
                                    sprintf(text, "%s", combineTable[k].text[it->entry->category]);
                                    break;
                                }
                            }
                            if (!combineTable[k].name)
                                return;
                            int done = 0;
                            for (int i = 0; i < 75; i++) {
                                for (int j = 0; j < 9; j++) {
                                    if ((*page)[j][i].compareToItem(it))
                                        done = shopItemSetAttributes(p, s->f50, combineTable[k].text[it->entry->category], &(*page)[j][i]);
                                }
                            }
                            if (!done)
                                return;
                            msgInvItemSetAttributes(p, s->f50, combineTable[k].text[it->entry->category], &((PlayerPages *)&player[p])->pages[s->f50].items[it->pad22]);
                            do {} while (0);        // a debug macro that is empty here
                            msgInventoryGridDropItem(p, s->f64->pad22, s->f64->entry->category, s->f68, s->f6C, side, 2);
                            mode = 2;
                            playerRecomputeWeight(p);
                            s->f58 = 0;
                        } else {
                            if (it->suffix != 0xFF) {
                                unsigned short *title = textGetString("CantCombineTitle");
                                multiHudAddHelpMessage(p, title, textGetString("CantCombineMagic"), side);
                            } else {
                                unsigned short *title = textGetString("CantCombineTitle");
                                multiHudAddHelpMessage(p, title, textGetString("CantCombine"), side);
                            }
                            if (netPlayerIsLocal(p))
                                soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "menu_shop_nobuy.anm"), 0, 1.0f);
                        }
                    }
                }
            }
        }
    }
    if (!helped && (mode == 2 || mode == 3))
        doHelpfulMessage(side, p, (screenStruct *)&inventory[side], mode, 0, 0);
}
#endif
