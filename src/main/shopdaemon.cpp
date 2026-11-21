// Unit main/ShopDaemon.
#include "resource.h"
#include "net.h"
#include "item.h"
#include "pad.h"
#include "font.h"
#include "netlobby.h"
#include "inventory.h"
#include "gameobject.h"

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
// `x ^ 0` for a bool? `!= false`, `== true`-free spellings and a `bool same` local all compile to the bare movn) and loads
// `move s0,s2` before the `blez`. The message layout (0, who, short 0, the item) and the stack buffer agree.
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
            bool same = d->compareToItem(item);
            if (same)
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

extern _texture *scaleTex[];            // the weight scale's bar, one per 14 percent
extern const char D_00484950[];         // "%.1f/%d"
void fontPrint(int x, int y, char *text, int color);

// Draws the carried weight: a bar that fills in steps of 14 percent (the 7th for everything above) and "weight/max" at its
// right edge.
void displayWeight(playerStruct *p, screenStruct *s)
{
    char text[0x10];
    int step = (int)(p->carry.weight / p->carry.maxWeight * 100.0f) / 14;
    if (step > 5)
        step = 6;
    textureDrawColor(scaleTex[step], s->f00 + 8, s->f04 + 4, 1, 0x80808080);
    fontStart(smallFont, 1, 0x80323C3C, -1);
    int max = (int)p->carry.maxWeight;
    sprintf(text, D_00484950, (double)p->carry.weight, max);
    fontPrint(s->f00 - fontStringSize(smallFont, text, 100000) + 0x7F, s->f04 + 0x11, text, 100000);
    fontEnd();
}

extern "C" unsigned int strlen(const char *s);

#ifdef NONMATCHING
// Draft, 23/52 aligned (0xb8 vs 0xd0): the logic is retail's (its odd `len % 3 ? : len / 2` carry included) and with `half`
// as a named local the choice is a movz like retail's, but retail first copies the remainder (`move a2,a0`), builds the test with
// `xori v0,a0,0` and keeps the loop counter and the offset in other registers (same `xori x,0` + movn/movz as msgShopBuy).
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
        int first = len % 3;
        len = first == 0 ? half : first;
        int pos = len + off;
        for (int k = end; k >= pos; k--)
            s[k] = s[k - 1];
        s[off + len] = ',';
        off += 4;
    }
}
#endif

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
