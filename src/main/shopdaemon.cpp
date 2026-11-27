// Unit main/ShopDaemon.
#include "resource.h"
#include "net.h"
#include "item.h"
#include "pad.h"
#include "font.h"
#include "netlobby.h"
#include "inventory.h"
#include "gameobject.h"
#include "texture.h"

extern const char D_004849F0[];         // "hud.lmp"
extern const char D_00467820[];         // "helpbar.tex"

void shopInventoryGridRun(int player, int d, int a, screenStruct *s);
void shopInventoryGridDraw(int player, int d, int a, screenStruct *s);

void shopClipGridCoordinates(int *unused0, int *x, int *unused2, int *y)
{
    if (*x < 0x69) *x = 0x69;
    if (*y < 0x69) *y = 0x69;
    if (*x >= 0x259) *x = 0x258;
    if (*y >= 0x259) *y = 0x258;
}

extern int shopRunning;

// Which hot spot of the shop's row of buttons (3 in the shop, 6 otherwise) the mouse is over; -1 outside the row.
int shopMouseOnHotSpot(screenStruct *s)
{
    int y = (int)s->f48;
    int x = (int)(s->f44 - (float)s->f00);
    int first = 0x10;
    if (shopRunning)
        first = 0x5B;
    int row = -1;
    if (y < 0x62) {
        row = (x - first) / 47;
        if (row < 0)
            row = 0;
        if (shopRunning) {
            if (row >= 3)
                row = 2;
        } else if (row >= 6) {
            row = 5;
        }
    }
    return row;
}

struct ShopMouseDecay {
    int x;
    int y;
};
extern ShopMouseDecay shopMouseDecay;
extern int sellMode[4];
extern int gameNoDraw;
extern int gameControlPaused;
extern int gamePause;
extern char objectDrawEnable;
extern char floorDrawEnable;
void inventoryUnload(void);
void engineRemoveTask(void (*func)(void));
void shopFrame(void);
void hudNetWaitMsgReady(void);

#ifdef NONMATCHING
// Draft, 30/39 aligned, same size: everything agrees (the order of these stores gives retail's `li a1,3` for the loop counter)
// except that retail addresses shopMouseDecay from its first byte (`sw zero,4(a0)` for y then `sw zero,0(a0)`), where ours takes
// the address of y as the base (-4(a0), 0(a0)). With x stored before y the base is right but the scheduler moves the floor store
// before `li a1,3` and the counter lands in v0 (34/39).
// Closes the shop: the game is drawn and runs again, the camera goes back, and the shop's task stops. In a network game the
// players wait for each other before the pause is lifted.
void shopKick(void)
{
    if (shopRunning) {
        objectDrawEnable = 1;
        shopMouseDecay.y = 0;
        shopRunning = 0;
        gameNoDraw = 0;
        floorDrawEnable = 1;
        shopMouseDecay.x = 0;
        for (int i = 3; i >= 0; i--)
            sellMode[i] = 0;
        gameControlPaused = 0x3C;
        interfaceOn = 0;
        gameCam->Pop();
        inventoryUnload();
        engineRemoveTask(shopFrame);
        if (netNetworkMode) {
            hudNetWaitMsgReady();
            return;
        }
        gamePause = 0;
    }
}
#endif

extern item::list shopList[3];          // the shop's three item lists
extern int shopMsgHandle;
int netSendMessage(int handle, unsigned char *buf, int len);

#define MSG_WRITE(T, v) (*(T *)p = (v), p += sizeof(T))

#ifdef NONMATCHING
// Draft, 57/60 aligned, 0xec vs 0xf0: retail has an `xori v0,v0,0` on the compareToItem result before the `movn` (what writes
// `x ^ 0` for a bool? `!= false`, `bool same` locals and plain `if` compile to the bare movn; `== true` gives `xori 1` + movz
// at the right size, 0xf0) and loads `move s0,s2` before the `blez`. The message layout (0, who, short 0, the item) and the stack buffer agree.
// Tells the other players that a player buys the shop's item that matches `item`.
void msgShopBuy(char who, item::description *item)
{
    unsigned char msg[0x190];
    unsigned char *p = msg;
    item::description *found = 0;
    item::list *list = shopList;
    for (int l = 0; l < 3; l++, list++) {
        item::description *d = (item::description *)list->items;
        for (int i = 0; i < list->count; i++, d++) {
            if (d->compareToItem(item))
                found = d;
        }
    }
    if (found) {
        MSG_WRITE(signed char, 0);
        MSG_WRITE(signed char, who);
        MSG_WRITE(short, 0);
        MSG_WRITE(item::description *, found);
        netSendMessage(shopMsgHandle, msg, p - msg);
    }
}
#endif

// Runs the item grid of a player's shop screen, and draws it when the player is a local one.
void displayItems(int a, int p, screenStruct *s, int d)
{
    shopInventoryGridRun(p, d, a, s);
    if (netPlayerIsLocal(p))
        shopInventoryGridDraw(p, d, a, s);
}

// Prints a help line at the bottom of the screen, over the help bar texture.
void printHelpMessage(unsigned short *text)
{
    fontStart(mediumFont, 7, 0x80464646, -1);
    fontPrintCenteredu(0x140, 0x19C, text, 1000000);
    fontEnd();
    textureDrawColor((_texture *)lumpFindResource((char *)D_004849F0, (char *)D_00467820), 0, 0x19C, 7, 0x40808080);
}

// Buys an item for the player when the gold covers its value.
void shopBuy(char p, item::description *d)
{
    PlayerGold *g = &player[p];
    if (!(g->gold < item::getValue(d))) {
        g->gold -= item::getValue(d);
        addItemToInventory(p, d, 1);
    }
}

void rectangleDraw(int x1, int y1, int x2, int y2, int color, unsigned int flags);

// Draws a vertical gradient from line y0 to line y1: one line of the rectangle between x0 and x1 per step, its alpha going
// from 0 towards 128 over the lines (lines above 0x5D are skipped).
void shopDrawGradient(int x0, int y0, int x1, int y1)
{
    int step = 1;
    if (y1 < y0)
        step = -1;
    float per = 128.0f / (float)(y1 - y0);
    float alpha = 0.0f;
    while (y0 != y1) {
        alpha += per * (float)step;
        if (alpha > 128.0f)
            alpha = 128.0f;
        if (alpha < 0.0f)
            alpha = 0.0f;
        if (y0 >= 0x5D)
            rectangleDraw(x0, y0, x1, y0 + 1, 4, (int)alpha << 24);
        if (y0 != y1)
            y0 += step;
    }
}

extern struct pad netLocalPad[4];

extern _texture *scaleTex[];            // the weight scale's bar, one per 14 percent
extern const char D_00484950[];         // "%.1f/%d"
void fontPrint(int x, int y, char *text, int color);
void displayWeight(playerStruct *p, screenStruct *s);       // in isolated.cpp


extern "C" unsigned int strlen(const char *s);

#ifdef NONMATCHING
// Draft, 30/52 aligned (0xb8 vs 0xd0): the logic is retail's (its odd `len % 3 ? : len / 2` carry included) and with `half`
// as a named local the choice is a movz like retail's, but retail first copies the remainder (`move a2,a0`), builds the test with
// `xori v0,a0,0` and keeps the loop counter and the offset in other registers (same `xori x,0` + movn/movz as msgShopBuy).
// Ours turns the loop into a down-counter (bnez on the count) where retail counts up with `slt`; tried (2026-11-27): i*4 for the
// offset (merged with the counter), a `char *p = s + len` for the store (retail's `addu v0,t0,v0` shape), `?:` for the remainder.
// Puts commas into a number written as digits ("1234567" -> "1,234,567"): one per group of three digits, made room for by
// shifting the tail of the string right.
void commaString(char *s)
{
    int len = strlen(s);
    int commas = (len - 1) / 3;
    int end = len + commas + 1;
    int off = 0;
    for (int i = 0; i < commas; i++) {
        int half = len / 2;
        len %= 3;
        if (len == 0)
            len = half;
        char *p = s + len;
        for (int k = end; k >= len + off; k--)
            s[k] = s[k - 1];
        p[off] = ',';
        off += 4;
    }
}
#endif

extern _texture *moneyTex[];            // the gold pile's picture, one per 100 gold (the 7th for everything above)
extern const char D_00484948[];         // "%d"
extern "C" int sprintf(char *dst, const char *fmt, ...);
int fontStringSize(Font *f, char *text, int arg);

#ifdef NONMATCHING
// Draft, 79/115 aligned, 0x1b4 vs 0x1cc: the comma insertion is commaString's body, written out (same logic, same differences
// from retail: the remainder copy and `xori` test, the loop registers). Retail tests the texture's flag with `andi 0x800` +
// `sltu` where `(flags & 0x800) != 0` gives `srl 11` + `andi 1` (`!!` and a bool-valued ternary make it branch).
// Draws the gold: the pile of coins (bigger with more gold) and the amount with a comma every three digits, capped at 99999999,
// at the right edge of the screen.
void displayGold(playerStruct *p, screenStruct *s)
{
    char text[0x30];
    int pile = p->gold / 100;
    int size = 6;
    if (pile < 6)
        size = pile;
    _texture *tex = moneyTex[size];
    unsigned short flags = tex->flags;
    int lift = (flags & 0x800) != 0;
    textureDrawColor(tex, s->f00 + 0x116, lift + s->f04 + 0x26 - tex->height, 1, 0x80808080);
    fontStart(smallFont, 1, 0x80323C3C, -1);
    if (p->gold > 99999999)
        p->gold = 99999999;
    sprintf(text, D_00484948, p->gold);
    int len = strlen(text);
    int commas = (len - 1) / 3;
    int end = len + commas + 1;
    int off = 0;
    for (int i = 0; i < commas; i++) {
        int half = len / 2;
        int first = len % 3;
        len = first == 0 ? half : first;
        int pos = len + off;
        for (int k = end; k >= pos; k--)
            text[k] = text[k - 1];
        text[off + len] = ',';
        off += 4;
    }
    fontPrint(s->f00 - fontStringSize(smallFont, text, 100000) + 0x113, s->f04 + 0x10, text, 100000);
    fontEnd();
}
#endif

extern char multiHelpMessageOn[4];
extern int shopDisableMouse[2];
extern int hideAbilityAdjustMouse[2];
extern struct pad zeroPad_007D03E8;     // a pad with nothing pressed
extern const float D_004805D8;          // the mouse's speed with the stick
extern const float D_004805DC;
extern const float D_004805E0;
extern const float D_004805E4;

// Moves the shop's mouse cursor with the stick of the player's pad (keeping it on the screen's half) and scrolls the item grid
// (its first row, `f28`, up to `last`) when the cursor reaches the top or the bottom of the screen.
void shopRunMouseLogic(int p, int side, screenStruct *s, int last)
{
    struct pad *pd;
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

extern const char D_00484928[];         // "spear"
extern const float D_004805A0;          // what a sale pays of an item's value
extern "C" char *strstr(const char *a, const char *b);
void playerLogInventory(int p);
void inventoryGridDropItem(int p, int index, char page, int a, int b, int c, int d);

#define MSG_READ(T) (*(T *)(p += sizeof(T), p - sizeof(T)))

#ifdef NONMATCHING
// Draft, 56/134 aligned (0x218 vs 0x220): the logic and the message layout agree (checked against the asm); retail keeps the
// read pointer in s1 (our copy of `p` lands in t1), allocates the player pointer and the slot address first (s1 = player,
// s0 = slot) and gets the sale's final `slt`/`movz` clamp in another order.
// The messages of the shop: 0 a purchase (who, the item), 1 a sale (who, the grid slot and page of the item): the
// player is paid the item's value for its quantity (twenty times for arrows and spears, at least 1) and the slot is emptied.
void shopMsgCallback(unsigned char *p, int len)
{
    switch (MSG_READ(signed char)) {
    case 0: {
        int who = MSG_READ(signed char);
        MSG_READ(short);
        item::description *d = MSG_READ(item::description *);
        playerLogInventory(who);
        shopBuy(who, d);
        break;
    }
    case 1: {
        int who = MSG_READ(signed char);
        int a = MSG_READ(short);
        int index = MSG_READ(int);
        int b = MSG_READ(short);
        int page = MSG_READ(signed char);
        int c = MSG_READ(signed char);
        int d = MSG_READ(signed char);
        playerLogInventory(who);
        PlayerGold *g = &player[who];
        item::description *item = (item::description *)&g->pages[page].slots[index];
        float value = (float)item::getValue(item);
        if (item->entry->armorKind == 8 || strstr(item->entry->name, D_00484928))
            value *= 20.0f;
        int pay = (int)(value / (float)item->quantity * D_004805A0);
        g->gold += pay > 0 ? pay : 1;
        inventoryGridDropItem(who, index, page, a, b, c, d);
        break;
    }
    }
}
#endif

extern int fullCount;
extern float maxDistance;
extern GameObject *itemToDestroy;

// (type_info::operator== returns bool and operator!= is inline, `!(*this == other)`: that is where the `xori v0,v0,1` before
// the branch comes from.)
// For every item lying about that is not marked: remembers the one farthest from the first player that is there (the second
// player when there is no first), to be destroyed when there are too many.
void countItems(GameObject *o)
{
    if (typeid(*o) != typeid(ItemProp))
        return;
    if (((ItemProp *)o)->contents.flags & 0x8000000000LL)
        return;
    fullCount++;
    Creature *c = player[0].creature;
    if (!c) {
        c = player[1].creature;
        if (!c)
            return;
    }
    Point3 *a = &c->pos;
    Point3 *b = &o->pos;
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;
    float d = sqrtf(dx * dx + dy * dy + dz * dz);
    if (maxDistance < d) {
        maxDistance = d;
        itemToDestroy = o;
    }
}

extern int padAcceptButton;
extern int sellMode[4];
extern char helpMessageOn;
extern const char D_00484930[];         // "fx.lmp"
extern const char D_00466C48[];         // "game_butn_tab.anm"
extern const char D_00466C60[];         // "menu_shop_tab.anm"
extern int shopRunning;
int soundPlaySequence(struct AnimationHeader *h, GameObject *at, float volume);

extern const char D_00466C30[];         // "game_butn_browse.anm"
int getMoveDir(int p, int rows, int cols, screenStruct *s);
float evalHermite(float t, float p0, float p1, float m0, float m1);

#ifdef NONMATCHING
// Draft, 183/231 aligned, 0x398 vs 0x39c: retail computes `f18 * cellW` (and the row's `f1C * cellH`) twice, in two separate
// `mult`s with the same operands (ours shares one), keeps p in s2 and the cell height in s1 (ours the other way round), and
// loads f18 before the 1/100 constant where ours loads f14 first.
// Moves the cursor of a screen's grid with the pad: the direction of the stick or d-pad (getMoveDir; 4 and 2 are down
// and up, -1 and 1 left and right), limited to the `rows` by `cols` of the grid, then eased over frames (f3C steps by 1/11
// through evalHermite) from the cell it is in (f18 column, f1C row) to the next one; the pixel position (f24, f20) follows with
// cells `cellW` by `cellH` pixels, and the cell is changed once it has been crossed (with a sound when `sound` is set; when it is
// not, the pad's confirm and cancel buttons are cleared first).
void updateCursor(int p, int rows, int cols, int cellH, int cellW, screenStruct *s, int sound)
{
    if (multiHelpMessageOn[p] || sellMode[p] || helpMessageOn)
        return;
    if (!sound) {
        netLocalPad[p].buttons &= 0xFFDFFFFF;
        netLocalPad[p].buttons &= 0xFFEFFFFF;
        netLocalPad[p].buttons &= 0xFF7FFFFF;
        netLocalPad[p].buttons &= 0xFFBFFFFF;
    }
    s->f14 = getMoveDir(p, rows, cols, s);
    if (rows > 0) {
        int dir = s->f14;
        if (dir == -1) {
            if (s->f18 < 0)
                s->f14 = 0;
        } else if (dir == 1) {
            if (cols - 1 < s->f18)
                s->f14 = 0;
        } else if (dir == 4) {
            if (rows < s->f1C + 1)
                s->f14 = 0;
        } else if (dir == 2) {
            if (s->f1C - 1 < 0)
                s->f14 = 0;
        }
    }
    if (s->f14 == -1 || s->f14 == 1) {
        s->f3C += 0.09090909f;
        float h = evalHermite(s->f3C, 0.0f, 1.0f, 0.0f, 0.0f);
        int x = s->f18 * cellW + (int)((h + 0.01f) * (float)cellW * (float)s->f14);
        s->f24 = x;
        if (x >= s->f18 * cellW + cellW || cellW * (s->f18 - 1) >= x) {
            int col = s->f18 + s->f14;
            if (sound) {
                if (netPlayerIsLocal(p))
                    soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484930, (char *)D_00466C30), 0, 1.0f);
                col = s->f18 + s->f14;
            }
            s->f14 = 0;
            s->f3C = 0.0f;
            s->f18 = col;
            s->f24 = col * cellW;
        }
    } else if (cellH > 0 && (s->f14 == 4 || s->f14 == 2)) {
        s->f3C += 0.09090909f;
        float h = evalHermite(s->f3C, 0.0f, 1.0f, 0.0f, 0.0f);
        int y = s->f1C * cellH + (int)((h + 0.01f) * (float)cellH * (float)(s->f14 - 3));
        s->f20 = y;
        if (y >= s->f1C * cellH + cellH || cellH * (s->f1C - 1) >= y) {
            int row = s->f1C + s->f14;
            if (sound) {
                if (netPlayerIsLocal(p))
                    soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484930, (char *)D_00466C30), 0, 1.0f);
                row = s->f1C + s->f14;
            }
            s->f14 = 0;
            row -= 3;
            s->f3C = 0.0f;
            s->f1C = row;
            s->f20 = row * cellH;
        }
    }
}
#endif

#ifdef NONMATCHING
// Draft, 143/152 aligned, same size: the pad reads are read twice like retail's (a combined mask folds them), the `pad` repeat
// store takes another base register here, and in the shared left/right tail the scheduler moves `s->f20 = 0` ahead of the
// others (retail keeps it in the delay slot of netPlayerIsLocal's call, with f30, f50, f18, f1C, f24, f28 before it in source order).
// Reads the pad for the shop's task bar (the tabs of the menu): the accept button picks the tab the mouse is over,
// left/right moves one tab (3 in the shop, 6 otherwise); a change clears the cursor and scroll state of the screen and of the
// stats screen and plays the tab sound for a local player.
void updateTaskBar(int p, screenStruct *s)
{
    if (multiHelpMessageOn[p] || sellMode[p] || helpMessageOn)
        return;
    int tabs = 6;
    if (shopRunning)
        tabs = 3;
    int hot = shopMouseOnHotSpot(s);
    if (netLocalPad[p].pressed & padAcceptButton) {
        if (hot >= 0) {
            ((struct pad *)&pad)[p].repeat = 0;     // netlobby.h declares the four pads as one PadInfo
            netLocalPad[p].repeat = 0;
            s->f50 = hot;
            s->f18 = 0;
            s->f1C = 0;
            s->f24 = 0;
            s->f28 = 0;
            s->f20 = 0;
            if (netPlayerIsLocal(p))
                soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484930, (char *)D_00466C48), 0, 1.0f);
            statsScreen[p].f24 = 0;
            statsScreen[p].f28 = 0;
            statsScreen[p].f18 = 0;
            s->f14 = 0;
            return;
        }
    }
    int next;
    if ((netLocalPad[p].repeat & 8) || (netLocalPad[p].repeat & 2)) {
        int cur = s->f50;
        s->f14 = 0;
        if (cur > tabs - 2)
            return;
        next = cur + 1;
    } else if ((netLocalPad[p].repeat & 4) || (netLocalPad[p].repeat & 1)) {
        int cur = s->f50;
        s->f14 = 0;
        if (cur <= 0)
            return;
        next = cur - 1;
    } else {
        return;
    }
    s->f30 = 0;
    s->f50 = next;
    s->f18 = 0;
    s->f1C = 0;
    s->f24 = 0;
    s->f28 = 0;
    s->f20 = 0;
    if (netPlayerIsLocal(p))
        soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484930, (char *)D_00466C60), 0, 1.0f);
    statsScreen[p].f24 = 0;
    statsScreen[p].f28 = 0;
    statsScreen[p].f18 = 0;
}
#endif

extern InventoryState shop[];           // each player's shop screen
extern int shopActiveFrame;
void displayGold(playerStruct *p, screenStruct *s);
void mainMenu(int p, int who);
void doHelpfulMessage(int p, int who, screenStruct *s, int a, int b, item::description *d);
void shopDrawTaskBar(screenStruct *s);

// Draws one player's shop screen: the gold and the weight (not on the menus), then what the screen being shown has (the shop's
// items, the player's own, or the menu with its task bar), and the help message.
void shopDraw(int p)
{
    shopActiveFrame = frameNm;
    screenStruct *s = (screenStruct *)&shop[p];
    int who = s->f34;
    if (s->f4C != 2 && shop[p].f4C != 3) {
        playerStruct *pl = (playerStruct *)&player[who];
        displayGold(pl, s);
        displayWeight(pl, s);
    }
    switch (shop[p].f4C) {
    case 3:
        mainMenu(p, who);
        doHelpfulMessage(p, who, s, -2, 0, 0);
        shopDrawTaskBar(s);
        break;
    case 0:
        displayItems(p, who, s, 0);
        doHelpfulMessage(p, who, s, 0, 0, 0);
        break;
    case 1:
        displayItems(p, who, (screenStruct *)&inventory[p], 1);
        doHelpfulMessage(p, who, (screenStruct *)&inventory[p], 1, 0, 0);
        break;
    }
}

extern _texture *marble;
extern _texture *bevel;
extern int shopIntro;
extern int startFrame;
extern const char D_00466C00[];         // "inventry.lmp"
extern const char D_00466C10[];         // "shop.lmp"
extern const char D_00466C20[];         // "front.tex"
void shopRun(int p);
void shopUnpackToGrid(int p, int a, int b);
void inventoryDrawPlayerColor(int p, int side, int c);
void textureDrawSuperColor(_texture *t, int x, int y, int a, unsigned int color, int x1, int y1, int x2, int y2, char flipU,
                           char flipV);

// Draft, 217/219 aligned, same size: only the first dead-player test differs, where ours multiplies the player index by 0x5DB0
// with `mult` + `mflo` and retail with the three-operand `mult v0,a0,v0` (the second, identical test matches).
// The shop's task, every frame: loads the inventory resources first, then runs and draws the screens of one or two
// players on the marble backdrop, closes the screen of a dead player, ends the intro, and draws the front frame.
void shopFrame(void)
{
    if (!lumpQuery((char *)D_00466C00)) {
        inventoryLoad();
        if (lumpQuery((char *)D_00466C00))
            shopUnpackToGrid(0, 0, 1);
        return;
    }
    if (nmPlayers == 1 || netNetworkMode) {
        shopRun(0);
        if (lumpQuery((char *)D_00466C00)) {
            for (int i = 0; i < 2; i++)
                textureDrawColor(marble, 0, i * marble->height + 0x6F, 0, 0x80808080);
        }
    } else if (nmPlayers >= 2 && netNetworkMode == 0) {
        shopRun(1);
        shopRun(0);
        if (shop[0].f34 >= 0 && player[shop[0].f34].hp <= 0.0f)
            shop[shop[0].f34].f4C = 2;
        if (shop[1].f34 >= 0 && player[shop[1].f34].hp <= 0.0f)
            shop[shop[1].f34].f4C = 2;
        if (lumpQuery((char *)D_00466C00)) {
            for (int i = 0; i < 2; i++)
                textureDrawColor(marble, 0, i * marble->height + 0x6F, 0, 0x80808080);
            if (shop[1].f4C == 2) {
                inventoryDrawPlayerColor(shop[0].f34, 0, 1);
            } else {
                inventoryDrawPlayerColor(shop[0].f34, 0, 1);
                inventoryDrawPlayerColor(shop[1].f34, 1, 1);
                for (int i = 0; i < 2; i++)
                    textureDrawColor(marble, 0x140, i * marble->height + 0x6F, 0, 0x80808080);
                textureDrawColor(bevel, 0x13A, 0, 1, 0x80808080);
            }
        }
    }
    shopIntro = drawFrameNm - startFrame == 0x14 ? 0 : shopIntro;
    if (nmPlayers == 1 || shop[1].f4C == 2) {
        textureDrawColor((_texture *)lumpFindResource((char *)D_00466C10, (char *)D_00466C20), 0x140, 0, 1, 0x80808080);
    } else if (shop[0].f4C == 2) {
        textureDrawSuperColor((_texture *)lumpFindResource((char *)D_00466C10, (char *)D_00466C20), 0, 0, 1, 0x80808080, 0, 0,
                              0x280, 0x1C0, 1, 0);
    }
}

extern "C" float expf(float x);
extern const float D_004805F4;          // the glow's falloff
void textureDrawColorSpecialHalo(_texture *tex, int x, int y, int z, unsigned int color, int a, int b, int c, int w, int h);

// Draws the halo of a picked up item over its bitmap: a 10 by 10 field of halo sprites around (x, y), the alpha of each falling
// off with its distance from the middle.
void shopDrawItemBitmapGlow(_texture *tex, int x, int y)
{
    for (int dy = -5; dy < 5; dy++) {
        for (int dx = -5; dx < 5; dx++) {
            int d = (int)sqrtf((float)(dy * dy + dx * dx));
            int alpha = (int)(expf((float)(-d * d) * D_004805F4) * 13.723);
            if (alpha > 255)
                alpha = 255;
            if (alpha < 0)
                alpha = 0;
            textureDrawColorSpecialHalo(tex, x + dx, y + dy, 5, (alpha << 8) | 0x80000000, 0x32, 0, 0x66, 0x280, 0x258);
        }
    }
}

extern const char D_00484958[];         // "arrows"
extern const char D_00466E10[];         // "healingpotion"
void objectAddToRunList(GameObject *o);
void shopRestock(void);

// The shop's keeper object: runs every frame, stocks the first list with arrows and the third with a healing potion, then
// restocks.
ShopDaemon::ShopDaemon(Point3 pos) : GameObject(pos, 0, 0)
{
    flags |= 0xB;
    lastRestock = frameNm;
    objectAddToRunList(this);
    item::list *list = shopList;
    item::create((char *)D_00484958, (item::description *)list->items, -1, 0);
    list->count = 1;
    list += 2;
    item::create((char *)D_00466E10, (item::description *)list->items, -1, 0);
    list->count = 1;
    shopRestock();
}

// Restocks the shop every 0x79 frames.
void ShopDaemon::msg_run()
{
    if (drawFrameNm - lastRestock >= 0x79) {
        lastRestock = drawFrameNm;
        shopRestock();
    }
}

// Stocks the three item lists with five random items of each of three price levels (half the first player's gold, all of it, and
// twice that); the first and the third list keep one entry from the start.
void shopRestock(void)
{
    int gold = player[0].gold;
    item::list *list = &shopList[0];
    list->count = 1;
    for (int i = 0; i < 5; i++)
        item::createUniqueRandom(list, gold / 2, i, 0);
    for (int i = 0; i < 5; i++)
        item::createUniqueRandom(list, gold, i, 0);
    for (int i = 0; i < 5; i++)
        item::createUniqueRandom(list, gold * 2, i, 0);
    list = &shopList[1];
    list->count = 0;
    for (int i = 0; i < 5; i++)
        item::createUniqueRandom(list, gold / 2, i, 1);
    for (int i = 0; i < 5; i++)
        item::createUniqueRandom(list, gold, i, 1);
    for (int i = 0; i < 5; i++)
        item::createUniqueRandom(list, gold * 2, i, 1);
    list = &shopList[2];
    list->count = 1;
    for (int i = 0; i < 5; i++)
        item::createUniqueRandom(list, gold / 2, i, 2);
    for (int i = 0; i < 5; i++)
        item::createUniqueRandom(list, gold, i, 2);
    for (int i = 0; i < 5; i++)
        item::createUniqueRandom(list, gold * 2, i, 2);
}

extern _texture *taskBar[];             // the task bar's tabs: the 6 pictures, then their 6 glowing ones
extern _texture *invHeader;
extern const char D_00466C10[];         // "shop.lmp"
extern char *const D_004678D8[6];       // "tabweapons.tex" ... "tabmagicglow.tex"
extern const int D_004678F0[3];         // 0x61, 0x8E, 0xBC: the x of the shop's three tabs
extern const int D_00467900[6];         // 0x1B, 0x48, 0x76, 0xA5, 0xD3, 0x100: the x of the six tabs
float isin(int a);
struct TabNames {
    char *name[6];
};
struct Tab3 {
    int x[3];
};
struct Tab6 {
    int x[6];
};

// The tables are retail's data copied as one block each (the original wrote them as local arrays initialised from constants,
// which retail copies with ldl/ldr from rodata; compiling them here would add a second copy of the data).
// The task bar of the shop screens: the tab of the screen being shown, drawn over its glowing twin whose alpha pulses with the
// frame, over the header.
void shopDrawTaskBar(screenStruct *s)
{
    if (shopRunning) {
        TabNames names = *(TabNames *)D_004678D8;
        Tab3 xs = *(Tab3 *)D_004678F0;
        _texture *glow = (_texture *)lumpFindResource((char *)D_00466C10, names.name[s->f50 + 3]);
        int alpha = (int)(isin(drawFrameNm << 10) * 32.0f + 132.0f);
        textureDrawColor(glow, s->f00 + xs.x[s->f50], 0x3B, 0, (alpha << 24) | 0x808080);
        textureDrawColor((_texture *)lumpFindResource((char *)D_00466C10, names.name[s->f50]), s->f00, 0x30, 0, 0x80808080);
        textureDrawColor(invHeader, s->f00, 0, 0, 0x80808080);
    } else {
        Tab6 xs = *(Tab6 *)D_00467900;
        int alpha = (int)(isin(drawFrameNm << 10) * 32.0f + 132.0f);
        textureDrawColor(taskBar[s->f50 + 6], s->f00 + xs.x[s->f50], 0x3B, 0, (alpha << 24) | 0x808080);
        textureDrawColor(taskBar[s->f50], s->f00, 0x30, 0, 0x80808080);
    }
}

int inventoryPadFindButton(int buttons);
void msgHudSetPlayerBusy(char player, char busy);
int netGetLocalPlayerNm(int i);
void textureDrawBorder(int x, int y, int w, int h, int color, unsigned int flags, char *unused, int a, int b);
extern const char D_00466CC8[];         // "PressEnterShop"
void shopKick(void);
void doHelpfulMessage(int p, int who, screenStruct *s, int a, int b, item::description *d);
void mainMenu(int p, int who);

extern int padBackButton;
extern _texture *rcursor, *lcursor;
extern const char D_00466C78[];         // "buttontop.tex"
extern const char D_00466C88[];         // "buttonbottom.tex"
extern const char D_00466CA0[];         // "menu_shop_back.anm"
extern const char D_00466CB8[];         // "buysell.tex"
extern const char D_00484938[];         // "Buy"
extern const char D_00484940[];         // "Sell"
extern "C" double sin(double x);
void resetMenu(screenStruct *s);

#ifdef NONMATCHING
// Draft, 261/324 aligned, 0x50c vs 0x510: retail keeps `mid` in s6 and the "shop.lmp" address in s3 over the whole function
// (frame 0x50, ours 0x40 with other registers); the text and the sin arithmetic (double helpers) agree.
// The shop's Buy/Sell menu of one player: the task bar, the cursor, the button picture (top or bottom lit by the choice,
// f18), "Buy" and "Sell" (the chosen one in the highlight colour; accept on it opens the shop's items screen (0) or the
// player's own (1)), back (play the sound and leave: f4C = 2), and the two cursors that swing around the button.
void mainMenu(int p, int who)
{
    screenStruct *s = (screenStruct *)&shop[p];
    shopDrawTaskBar(s);
    updateCursor(who, 0, 2, 0, 0x27, s, 1);
    *(int *)((char *)s + 0x54) = s->f18;       // the choice, for the screens that follow (InventoryState has it as padding)
    if (s->f18 == 0)
        textureDrawColor((_texture *)lumpFindResource((char *)D_00466C10, (char *)D_00466C78), s->f00 + 0x42, 0xD2, 0, 0x80808080);
    else
        textureDrawColor((_texture *)lumpFindResource((char *)D_00466C10, (char *)D_00466C88), s->f00 + 0x42, 0xF8, 0, 0x80808080);
    int mid = s->f00 + s->f08 / 2;
    fontStart(defaultFont, 0, 0x80323C3C, -1);
    if (s->f18 == 0) {
        fontColor(0x8049616A, -1, 0);
        fontPrintCenteredu(mid, 0xCB, textGetString((char *)D_00484938), 1000000);
        if ((netLocalPad[who].pressed & padAcceptButton) && s->f3C == 0.0f) {
            resetMenu(s);
            s->f4C = 0;
        }
    } else {
        fontColor(0x80323C3C, -1, 0);
        fontPrintCenteredu(mid, 0xCB, textGetString((char *)D_00484938), 1000000);
    }
    if (s->f18 == 1) {
        fontColor(0x8049616A, -1, 0);
        fontPrintCenteredu(mid, 0xF3, textGetString((char *)D_00484940), 1000000);
        if ((netLocalPad[who].pressed & padAcceptButton) && s->f3C == 0.0f) {
            inventoryUnpack(who, p, false);
            resetMenu(s);
            s->f4C = 1;
        }
    } else {
        fontColor(0x80323C3C, -1, 0);
        fontPrintCenteredu(mid, 0xF3, textGetString((char *)D_00484940), 1000000);
    }
    if (!shopDisableMouse[p] && !hideAbilityAdjustMouse[p] && (netLocalPad[who].pressed & padBackButton)) {
        if (netPlayerIsLocal(who))
            soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484930, (char *)D_00466CA0), 0, 1.0f);
        s->f4C = 2;
    }
    fontEnd();
    if (s->f4C == 3) {
        textureDrawColor((_texture *)lumpFindResource((char *)D_00466C10, (char *)D_00466CB8), s->f00 + 0x3C, 0xAE, 0, 0x80808080);
        int gap = 0;
        int swing = 0;
        if (language == 3) {
            gap = 6;
            swing = -5;
        } else if (language == 4) {
            gap = 5;
            swing = -3;
        } else if (language == 1) {
            gap = 9;
            swing = -3;
        }
        float rate = 0.1f;
        int left = mid - gap - rcursor->width;
        double amp = (double)(swing + 10);
        double phase = (double)who * 1.5;
        textureDrawColor(rcursor, left - (int)(amp * sin(phase + (double)((float)drawFrameNm * rate))) - 0x26, s->f24 + 0xCE, 1,
                         0x80808080);
        _texture *lc = lcursor;
        textureDrawColor(lc, mid + (int)(amp * sin(phase + (double)((float)drawFrameNm * rate))) + gap + 0x2C, s->f24 + 0xCE, 1,
                         0x80808080);
    }
}
#endif

extern char helpfulMessageShown[4];     // the player's help bar has been drawn once
extern int drewHelpfulMessageHelpBar;
extern int infoButtonFontChar, equipButtonFontChar, dropButtonFontChar;
extern const char D_00467740[];         // "OtherEnter"
extern const char D_00467750[];         // "Player1Enter"
extern const char D_00467760[];         // "Player2Enter"
extern const char D_00467770[];         // "AcceptExit"
extern const char D_00467780[];         // "ChooseBack"
extern const char D_00467790[];         // "SelectChooseDone"
extern const char D_004677A8[];         // "SpellBookChooseDone"
extern const char D_004677C0[];         // "ChooseDone"
extern const char D_004677D0[];         // "SellBack"
extern const char D_004677E0[];         // "UnequipDropBack"
extern const char D_004677F0[];         // "DropBack"
extern const char D_00467800[];         // "EquipDropBack"
extern const char D_00467810[];         // "CombineWith"
extern const char D_004849E0[];         // "Back"
extern const char D_004849E8[];         // "BuyBack"
void textureSmoothBorder(int x, int y, int w, int h, int a, unsigned int color, int b, int c, int d);
int itemEquipped(int p, item::description *d);

#ifdef NONMATCHING
// Draft, 201/461 aligned, 0x6ec vs 0x74c: the frame is retail's (a 0x200-byte text buffer). Retail builds each case's
// usprintf call separately (the floats set up per case, no shared tail) where ours shares one call. `helpfulMessageShown` is
// the byte array at gp-0x2FD0 (no name known).
// The help bar at the bottom of a player's shop screen: first the "press accept to enter the shop" hint when `showHint`,
// then the line that tells the buttons of the screen being shown (`mode`: -2 the menu, -1 leaving, 0 buying, 1 selling,
// 2 the player's items, 3 combining; the stats pages have their own), written with usprintf from the button characters, over
// a smooth border. Not drawn for a dead player, in the demo of a player that is not there, or once for a creature that is busy (flag 8).
void doHelpfulMessage(int p, int who, screenStruct *s, int mode, int showHint, item::description *item)
{
    unsigned short text[0x100];
    int draw = 1;
    if (s->f58 == 0) {
        if ((unsigned)mode >= 2)
            mode = mode != -2 ? 2 : mode;
    }
    int off = 0;
    if (localNmPlayersAlive >= 2)
        off = p != 0 ? 0xA0 : -0xA0;
    if (showHint) {
        const char *key;
        if (localNmPlayersAlive >= 3)
            key = D_00467740;
        else if (p == 0)
            key = D_00467750;
        else
            key = D_00467760;
        usprintf(text, textGetString((char *)key), (float)padAcceptButtonFontChar, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        fontStart(mediumFont, 7, 0x80464646, -1);
        if (localNmPlayersAlive >= 2 && language != 0 && mode == 2 && s->f50 < 3) {
            fontPrintWrapCenteredu(off + 0x140, 0x17E, text, 0x140, -100, 0x244, 0x1F);
        } else {
            for (unsigned short *c = text; *c; c++) {
                if (*c == 0xA)
                    *c = 0x20;
            }
            fontPrintWrapCenteredu(off + 0x140, 0x19C, text, 0x280, -100, 0x244, 0x15);
        }
        fontEnd();
        int w = fontStringSizeu(mediumFont, text, 1000000);
        textureSmoothBorder(off - w / 2 + 0x132, 0x19A, w + 0x1E, 0x1F, 6, 0x40808080, 0, 0, 0);
    }
    PlayerGold *g = &player[who];
    if (g->creature) {
        int drew = drewHelpfulMessageHelpBar;
        if (helpfulMessageShown[p]) {
            if (who >= 0 && who < nmPlayers && !(g->creature->flags & 8)) {
                fontStart(mediumFont, 7, 0x80464646, -1);
                if (mode != -1) {
                    int tab = s->f50;
                    const char *key = 0;
                    float a = 0.0f, b = 0.0f, c = 0.0f, d = 0.0f, e = 0.0f, f = 0.0f;
                    if ((unsigned)(tab - 3) < 2) {
                        key = D_004849E0;
                        a = (float)padBackButtonFontChar;
                    } else if (tab == 5) {
                        if (g->f0F2 != 0) {
                            if (s->f30 == 0) {
                                key = D_004677A8;
                                a = (float)infoButtonFontChar;
                                b = (float)padAcceptButtonFontChar;
                                c = (float)padBackButtonFontChar;
                            } else {
                                key = D_00467790;
                                a = 127.0f;
                                b = 128.0f;
                                c = 129.0f;
                                d = 130.0f;
                                e = (float)padAcceptButtonFontChar;
                                f = (float)padBackButtonFontChar;
                            }
                        } else {
                            key = D_00467780;
                            a = (float)padAcceptButtonFontChar;
                            b = (float)padBackButtonFontChar;
                        }
                    } else {
                        switch (mode) {
                        case -2:
                            key = D_004677C0;
                            a = (float)padAcceptButtonFontChar;
                            b = (float)padBackButtonFontChar;
                            break;
                        case 0:
                            key = D_004849E8;
                            a = (float)infoButtonFontChar;
                            b = (float)padBackButtonFontChar;
                            break;
                        case 1:
                            key = D_004677D0;
                            a = (float)infoButtonFontChar;
                            b = (float)padBackButtonFontChar;
                            break;
                        case 2: {
                            item::description *slots = (item::description *)g->pages[tab].slots;
                            if (item) {
                                item::description *d2 = &slots[item->pad22];
                                if (itemEquipped(who, d2)) {
                                    key = D_004677E0;
                                    a = (float)equipButtonFontChar;
                                    b = (float)dropButtonFontChar;
                                    c = (float)padBackButtonFontChar;
                                } else if (!(d2->entry->flags2 & (1LL << 41))) {
                                    key = D_00467800;
                                    a = (float)equipButtonFontChar;
                                    b = (float)dropButtonFontChar;
                                    c = (float)padBackButtonFontChar;
                                } else {
                                    key = D_004677F0;
                                    a = (float)dropButtonFontChar;
                                    b = (float)padBackButtonFontChar;
                                }
                            } else {
                                key = D_004849E0;
                                a = (float)padBackButtonFontChar;
                            }
                            break;
                        }
                        case 3:
                            if (!item)
                                draw = 0;
                            else if (s->f58 != 0) {
                                key = D_00467810;
                                a = (float)equipButtonFontChar;
                                b = (float)padBackButtonFontChar;
                            }
                            break;
                        }
                    }
                    if (key)
                        usprintf(text, textGetString((char *)key), a, b, c, d, e, f, 0.0f, 0.0f);
                } else {
                    usprintf(text, textGetString((char *)D_00467770), (float)padAcceptButtonFontChar,
                             (float)padBackButtonFontChar, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
                }
                if (draw) {
                    if (localNmPlayersAlive >= 2 && language != 0 && mode == 2 && s->f50 < 3) {
                        fontPrintWrapCenteredu(off + 0x140, 0x17E, text, 0x140, -100, 0x244, 0x1F);
                    } else {
                        for (unsigned short *c = text; *c; c++) {
                            if (*c == 0xA)
                                *c = 0x20;
                        }
                        fontPrintWrapCenteredu(off + 0x140, 0x19C, text, 0x280, -100, 0x244, 0x15);
                    }
                }
                fontEnd();
            }
        }
        drewHelpfulMessageHelpBar = drew < drawFrameNm ? 0 : drew;
        if (helpfulMessageShown[p] && draw) {
            int w = fontStringSizeu(mediumFont, text, 1000000);
            textureSmoothBorder(off - w / 2 + 0x132, 0x19A, w + 0x1E, 0x1F, 6, 0x40808080, 0, 0, 0);
            drewHelpfulMessageHelpBar = drawFrameNm;
        }
        helpfulMessageShown[p] = 1;
    }
}
#endif

#ifdef NONMATCHING
// Draft, 261/264 aligned (251 identical), same size: the store order of the move to another player's screen is the one a
// permuter run found (f40 and f3C are both `swc1` of one `mtc1 zero`, which a named float gives and two plain `= 0.0f` do not).
// What is left: the epilogue of the `case 3: return` is placed before the displayItems tail in retail (`ld s0` / `b`), the
// delay slots of the two displayItems/doHelpfulMessage calls differ, and the alive-player test multiplies the player index
// with `mult` + `mflo` where retail has the three-operand `mult`.
// Runs one player's shop screen, as shopDraw draws it. While both players are on the menu (or alone) the shop is closed
// by the accept button; a player on the menu who presses accept on a button of another player's screen moves to that player's
// screen (shopUnpackToGrid); otherwise the choice is cleared, and when the other player is alive a hint tells to press accept.
void shopRun(int p)
{
    int i;
    shopActiveFrame = frameNm;
    screenStruct *s = (screenStruct *)&shop[p];
    int who = s->f34;
    if (s->f4C != 2) {
        playerStruct *pl = (playerStruct *)&player[who];
        displayGold(pl, s);
        displayWeight(pl, s);
    }
    switch (shop[p].f4C) {
    case 3:
        doHelpfulMessage(p, who, s, -2, 0, 0);
        mainMenu(p, who);
        return;
    case 0:
        displayItems(p, who, s, 0);
        doHelpfulMessage(p, who, s, 0, 0, 0);
        break;
    case 1:
        displayItems(p, who, (screenStruct *)&inventory[p], 1);
        doHelpfulMessage(p, who, (screenStruct *)&inventory[p], 1, 0, 0);
        break;
    case 2: {
        int button = inventoryPadFindButton(padAcceptButton);
        if ((shop[0].f4C == 2 && shop[1].f4C == 2) || nmPlayers == 1) {
            msgHudSetPlayerBusy(netGetLocalPlayerNm(0), 0);
            shopKick();
        } else if (button != -1 && button != shop[p ^ 1].f34) {
            if (shop[0].f34 != button && shop[1].f34 != button && button >= 0 && shop[p].f34 != button) {
                s->f4C = 3;
                float still = 0.0f;
                s->f28 = 0;
                s->f18 = 0;
                s->f1C = 0;
                s->f3C = still;
                s->f14 = 0;
                s->f34 = button;
                s->f40 = still;
                s->f24 = 0;
                shopUnpackToGrid(button, p, 1);
            }
        } else {
            shop[p].f34 = -1;
            int alive = 0;
            for (i = 0; i < nmPlayers; i++) {
                int other = shop[p ^ 1].f34;
                if (other >= 0 && player[other].hp > 0.0f) {
                    if (i != other && localNmPlayersAlive >= 2)
                        alive = 1;
                }
            }
            if (alive) {
                int x = s->f00;
                int mid = x + s->f08 / 2;
                int y = (int)((float)s->f0C * 0.75f);
                unsigned short text[0x80];
                textureDrawBorder(x + 0x1E, y + 0x19, 0x10E, 0x33, 4, 0x80616369, 0, 0, 0);
                fontStart(defaultFont, 5, 0x80323C3C, -1);
                usprintf(text, textGetString((char *)D_00466CC8), 0, 0, 0, 0, 0, 0, 0, 0);
                fontPrintCenteredu(mid, y + 0x23, text, 250);
                fontEnd();
            }
        }
        break;
    }
    }
}
#endif

#ifdef NONMATCHING
// Draft, 30/207 aligned (0x324 vs 0x354): the flow is retail's (the clear loop, the search with its `col + cols < 10` and
// `row + rows < 76` limits, the block copy), the register use and the frame (0x80, with p * 0x5DB0, screen * 0x23988 and the
// shop flag spilled) are not.
// Lays the items of a player's inventory pages (or of the shop's lists) out on the screen's grid: the grid is emptied,
// then each item, in order, goes to the first place (rows from the top, then columns) where a block of its picture's size
// (32 by 34 pixel cells, 9 columns by 75 rows) is free; every cell of the block gets a copy of the item and its index in the list.
void shopUnpackToGrid(int p, int screen, int fromShop)
{
    if (p < 0)
        return;
    PlayerGold *g = &player[p];
    for (int pg = 0; pg < 3; pg++) {
        item::description *items = (item::description *)g->pages[pg].slots;
        int count = g->pages[pg].used;
        item::description *grid = (item::description *)((char *)invGrid + screen * 0x23988 + pg * 0xBDD8);
        if (fromShop) {
            items = (item::description *)shopList[pg].items;
            count = shopList[pg].count;
            grid = (item::description *)((char *)shopGrid + screen * 0x23988 + pg * 0xBDD8);
        }
        for (int row = 0; row < 75; row++) {
            for (int col = 8; col >= 0; col--) {
                grid[col * 75 + row].pad22 = 0;
                grid[col * 75 + row].entry = 0;
            }
        }
        for (short i = 0; i < count; i++) {
            item::description *it = &items[i];
            int width, height;
            item::getPicSize(g->texIndex, it, &width, &height);
            it->pad22 = i;
            int cols = width / 32 + 1;
            int rows = (height - 6) / 34 + 1;
            for (int row = 0; row < 75; row++) {
                for (int col = 0; col < 9; col++) {
                    bool fits = true;
                    for (int r = 0; r < rows; r++) {
                        for (int c = 0; c < cols; c++) {
                            if (grid[(col + c) * 75 + row + r].entry)
                                fits = false;
                        }
                    }
                    if (col + cols >= 10 || row + rows >= 76)
                        fits = false;
                    if (!fits)
                        continue;
                    for (int r = 0; r < rows; r++) {
                        for (int c = 0; c < cols; c++) {
                            grid[(col + c) * 75 + row + r] = *it;
                            grid[(col + c) * 75 + row + r].pad22 = i;
                        }
                    }
                    goto placed;
                }
            }
        placed:;
        }
    }
}
#endif

#ifdef NONMATCHING
// Draft, 70/109 aligned, same size: retail keeps p * 0x5DB0 in $fp (ours spills it), indexes the pages from `player` with the
// whole 0x2558 in the displacement (ours folds the 0x148 into the base) and recomputes the row pointer from the row in the
// grid loop (ours strength-reduces it into a second counter: tried a typed [page][column][row] grid and `grid[col * 75 + row]`).
// Puts the items of a screen's grid (the shop's when `fromShop` is set, else the inventory's) back into the player's inventory
// pages (or the shop's lists): every slot is emptied first, then each item of the grid that differs from the one before it is added.
void shopPackToList(int screen, int fromShop)
{
    int p = shop[screen].f34;
    for (int i = 0; i < 64; i++) {
        for (int pg = 2; pg >= 0; pg--)
            ((item::description *)&player[p].pages[pg].slots[i])->entry = 0;
    }
    for (int pg = 0; pg < 3; pg++) {
        int *count = &player[p].pages[pg].used;
        item::description *grid = (item::description *)((char *)invGrid + screen * 0x23988 + pg * 0xBDD8);
        if (fromShop) {
            count = &shopList[pg].count;
            grid = (item::description *)((char *)shopGrid + screen * 0x23988 + pg * 0xBDD8);
        }
        *count = 0;
        for (int row = 0; row < 75; row++) {
            for (int col = 0; col < 9; col++) {
                item::description *d = &grid[col * 75 + row];
                if (d && d->entry && !(d - 1)->compareToItem(d))
                    addItemToInventory(p, d, 1);
            }
        }
    }
}
#endif

extern int itemInfoHeight[];            // per player: how many lines the info box of the picked item takes
extern _texture *tinyIcon[];            // the small icons; the 8th is the gold coin of the info box
extern const char D_00484948[];         // "%d"
extern const char D_004849F8[];         // "x %d"
void fontPrint(int x, int y, char *text, int color);
void fontScissor(int x1, int y1, int x2, int y2);
void displayItemStats(int p, int x, int y, item::description *d, int a, int b, int lines);

#ifdef NONMATCHING
// Draft, 285/359 aligned (0x5a4 vs 0x570; same frame, the stack layout and the float/constant code agree; commaString is inlined
// here as in retail, which also has its counting loop upward where ours is reversed): retail has c1 in $fp and c2 in s5 (ours
// s7/s8) and the `y` of the box in s6 (ours s5). Draws the info box of an item the cursor is on: the name (cut with "..." until it fits 0x11D pixels,
// printed wrapped in the quality's color), its value (what a sale pays when `sell` is set; with commas) beside the coin and the
// quantity when there are several, then the item's stats under it. `slide` moves the box in and out (the screen's f40 goes
// 0..1 while `s->f2C` is set); `y` below 0x106 puts it under the cursor.
void shopDrawInfoBox(int p, screenStruct *s, item::description *d, int sell, int c1, int c2, int unused, int y)
{
    char text[0x20];
    unsigned short name[0x100];
    unsigned short fit[0x100];
    int top, x;
    if (y < 0x106) {
        top = 0xE5;
        x = s->f00 + 0xA4;
    } else {
        top = 0x4E;
        x = s->f00 + 0xA3;
    }
    if (*(int *)((char *)s + 0x2C))         // a field of the screen without a name yet (header padding: naming it breaks shopRunMouseLogic)
        s->f40 += 0.09090909f;
    else
        s->f40 -= 0.09090909f;
    if (s->f40 < 0.0f)
        s->f40 = 0.0f;
    else if (s->f40 > 1.0f)
        s->f40 = 1.0f;
    top -= (int)((evalHermite(s->f40, 0.0f, 1.0f, 0.0f, 0.0f) + 0.01f) * 96.0f);
    if (!d->entry)
        return;
    ustrcpy(name, item::getName(d, 1));
    int len = ustrlen(name);
    for (;;) {
        ustrcpy(fit, name);
        if (fontStringSizeu(smallFont, fit, 1000000) < 0x11D)
            break;
        len--;
        name[len] = '.';
        name[len + 1] = '.';
        name[len + 2] = '.';
        name[len + 3] = 0;
    }
    unsigned short *full = item::getName(d, 1);
    fontStart(smallFont, 6, c1 | (c1 << 16) | (c1 << 8) | 0x80000000, -1);
    if (d->suffix != 0xFF)
        fontColor(0x805C2913, -1, 0);
    else if (d->flags & 0x2000000000LL)
        fontColor(0x80004444, -1, 0);
    int lines = fontPrintWrapCenteredu(x, top, full, 0xD8, -100, 0x244, 0x14) / 20;
    itemInfoHeight[p] += lines;
    top = top + lines * 22 - 22;
    fontEnd();
    fontStart(smallFont, 6, c1 | (c1 << 16) | (c1 << 8) | 0x80000000, -1);
    fontScissor(0, top, 0x280, 0x197);
    float value = (float)item::getValue(d);
    if (sell) {
        if (d->entry->armorKind != 8 && !strstr(d->entry->name, D_00484928))
            value /= (float)d->quantity;
        value *= 0.2f;
    }
    sprintf(text, D_00484948, (int)value);
    int dy = 0;
    if (d->entry->armorKind == 8)
        dy = -0x13;
    commaString(text);
    int ty = top + dy;
    if (d->entry->category != 2 && (d->flags & 0x100))
        fontPrint(x - 0x40, ty + 0x40, text, 100000);
    else
        fontPrint(x - 0x4A, ty + 0x2B, text, 100000);
    if (d->quantity >= 2) {
        sprintf(text, D_004849F8, d->quantity);
        fontPrintCentered(x, top + 0x14, text, 10000);
    }
    fontEnd();
    unsigned int color = c2 | (c2 << 16) | (c2 << 8) | 0x80000000;
    if (d->entry->category != 2 && (d->flags & 0x100))
        textureDrawSuperColor(tinyIcon[7], x - 0x55, ty + 0x44, 6, color, 0, 0x5C, 0x27F, 0x1BF, 0, 0);
    else
        textureDrawSuperColor(tinyIcon[7], x - 0x5F, ty + 0x2F, 6, color, 0, 0x5C, 0x27F, 0x1BF, 0, 0);
    displayItemStats(p, x, top + 0x17, d, c2, c1, lines);
}
#endif

extern const char D_00467830[];         // "inventrybox%d.tex"
extern const char D_00467848[];         // "inventryboxend.tex"
extern int iRandState;
extern int buySellVertSpacing;
extern int drewBitmap[4];               // per player: the mouse is over an item's bitmap this frame
extern "C" int sprintf(char *dst, const char *fmt, ...);
float isin(int angle);
int inventoryCheckWieldingStatus(int p, item::description *d);

#ifdef NONMATCHING
// Draft, 123/473 aligned (0x764 vs 0x688; retail keeps the box size in a stack struct and divides with the mult1/madd pipeline,
// and its compareToItem calls on the neighbours leave their results unused, as here). Draws the
// bitmap of one item of the grid at row `row`, column `col`: the backdrop strips every third column of the odd rows, a frame
// for the picked or worn item (green when it is worn, blue when it is wielded) and the item's picture, which glows while the
// mouse is over it. An item that continues the one before it in the grid (the same item) draws nothing of its own.
void shopDrawItemBitmap(int column, screenStruct *s, float y, item::description *d, int col, int row, int inv)
{
    int owner = s->f34;
    char *grid = (char *)(inv == 0 ? invGrid : shopGrid) + column * 0x23988 + s->f50 * 0xBDD8;
    item::description *base = inv == 0 ? (item::description *)&player[owner].pages[s->f50]
                                       : (item::description *)&shopList[s->f50];
    struct {
        int w;
        int h;
        int xoff;
        _texture *pic;
        int picW;
        int picH;
    } box = {0x20, 0x22, col << 5, 0, 0, 0};
    if (d->entry) {
        box.pic = (_texture *)item::getPic(player[owner].texIndex, d);
        box.picH = box.pic->height;
        box.picW = box.pic->width;
        box.w = (box.picW / 0x20 + 1) * 0x20;
        box.h = ((box.picH - 6) / box.h + 1) * box.h;
    }
    int x = s->f00 + box.xoff + 0xE;
    int top = (int)(y - 24.0f);
    int cell[4];
    cell[0] = x + 1;
    cell[1] = top;
    cell[2] = x + 0x21;
    cell[3] = top + 1;
    shopClipGridCoordinates(&cell[0], &cell[1], &cell[2], &cell[3]);
    item::description *at = (item::description *)(grid + col * 0x1518 + row * 72);
    at->compareToItem(at - 1);
    cell[0] = x + 0x20;
    cell[1] = top;
    cell[2] = x + 0x21;
    cell[3] = buySellVertSpacing + top;
    shopClipGridCoordinates(&cell[0], &cell[1], &cell[2], &cell[3]);
    at->compareToItem((item::description *)(grid + (col + 1) * 0x1518 + row * 72));
    cell[0] = x + 1;
    cell[1] = top;
    cell[2] = x + 0x21;
    cell[3] = top + 1;
    if (col % 3 == 0 && ((row - 1) & 1)) {
        char name[0x20];
        iRandState = (owner * 0x352927 + row * 0x3CC5B + col * 0x2EEC) * 0x19660D + 0x3C6EF35F;
        sprintf(name, D_00467830, (int)(iRandState >> 16) % 3 + 1);
        textureDrawSuperColor((_texture *)lumpFindResource((char *)D_00466C00, name), cell[0], cell[1], 0, 0x80808080, 0, 0x69,
                              0x280, 0x200, 0, 0);
        if (col == 6)
            textureDrawSuperColor((_texture *)lumpFindResource((char *)D_00466C00, (char *)D_00467848), cell[0] + 0x60, cell[1], 0,
                                  0x80808080, 0, 0x69, 0x280, 0x200, 0, 0);
    }
    if (!d->entry)
        return;
    int first = 1;
    if (row != 0)
        first = !at->compareToItem(d);
    if (col != 0 && at[-0x1518 / 0x48].compareToItem(d))
        first = 0;
    int glow = 0x80;
    bool over = false;
    int by = (int)(y - 31.0f);
    int picX = s->f00 + (box.w / 2 - box.picW / 2) + box.xoff + 0xF;
    int picY = (box.h - box.picH) / 2 + 6 + by;
    cell[3] = s->f00 + box.xoff + 0x11;
    cell[1] = s->f00 + box.w + box.xoff + 0xF;
    cell[2] = by + 9;
    cell[0] = by + 9 + box.h - 2;
    shopClipGridCoordinates(&cell[3], &cell[2], &cell[1], &cell[0]);
    if ((float)cell[3] <= s->f44 && s->f44 <= (float)(cell[1] + 2) && (float)(cell[2] - 4) <= s->f48 &&
        s->f48 <= (float)(cell[0] - 2)) {
        over = true;
        drewBitmap[owner] = 1;
        glow = (int)(isin(drawFrameNm << 10) * 32.0f + 140.0f);
    }
    item::description *slot = base + at->pad22;
    unsigned int tint = glow | (glow << 8) | (glow << 16) | 0x80000000;
    if (!itemEquipped(owner, slot)) {
        int wielded = inventoryCheckWieldingStatus(owner, d);
        if (!first)
            return;
        rectangleDraw(cell[3], cell[2], cell[1], cell[0], 1, wielded ? 0x20000080 : 0x20445558);
    } else {
        if (!first)
            return;
        rectangleDraw(cell[3], cell[2], cell[1], cell[0], 1, 0x20008000);
    }
    textureDrawSuperColor(box.pic, picX, picY, 5, tint, 0, 0x66, 0x280, 0x258, 0, 0);
    if (over)
        shopDrawItemBitmapGlow(box.pic, picX, picY);
}
#endif

extern const char D_00467918[];         // "mousecursor.tex"
extern const char D_00467928[];         // "mousecursor2.tex"
extern const char D_00467940[];         // "inventoryunderbar.tex"
extern const float D_004805CC;          // how much the fade under the grid grows per line
extern const float D_004805D0;          // the lowest line of the grid that is drawn
extern int localRandState;
void textureDrawFloat(_texture *t, float x, float y, int z, unsigned int color, float sx, float sy);
void runStats(int column, int page);
void shopDrawItemBitmap(int column, screenStruct *s, float y, item::description *d, int col, int row, int inv);

#ifdef NONMATCHING
// Draft, not compared closely. Draws one column of the shop (`inv` 0) or of the inventory screen (`inv` 1): the mouse cursor
// (with the picked item under it), then by the screen's page the stats or the grid of items, whose rows are drawn from
// the scroll position `f28` with a fade at the bottom; the item under the cursor gets its info box.
void shopInventoryGridDraw(int p, int inv, int column, screenStruct *s)
{
    if (p < 0)
        return;
    buySellVertSpacing = 0x22;
    localRandState = p * 0xE171F;
    for (int i = 0; i < 4; i++)
        itemInfoHeight[i] = 0;
    int visible = s->f24 - buySellVertSpacing * 2;
    hideAbilityAdjustMouse[column] = 0;
    if (visible < 0)
        visible = 0;
    if (player[p].abilityPoints != 0 && s->f50 == 5)
        hideAbilityAdjustMouse[column] = 1;
    if (multiHelpMessageOn[p])
        shopDisableMouse[column] = 1;
    if (!shopDisableMouse[column] && !(&shopMouseDecay.x)[column] && !hideAbilityAdjustMouse[column]) {
        if (s->f58 == 0) {
            textureDrawFloat((_texture *)lumpFindResource((char *)D_00466C00, (char *)D_00467918), s->f44, s->f48, 7,
                             0x80808080, 1.0f, 1.0f);
            textureDrawFloat((_texture *)lumpFindResource((char *)D_00466C00, (char *)D_00467918), s->f44, s->f48 + 3.0f, 7,
                             0x34000000, 1.0f, 1.0f);
        } else {
            textureDrawFloat((_texture *)lumpFindResource((char *)D_00466C00, (char *)D_00467928), s->f44, s->f48, 7,
                             0x80808080, 1.0f, 1.0f);
            textureDrawFloat((_texture *)lumpFindResource((char *)D_00466C00, (char *)D_00467928), s->f44, s->f48 + 3.0f, 7,
                             0x34000000, 1.0f, 1.0f);
            _texture *pic = (_texture *)item::getPic(player[p].texIndex, *(item::description **)((char *)s + 0x64));
            textureDrawColor(pic, (int)(s->f44 + 22.0f), (int)(s->f48 + 22.0f), 7, 0x80808080);
            textureDrawColor(pic, (int)(s->f44 + 22.0f), (int)(s->f48 + 25.0f), 7, 0x34000000);
        }
    }
    shopDisableMouse[column] = 0;
    if ((&shopMouseDecay.x)[column] > 0)
        (&shopMouseDecay.x)[column]--;
    if (s->f30 == 1)
        shopDisableMouse[column] = s->f30;
    switch (s->f50) {
    case 3:
        runStats(column, 0);
        break;
    case 4:
        runStats(column, 1);
        break;
    case 5:
        if (player[p].f0F2 == 0)
            runStats(column, 2);
        else
            runStats(column, 3);
        break;
    default: {
        int cx = (int)(s->f44 - (float)s->f00 - 17.0f);
        int hoverCol = cx < -4 ? -4 : cx / 32;
        int cy = (int)(s->f48 + (float)(-(rcursor->height / 2) - visible + 0x8C) + (float)s->f28 - 229.0f);
        int hoverRow = cy < 0 ? -1 : cy / 34;
        float fade = 0.0f;
        for (int y = 0x19D; y != 0x1DE; y++) {
            fade += D_004805CC;
            if (fade > 128.0f)
                fade = 128.0f;
            if (fade < 0.0f)
                fade = 0.0f;
            if (y >= 0x5D)
                rectangleDraw(s->f00 + 0xF, y, s->f00 + 0x131, y + 1, 4, (int)fade << 24);
        }
        textureDrawColor((_texture *)lumpFindResource((char *)D_00466C00, (char *)D_00467940), column * 0x140, 0x62, 5,
                         0x80808080);
        iRandState = p * 0x3184B3;
        for (int row = 0; row < 0x4B; row++) {
            for (int c = 0; c < 9; c++) {
                char *grid = (char *)(inv == 0 ? shopGrid : invGrid);
                item::description *d = (item::description *)(grid + s->f50 * 0xBDD8 + column * 0x23988 + row * 72 + c * 0x1518);
                float y = (float)(-(rcursor->height / 2) - visible + buySellVertSpacing * row + 0x8C) - (float)s->f28;
                if (y < D_004805D0 && y > -50.0f) {
                    if (hoverRow == row && hoverCol == c)
                        shopDrawInfoBox(p, s, d, inv, 0x46, 0x80, (int)s->f44, (int)(s->f48 + 32.0f));
                    shopDrawItemBitmap(column, s, y, d, c, row, inv == 0);
                }
            }
        }
        break;
    }
    }
    shopDrawTaskBar(s);
}
#endif
