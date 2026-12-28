// Unit main/ShopDaemon.
extern int padBackButtonFontChar;
#include "resource.h"
#include "net.h"
#include "item.h"
#include "pad.h"
#include "font.h"
#include "inventory.h"
#include "texture.h"
#include "gameobject.h"

extern struct pad pad[4];
extern int drawFrameNm;
extern Font *defaultFont;
void fontStart(Font *font, int a, unsigned int color, int b);
void fontPrintCentered(int x, int y, char *text, int color);
void fontEnd();
extern Font *smallFont;
extern Font *mediumFont;
extern int padAcceptButtonFontChar;
unsigned short *textGetString(char *name);
void ustrcpy(unsigned short *dst, unsigned short *src);
void usprintf(unsigned short *dst, unsigned short *fmt, float a, float b, float c, float d, float e, float f, float g,
              float h);
void usprintf(unsigned short *dst, char *fmt, float a, float b, float c, float d, float e, float f, float g, float h);
int fontPrintWrapCenteredu(int x, int y, unsigned short *text, int w, int a, int b, int c);
void fontPrintCenteredu(int x, int y, unsigned short *text, int color);
void fontColor(unsigned int color, int a, int b);
void textureDrawColor(_texture *tex, int x, int y, int z, unsigned int color);
void *lumpFindResource(char *lump, char *name);

extern const char D_004849F0[];         // "hud.lmp"
extern const char D_00467820[];         // "helpbar.tex"

void shopInventoryGridRun(int player, int d, int a, screenStruct *s);
void shopInventoryGridDraw(int player, int d, int a, screenStruct *s);
void shopBuy(char p, item::description *d);
void displayItems(int a, int p, screenStruct *s, int d);
void shopClipGridCoordinates(int *unused0, int *x, int *unused2, int *y);
int shopMouseOnHotSpot(screenStruct *s);
void shopDrawItemBitmapGlow(_texture *tex, int x, int y);

extern int shopRunning;

extern int shopMouseDecay[2];
struct ItemPage {               // a page of the inventory or a list of the shop: the items and how many there are
    item::description items[64];
    int count;                  // 0x1200
    int pad;
};
struct GridPage {               // one page of a screen's item grid: 9 columns of 75 cells
    item::description cell[9][75];
};
struct PlayerPages {             // the start of a PlayerGold, its inventory pages as the item lists they are
    char pad000[0x148];
    ItemPage pages[3];          // 0x148
};
typedef item::description ItemGrid[3][9][75];      // a screen's item grid: a page for each category, 9 columns of 75 cells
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

extern item::list shopList[3];          // the shop's three item lists
extern int shopMsgHandle;
int netSendMessage(int handle, unsigned char *buf, int len);

#define MSG_WRITE(T, v) (*(T *)p = (v), p += sizeof(T))

void rectangleDraw(int x1, int y1, int x2, int y2, int color, unsigned int flags);

extern struct pad netLocalPad[4];

extern _texture *scaleTex[];            // the weight scale's bar, one per 14 percent
extern const char D_00484950[];         // "%.1f/%d"
void fontPrint(int x, int y, char *text, int color);
void displayWeight(playerStruct *p, screenStruct *s);       // in isolated.cpp

extern "C" unsigned int strlen(const char *s);

extern _texture *moneyTex[];            // the gold pile's picture, one per 100 gold (the 7th for everything above)
extern const char D_00484948[];         // "%d"
extern "C" int sprintf(char *dst, const char *fmt, ...);
int fontStringSize(Font *f, char *text, int arg);

extern char multiHelpMessageOn[4];
extern int shopDisableMouse[2];
extern int hideAbilityAdjustMouse[2];

// shopRunMouseLogic is in isolated.cpp.

extern const char D_00484928[];         // "spear"
extern "C" char *strstr(const char *a, const char *b);
void playerLogInventory(int p);
void inventoryGridDropItem(int p, int index, char page, int a, int b, int c, int d);

#define MSG_READ(T) (*(T *)(p += sizeof(T), p - sizeof(T)))

extern int fullCount;
extern float maxDistance;
extern GameObject *itemToDestroy;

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

extern InventoryState shop[];           // each player's shop screen
extern int shopActiveFrame;
void displayGold(playerStruct *p, screenStruct *s);
void mainMenu(int p, int who);
void doHelpfulMessage(int p, int who, screenStruct *s, int a, int b, item::description *d);
void shopDrawTaskBar(screenStruct *s);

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

extern "C" float expf(float x);
void textureDrawColorSpecialHalo(_texture *tex, int x, int y, int z, unsigned int color, int a, int b, int c, int w, int h);

extern const char D_00484958[];         // "arrows"
extern const char D_00466E10[];         // "healingpotion"
void objectAddToRunList(GameObject *o);
void shopRestock(void);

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

extern char shopPromptOK[4];     // the player's help bar has been drawn once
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

// shopRun is in shoprun.cpp.

extern int itemInfoHeight[];            // per player: how many lines the info box of the picked item takes
extern _texture *tinyIcon[];            // the small icons; the 8th is the gold coin of the info box
extern const char D_00484948[];         // "%d"
extern const char D_004849F8[];         // "x %d"
void fontPrint(int x, int y, char *text, int color);
void fontScissor(int x1, int y1, int x2, int y2);
void displayItemStats(int p, int x, int y, item::description *d, int a, int b, int lines);

extern const char D_00467830[];         // "inventrybox%d.tex"
extern const char D_00467848[];         // "inventryboxend.tex"
extern int iRandState;
extern int buySellVertSpacing;
extern int drewBitmap[4];               // per player: the mouse is over an item's bitmap this frame
extern "C" int sprintf(char *dst, const char *fmt, ...);
float isin(int angle);
int inventoryCheckWieldingStatus(int p, item::description *d);

extern const char D_00467918[];         // "mousecursor.tex"
extern const char D_00467928[];         // "mousecursor2.tex"
extern const char D_00467940[];         // "inventoryunderbar.tex"
extern int localRandState;
void textureDrawFloat(_texture *t, float x, float y, int z, unsigned int color, float sx, float sy);
void runStats(int column, int page);
void shopDrawItemBitmap(int column, screenStruct *s, float y, item::description *d, int col, int row, int inv);

// The messages of the shop: 0 a purchase (who, the item), 1 a sale (who, the grid slot and page of the item): the player is
// paid the item's value for its quantity (twenty times for arrows and spears, at least 1) and the slot is emptied.
void shopMsgCallback(unsigned char *p, int len)
{
    switch (MSG_READ(signed char)) {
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
        PlayerGold::InventoryPage *pg = &player[who].pages[page];
        item::description *item = (item::description *)&pg->slots[index];
        float value = (float)item::getValue(item);
        if (item->entry->armorKind == 8 || strstr(item->entry->name, D_00484928))
            value *= 20.0f;
        value /= (float)item->quantity;
        int pay = (int)(value * 0.2f);
        if (pay < 1)
            pay = 1;
        g->gold += pay;
        inventoryGridDropItem(who, index, page, a, b, c, d);
        break;
    }
    case 0: {
        int who = MSG_READ(signed char);
        MSG_READ(short);
        playerLogInventory(who);
        shopBuy(who, MSG_READ(item::description *));
        break;
    }
    }
}

// Tells the other players that a player buys the shop's item that matches `item`.
void msgShopBuy(char who, item::description *item)
{
    unsigned char msg[0x190];
    unsigned char *p = msg;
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
        netSendMessage(shopMsgHandle, msg, p - msg);
    }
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

// (player + n)->hp, not player[n].hp: the array form comes out as `mult` + `mflo` in some layouts (tools/fragile.py).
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
        if (shop[0].f34 >= 0 && (player + shop[0].f34)->hp <= 0.0f)
            shop[shop[0].f34].f4C = 2;
        if (shop[1].f34 >= 0 && (player + shop[1].f34)->hp <= 0.0f)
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
        s->f24 = s->f18 * cellW + (int)((h + 0.01f) * (float)cellW * (float)s->f14);
        if (s->f24 >= cellW * (s->f18 + 1) || s->f24 <= cellW * (s->f18 - 1)) {
            if (sound && netPlayerIsLocal(p))
                soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484930, (char *)D_00466C30), 0, 1.0f);
            int v = s->f18 + s->f14;
            s->f14 = 0;
            s->f3C = 0.0f;
            s->f18 = v;
            s->f24 = v * cellW;
        }
    } else if (cellH > 0 && (s->f14 == 4 || s->f14 == 2)) {
        s->f3C += 0.09090909f;
        float h = evalHermite(s->f3C, 0.0f, 1.0f, 0.0f, 0.0f);
        s->f20 = s->f1C * cellH + (int)((h + 0.01f) * (float)cellH * (float)(s->f14 - 3));
        if (s->f20 >= cellH * (s->f1C + 1) || s->f20 <= cellH * (s->f1C - 1)) {
            if (sound && netPlayerIsLocal(p))
                soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484930, (char *)D_00466C30), 0, 1.0f);
            int v = s->f1C + s->f14 - 3;
            s->f14 = 0;
            s->f3C = 0.0f;
            s->f1C = v;
            s->f20 = v * cellH;
        }
    }
}

// Reads the pad for the shop's task bar (the tabs of the menu): the accept button picks the tab the mouse is over, left/right
// moves one tab (3 in the shop, 6 otherwise); a change clears the cursor and scroll state of the screen and of the stats
// screen and plays the tab sound for a local player.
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
            pad[p].repeat = netLocalPad[p].repeat = 0;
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
    if ((netLocalPad[p].repeat & 8) || (netLocalPad[p].repeat & 2)) {
        s->f14 = 0;
        if (s->f50 > tabs - 2)
            return;
        s->f50 = s->f50 + 1;
        s->f18 = 0;
        s->f1C = 0;
        s->f24 = 0;
        s->f28 = 0;
        s->f20 = 0;
        s->f30 = 0;
        if (netPlayerIsLocal(p))
            soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484930, (char *)D_00466C60), 0, 1.0f);
        statsScreen[p].f24 = 0;
        statsScreen[p].f28 = 0;
        statsScreen[p].f18 = 0;
    } else if ((netLocalPad[p].repeat & 4) || (netLocalPad[p].repeat & 1)) {
        s->f14 = 0;
        if (s->f50 <= 0)
            return;
        s->f50 = s->f50 - 1;
        s->f18 = 0;
        s->f1C = 0;
        s->f24 = 0;
        s->f28 = 0;
        s->f20 = 0;
        s->f30 = 0;
        if (netPlayerIsLocal(p))
            soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484930, (char *)D_00466C60), 0, 1.0f);
        statsScreen[p].f24 = 0;
        statsScreen[p].f28 = 0;
        statsScreen[p].f18 = 0;
    }
}

// The shop's Buy/Sell menu of one player: the task bar, the cursor, the button picture (top or bottom lit by the choice, f18),
// "Buy" and "Sell" (the chosen one in the highlight colour; accept on it opens the shop's items screen (0) or the player's own
// (1)), back (play the sound and leave: f4C = 2), and the two cursors that swing around the button.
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
    if (!shopDisableMouse[p] && !shopMouseDecay[p] && (netLocalPad[who].pressed & padBackButton)) {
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
        _texture *rc = rcursor;
        int left = mid - gap - rc->width;
        double amp = (double)(swing + 10);
        double phase = (double)who * 1.5;
        textureDrawColor(rc, left - (int)(amp * sin(phase + (double)((float)drawFrameNm * rate))) - 0x26, s->f24 + 0xCE, 1,
                         0x80808080);
        _texture *lc = lcursor;
        textureDrawColor(lc, mid + ((int)(amp * sin(phase + (double)((float)drawFrameNm * rate))) + gap + 0x2C), s->f24 + 0xCE, 1,
                         0x80808080);
    }
}

// Puts commas into a number written as digits ("1234567" -> "1,234,567"): one per group of three digits, made room for by
// shifting the tail of the string right.
void commaString(char *s)
{
    int len = strlen(s);
    int commas = (len - 1) / 3;
    int end = len + commas + 1;
    for (int i = 0; i < commas; i++) {
        if (len % 3)
            len = len % 3;
        else
            len = len / 2;
        for (int k = end; k >= len + i * 4; k--)
            s[k] = s[k - 1];
        (s + len)[i * 4] = ',';
    }
}

// Draws the gold: the pile of coins (bigger with more gold) and the amount with a comma every three digits, capped at
// 99999999, at the right edge of the screen.
void displayGold(playerStruct *p, screenStruct *s)
{
    char text[0x30];
    int pile = p->gold / 100;
    int size = 6;
    if (pile < 6)
        size = pile;
    _texture *tex = moneyTex[size];
    int lift = 0;
    if (tex->flags & 0x800)
        lift = 1;
    int y = lift + s->f04 + 0x26;
    textureDrawColor(tex, s->f00 + 0x116, y - tex->height, 1, 0x80808080);
    fontStart(smallFont, 1, 0x80323C3C, -1);
    if (p->gold > 99999999)
        p->gold = 99999999;
    sprintf(text, D_00484948, p->gold);
    commaString(text);
    fontPrint(s->f00 - fontStringSize(smallFont, text, 100000) + 0x113, s->f04 + 0x10, text, 100000);
    fontEnd();
}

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

// The order of the stores is the one that gives retail's schedule (found with the permuter's hint on the store order).
// Closes the shop: the game is drawn and runs again, the camera goes back, and the shop's task stops. In a network game the
// players wait for each other before the pause is lifted.
void shopKick(void)
{
    int i;
    if (shopRunning) {
        gameNoDraw = shopRunning = 0;
        floorDrawEnable = 1;
        shopMouseDecay[0] = 0;
        objectDrawEnable = 1;
        shopMouseDecay[1] = 0;
        for (i = 3; i >= 0; i--)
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

#ifdef NONMATCHING
extern char *healthPotion[9] asm("healthPotion.1093");  // the names of the healing potions, three strengths for each difficulty
extern char *manaPotion[9] asm("manaPotion.1092");      // and of the potions for the energy
extern const char D_00466CD8[];         // "firepotion"
extern const char D_00466CE8[];         // "explodingpotion"
extern const char D_00466CF8[];         // "gaspotion"
extern const char D_00466E58[];         // "recallpotion"
extern const char D_00466E68[];         // "pauseMenu"
extern const char D_00466E78[];         // "coins.vag"
extern const char D_00466E88[];         // "shoptick.vag"
extern const char D_00484960[];         // "shop"
extern void *coins, *shopTick;          // the shop's two sounds
extern int waitingForStreamSpool;
struct ShopState {              // InventoryState with the shop's own fields
    int f00, f04, f08, f0C;
    char f10;
    int f14, f18, f1C, f20, f24, f28, f2C, f30, f34, f38;
    float f3C, f40, f44, f48;
    int f4C, f50, f54, f58;
    float f5C;                  // 0x5C: 0.2 at start
    void *f60;
    int f64, f68, f6C, f70;
};
extern AnimationState *animStatePtr;
extern AnimationState animState_007CCAD8;
int playerNetDead(void);
void hudClearInfoMessage(void);
int engineTaskActive(char *name);
void engineSetBlur(int amount);

// Draft, about 690 of 736, same size: left are the test of `stock` at the top (ours skips the second test after the first), the registers
// around `scale`/`base`, the count in the second list's loop and the counters of the last loop.
// Opens the shop for player `p`. With `stock` set its lists are filled instead, for a party of `level`: arrows and the special
// potions, then random weapons, armour and other goods whose value grows with the difficulty and the place in the list; the
// first list is then sorted, the dearest first.
void shopStart(int p, int stock, int level)
{
    if (stock == 0 && netPlayerIsLocal(p) != 0)
        interfaceOn = 1;
    if (stock != 0) {
        lumpLoad((char *)D_00466C10);
        float scale = (float)level * 2.0f * (float)gameDifficulty;
        float base = (float)(gameDifficulty - 1) * 7.0f;
        int n, tries;
        {
            ItemPage *list = (ItemPage *)&shopList[0];
            list->count = 0;
            tries = 0;
            n = 0;
            item::create((char *)D_00484958, &list->items[list->count++], -1, 0);
            item::create((char *)D_00466CD8, &list->items[list->count++], -1, 0);
            item::create((char *)D_00466CE8, &list->items[list->count++], -1, 0);
            item::create((char *)D_00466CF8, &list->items[list->count++], -1, 0);
            for (tries = 0, n = 0; n < 22;) {
                if (item::createRandom(&list->items[list->count], (int)((float)((int)((unsigned)syncRand() % 150) + n * ((int)((unsigned)syncRand() % 200) + 50) + 25) * scale + base * 8000.0f), 0, -1, (gameDifficulty * 6 + level) * 4 - 24)) {
                    int same = 0;
                    for (int i = 0; i < list->count; i++) {
                        if (list[0].items[i].compareToItem(&list->items[list->count]))
                            same = 1;
                    }
                    if (!same || tries >= 6) {
                        if (!(list->items[list->count].flags & (1LL << 40))) {
                            list->count++;
                            n++;
                            tries = 0;
                        }
                    } else {
                        tries++;
                    }
                }
            }
            list = (ItemPage *)&shopList[1];
            list->count = 0;
            n = 0;
            tries = 0;
            while (n < 17) {
                if (item::createRandom(&list->items[list->count], (int)((float)((int)((unsigned)syncRand() % 100) + n * ((int)((unsigned)syncRand() % 300) + 214) + 50) * scale + base * 8000.0f), 1, -1, (gameDifficulty * 6 + level) * 4 - 24)) {
                    int same = 0;
                    for (int i = 0; i < list->count; i++) {
                        if (list[1].items[i].compareToItem(&list->items[list->count]))
                            same = 1;
                    }
                    if (!same || tries >= 6) {
                        {
                            list->count = list->count + 1;
                            n++;
                            tries = 0;
                        }
                    } else {
                        tries++;
                    }
                }
            }
        }
        {
            ItemPage *list = (ItemPage *)&shopList[2];
            list->count = 0;
            if (level == 1) {
                item::create(healthPotion[11 - gameDifficulty * 3], &list->items[list->count++], -1, 0);
                item::create(manaPotion[11 - gameDifficulty * 3], &list->items[list->count++], -1, 0);
            } else if (level == 2 || level == 3) {
                item::create(healthPotion[10 - gameDifficulty * 3], &list->items[list->count++], -1, 0);
                item::create(manaPotion[10 - gameDifficulty * 3], &list->items[list->count++], -1, 0);
            } else if (level == 4 || level == 5) {
                item::create(healthPotion[9 - gameDifficulty * 3], &list->items[list->count++], -1, 0);
                item::create(manaPotion[9 - gameDifficulty * 3], &list->items[list->count++], -1, 0);
            }
            item::create((char *)D_00466E58, &list->items[list->count++], -1, 0);
            for (n = 0, tries = 0; n < 10; n++) {
                if (item::createRandom(&list->items[list->count], (int)((float)((int)((unsigned)syncRand() % 200) + n * ((int)((unsigned)syncRand() % 500) + 700) + 250) * scale + base * 8000.0f), 2, 1, (gameDifficulty * 6 + level) * 4 - 18)) {
                    int same = 0;
                    for (int i = 0; i < list->count; i++) {
                        if (list[2].items[i].compareToItem(&list->items[list->count]))
                            same = 1;
                    }
                    if (!same || tries >= 6) {
                        if (list->items[list->count].suffix != 0xFF) {
                            tries = 0;
                            list->count++;
                        }
                    } else {
                        tries++;
                    }
                }
            }
        }
        {
            ItemPage *list = (ItemPage *)&shopList[0];
            for (int i = 1; i < list->count; i++) {
                for (int j = i; j > 0; j--) {
                    if (item::getValue(&list->items[j]) < item::getValue(&list->items[j - 1])) {
                        item::description tmp = list->items[j - 1];
                        list->items[j - 1] = list->items[j];
                        list->items[j] = tmp;
                    }
                }
            }
        }
    } else {
        if (netNetworkMode) {
            if (playerNetDead()) {
                gameCam->Pop();
                interfaceOn = 0;
                return;
            }
        } else {
            gamePause = 1;
        }
        msgHudSetPlayerBusy(netGetLocalPlayerNm(0), 2);
        hudClearInfoMessage();
        startFrame = drawFrameNm;
        animStatePtr = &animState_007CCAD8;
        gameNoDraw = 1;
        shopRunning = 1;
        shopIntro = 1;
        floorDrawEnable = 0;
        objectDrawEnable = 0;
        if (engineTaskActive((char *)D_00466E68))
            gameCam->Push();
        else
            gameCam->SetMode(0);
        engineSetBlur(0x80);
        waitingForStreamSpool = 0;
        coins = lumpFindResource((char *)D_00466C10, (char *)D_00466E78);
        shopTick = lumpFindResource((char *)D_00466C10, (char *)D_00466E88);
        for (int i = 0; i < 2; i++) {
            ((int *)inventory)[i * 29 + 20] = 0;
            ((ShopState *)shop)[i].f4C = 3;
            ((ShopState *)shop)[i].f50 = 0;
            ((ShopState *)shop)[i].f08 = 0x140;
            ((ShopState *)shop)[i].f0C = 0x1BF;
            ((ShopState *)shop)[i].f44 = (float)(i * 0x140) + 100.0f;
            ((ShopState *)shop)[i].f48 = 200.0f;
            if (i == 0)
                ((ShopState *)shop)[0].f00 = 0;
            else if (i == 1)
                ((ShopState *)shop)[1].f00 = 0x140;
            float zero = 0.0f;
            ((ShopState *)shop)[i].f04 = 0;
            ((ShopState *)shop)[i].f60 = 0;
            player[i].f5BF0 = 0;
            ((ShopState *)shop)[i].f54 = 0;
            ((ShopState *)shop)[i].f2C = 0;
            ((ShopState *)shop)[i].f30 = 0;
            ((ShopState *)shop)[i].f70 = 0;
            ((ShopState *)shop)[i].f5C = 0.2f;
            ((ShopState *)shop)[i].f24 = 0;
            ((ShopState *)shop)[i].f28 = 0;
            ((ShopState *)shop)[i].f18 = 0;
            ((ShopState *)shop)[i].f1C = 0;
            ((ShopState *)shop)[i].f3C = zero;
            ((ShopState *)shop)[i].f40 = zero;
            ((ShopState *)shop)[i].f14 = 0;
        }
        shop[0].f34 = p;
        shop[0].f38 = p;
        shop[1].f34 = -1;
        shop[1].f38 = -1;
        shop[1].f4C = 2;
        shopDisableMouse[0] = 0;
        shopDisableMouse[1] = 0;
        shopMouseDecay[0] = 0;
        shopMouseDecay[1] = 0;
        engineAddTask(shopFrame, 0x32, (char *)D_00484960, 1);
    }
}
#endif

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

#ifdef NONMATCHING
// Draft, about 390 of 467: retail shares the ends of the usprintf calls (from the last pad character on) between all cases and still
// keeps the two "Back" cases apart; ours joins those two and shares less of the others.
// The help bar at the bottom of a player's shop screen: first the "press accept to enter the shop" hint when `showHint`,
// then the line that tells the buttons of the screen being shown (`mode`: -2 the menu, -1 leaving, 0 buying, 1 selling,
// 2 the player's items, 3 combining; the stats pages have their own), written with usprintf from the button characters, over
// a smooth border. Not drawn for a dead player, in the demo of a player that is not there, or once for a creature that is busy (flag 8).
void doHelpfulMessage(int p, int who, screenStruct *s, int mode, int showHint, item::description *item)
{
    unsigned short text[0x100];
    int draw = 1;
    if (s->f58 == 0 && (unsigned)mode >= 2 && mode != -2)
        mode = 2;
    int off = 0;
    if (localNmPlayersAlive >= 2) {
        if (p == 0)
            off = -0xA0;
        else
            off = 0xA0;
    }
    if (showHint) {
        if (localNmPlayersAlive >= 3) {
            usprintf(text, textGetString((char *)D_00467740), (float)padAcceptButtonFontChar, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        } else if (p == 0) {
            usprintf(text, textGetString((char *)D_00467750), (float)padAcceptButtonFontChar, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        } else {
            usprintf(text, textGetString((char *)D_00467760), (float)padAcceptButtonFontChar, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        }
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
    if (player[who].creature) {
        if (shopPromptOK[p] && who >= 0 && who < nmPlayers && !(player[who].creature->flags & 8)) {
            fontStart(mediumFont, 7, 0x80464646, -1);
            if (mode == -1) {
                usprintf(text, textGetString((char *)D_00467770), (float)padAcceptButtonFontChar, (float)padBackButtonFontChar, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            } else if (s->f50 == 3 || s->f50 == 4) {
                usprintf(text, textGetString((char *)D_004849E0), (float)padBackButtonFontChar, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            } else if (s->f50 == 5) {
                if (player[who].f0F2 == 0) {
                    usprintf(text, textGetString((char *)D_00467780), (float)padAcceptButtonFontChar, (float)padBackButtonFontChar, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
                } else if (s->f30) {
                    usprintf(text, textGetString((char *)D_00467790), 127.0f, 128.0f, 129.0f, 130.0f, (float)padAcceptButtonFontChar, (float)padBackButtonFontChar, 0.0f, 0.0f);
                } else {
                    usprintf(text, textGetString((char *)D_004677A8), (float)infoButtonFontChar, (float)padAcceptButtonFontChar, (float)padBackButtonFontChar, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
                }
            } else if (mode == -2) {
                usprintf(text, textGetString((char *)D_004677C0), (float)padAcceptButtonFontChar, (float)padBackButtonFontChar, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            } else if (mode == 0) {
                usprintf(text, textGetString((char *)D_004849E8), (float)infoButtonFontChar, (float)padBackButtonFontChar, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            } else if (mode == 1) {
                usprintf(text, textGetString((char *)D_004677D0), (float)infoButtonFontChar, (float)padBackButtonFontChar, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            } else if (mode == 2) {
                ItemPage *page = &((PlayerPages *)&player[who])->pages[s->f50];
                if (item) {
                    item::description *d = &page->items[item->pad22];
                    if (itemEquipped(who, d)) {
                        usprintf(text, textGetString((char *)D_004677E0), (float)equipButtonFontChar, (float)dropButtonFontChar, (float)padBackButtonFontChar, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
                    } else if (d->entry->flags2 & (1LL << 41)) {
                        usprintf(text, textGetString((char *)D_004677F0), (float)dropButtonFontChar, (float)padBackButtonFontChar, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
                    } else {
                        usprintf(text, textGetString((char *)D_00467800), (float)equipButtonFontChar, (float)dropButtonFontChar, (float)padBackButtonFontChar, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
                    }
                } else {
                    usprintf(text, textGetString((char *)D_004849E0), (float)padBackButtonFontChar, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
                }
            } else if (mode == 3) {
                if (!item) {
                    draw = 0;
                } else if (s->f58) {
                    usprintf(text, textGetString((char *)D_00467810), (float)equipButtonFontChar, (float)padBackButtonFontChar, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
                }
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
        if (drewHelpfulMessageHelpBar < drawFrameNm)
            drewHelpfulMessageHelpBar = 0;
        if (shopPromptOK[p] && draw) {
            int w = fontStringSizeu(mediumFont, text, 1000000);
            textureSmoothBorder(off - w / 2 + 0x132, 0x19A, w + 0x1E, 0x1F, 6, 0x40808080, 0, 0, 0);
            drewHelpfulMessageHelpBar = drawFrameNm;
        }
        shopPromptOK[p] = 1;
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
    for (int pg = 0; pg < 3; pg++) {
        ItemPage *list = &((PlayerPages *)&player[p])->pages[pg];
        GridPage *grid = &((GridPage (*)[3])invGrid)[screen][pg];
        if (fromShop) {
            grid = &((GridPage (*)[3])shopGrid)[screen][pg];
            list = (ItemPage *)&shopList[pg];
        }
        int count = list->count;
        for (int row = 0; row < 75; row++) {
            for (int col = 0; col < 9; col++) {
                grid->cell[col][row].entry = 0;
                grid->cell[col][row].pad22 = 0;
            }
        }
        int cw = 32;
        for (int i = 0; i < count; i++) {
            int width, height;

            item::getPicSize(player[p].texIndex, &list->items[i], &width, &height);
            list->items[i].pad22 = i;
            int cols = width / cw + 1;
            int rows = (height - 6) / 34 + 1;
            int row, col;
            for (row = 0; row < 75; row++) {
                for (col = 0; col < 9; col++) {
                    int fits = 1;
                    for (int r = 0; r < rows; r++) {
                        for (int c = 0; c < cols; c++) {
                            if (grid->cell[col + c][row + r].entry)
                                fits = 0;
                        }
                    }
                    if (!(col + cols < 10 && row + rows < 76))
                        fits = 0;
                    if (fits)
                        goto found;
                }
            }
            continue;
        found:
            for (int r = 0; r < rows; r++) {
                for (int c = 0; c < cols; c++) {
                    item::description *d = &list->items[i];
                    if (d) {
                        int x = col + c, y = row + r;
                        grid->cell[x][y] = *d;
                        grid->cell[x][y].pad22 = i;
                    }
                }
            }
        }
    }
}
#endif

// Puts the items of a screen's grid (the shop's when `fromShop` is set, else the inventory's) back into the player's inventory
// pages (or the shop's lists): every slot is emptied first, then each item of the grid that differs from the one before it is
// added.
void shopPackToList(int screen, int fromShop)
{
    int p = shop[screen].f34;
    for (int i = 0; i < 64; i++) {
        for (int pg = 0; pg < 3; pg++)
            ((PlayerPages *)&player[p])->pages[pg].items[i].entry = 0;
    }
    for (int pg = 0; pg < 3; pg++) {
        ItemPage *list = &((PlayerPages *)&player[p])->pages[pg];
        item::description (*grid)[75] = ((ItemGrid *)invGrid)[screen][pg];
        if (fromShop) {
            grid = ((ItemGrid *)shopGrid)[screen][pg];
            list = (ItemPage *)&shopList[pg];
        }
        list->count = 0;
        for (int row = 0; row < 75; row++) {
            for (int col = 0; col < 9; col++) {
                item::description *d = &grid[col][row];
                if (d && d->entry && !(d - 1)->compareToItem(d))
                    addItemToInventory(p, d, 1);
            }
        }
    }
}

// Draws the info box of an item the cursor is on: the name (cut with "..." until it fits 0x11D pixels, printed wrapped in the
// quality's color), its value (what a sale pays when `sell` is set; with commas) beside the coin and the quantity when there
// are several, then the item's stats under it. `slide` moves the box in and out (the screen's f40 goes 0..1 while `s->f2C` is
// set); `y` below 0x106 puts it under the cursor.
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
    fontStart(smallFont, 6, 0x80000000 | (c1 | ((c1 << 16) | (c1 << 8))), -1);
    if (d->suffix != 0xFF)
        fontColor(0x805C2913, -1, 0);
    else if (d->flags & 0x2000000000LL)
        fontColor(0x80004444, -1, 0);
    int lines = fontPrintWrapCenteredu(x, top, full, 0xD8, -100, 0x244, 0x14) / 20;
    itemInfoHeight[p] += lines;
    top = top + lines * 22 - 22;
    fontEnd();
    fontStart(smallFont, 6, 0x80000000 | (c1 | ((c1 << 16) | (c1 << 8))), -1);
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
    if (d->entry->category != 2 && (d->flags & 0x100))
        textureDrawSuperColor(tinyIcon[7], x - 0x55, ty + 0x44, 6, 0x80000000 | (c2 | ((c2 << 16) | (c2 << 8))), 0, 0x5C, 0x27F, 0x1BF, 0, 0);
    else
        textureDrawSuperColor(tinyIcon[7], x - 0x5F, ty + 0x2F, 6, 0x80000000 | (c2 | ((c2 << 16) | (c2 << 8))), 0, 0x5C, 0x27F, 0x1BF, 0, 0);
    displayItemStats(p, x, top + 0x17, d, c2, c1, lines);
}

// Draws the bitmap of one item of the grid at row `row`, column `col`: the backdrop strips every third column of the odd rows,
// a frame for the picked or worn item (green when it is worn, blue when it is wielded) and the item's picture, which glows
// while the mouse is over it. An item that continues the one before it in the grid (the same item) draws nothing of its own.
void shopDrawItemBitmap(int column, screenStruct *s, float y, item::description *d, int col, int row, int inv)
{
    int x0, y0, x1, y1;
    int owner = s->f34;
    ItemPage *list = &((PlayerPages *)&player[owner])->pages[s->f50];
    GridPage *grid = &((GridPage (*)[3])invGrid)[column][s->f50];
    if (inv) {
        list = (ItemPage *)&shopList[s->f50];
        grid = &((GridPage (*)[3])shopGrid)[column][s->f50];
    }
    int w = 0x20;
    int h = 0x22;
    int off = col << 5;
    _texture *pic = 0;
    int picW = 0;
    int picH = 0;
    if (d->entry) {
        pic = (_texture *)item::getPic(player[owner].texIndex, d);
        picW = pic->width;
        picH = pic->height;
        w = (picW / w + 1) * w;
        h = ((picH - 6) / h + 1) * h;
    }
    int top = (int)(y - 24.0f);
    int xx = off + 0xE;
    x0 = xx + s->f00 + 1;
    y0 = top;
    x1 = xx + s->f00 + 0x21;
    y1 = top + 1;
    shopClipGridCoordinates(&x0, &y0, &x1, &y1);
    grid->cell[col][row].compareToItem(&grid->cell[col][row - 1]);
    int x = x0 + 0x20;
    x1 = x + 1;
    y1 = top + buySellVertSpacing;
    y0 = top;
    x0 = x;
    shopClipGridCoordinates(&x0, &y0, &x1, &y1);
    grid->cell[col][row].compareToItem(&grid->cell[col + 1][row]);
    xx = off + 0xE;
    x0 = xx + s->f00 + 1;
    y0 = top;
    x1 = xx + s->f00 + 0x21;
    y1 = top + 1;
    if (col % 3 == 0 && ((row - 1) & 1)) {
        char name[0x20];
        iRandState = col * 12012 + row * 0x3CC5B + owner * 0x352927;
        iRandState = iRandState * 0x19660D + 0x3C6EF35F;
        sprintf(name, D_00467830, ((unsigned)iRandState >> 16) % 3 + 1);
        textureDrawSuperColor((_texture *)lumpFindResource((char *)D_00466C00, name), x0, y0, 0, 0x80808080, 0, 0x69, 0x280, 0x200, 0, 0);
        if (col == 6)
            textureDrawSuperColor((_texture *)lumpFindResource((char *)D_00466C00, (char *)D_00467848), x0 + 0x60, y0, 0, 0x80808080, 0, 0x69, 0x280, 0x200, 0, 0);
    }
    if (d->entry) {
        int first = 1;
        if (row) {
            int same = grid->cell[col][row - 1].compareToItem(d);
            first = same == 0;
        }
        if (col && grid->cell[col - 1][row].compareToItem(d))
            first = 0;
        int glow = 0x80;
        char over = 0;
        int dx = (w >> 1) - picW / 2;
        int dy = (h - picH) / 2 + 6;
        int by = (int)(y - 30.0f);
        y1 = s->f00 + off + 0x11;
        x1 = by + 9;
        y0 = s->f00 + w;
        y0 += off + 0xF;
        x0 = x1 + h - 2;
        shopClipGridCoordinates(&y1, &x1, &y0, &x0);
        if ((float)y1 <= s->f44 && s->f44 <= (float)(y0 + 2) && (float)(x1 - 4) <= s->f48 && s->f48 <= (float)(x0 - 2)) {
            drewBitmap[owner] = 1;
            over = 1;
            glow = (int)(isin(drawFrameNm << 10) * 32.0f + 140.0f);
        }
        int px = s->f00 + (dx + off) + 0xF;
        int py = dy + (int)(y - 30.0f);
        if (!itemEquipped(owner, &list->items[grid->cell[col][row].pad22])) {
            int status = inventoryCheckWieldingStatus(owner, d);
            if (first) {
                if (status)
                    rectangleDraw(y1, x1, y0, x0, 1, 0x20000080);
                else
                    rectangleDraw(y1, x1, y0, x0, 1, 0x20445558);
                textureDrawSuperColor(pic, px, py, 5, 0x80000000 | (glow | ((glow << 16) | (glow << 8))), 0, 0x66, 0x280, 0x258, 0, 0);
                if (over)
                    shopDrawItemBitmapGlow(pic, px, py);
            }
        } else if (first) {
            rectangleDraw(y1, x1, y0, x0, 1, 0x20008000);
            textureDrawSuperColor(pic, px, py, 5, 0x80000000 | (glow | ((glow << 16) | (glow << 8))), 0, 0x66, 0x280, 0x258, 0, 0);
            if (over)
                shopDrawItemBitmapGlow(pic, px, py);
        }
    }
}

void shopClipGridCoordinates(int *unused0, int *x, int *unused2, int *y)
{
    if (*x < 0x69) *x = 0x69;
    if (*y < 0x69) *y = 0x69;
    if (*x >= 0x259) *x = 0x258;
    if (*y >= 0x259) *y = 0x258;
}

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

// Draws one column of the shop (`inv` 0) or of the inventory screen (`inv` 1): the mouse cursor (with the picked item under
// it), then by the screen's page the stats or the grid of items, whose rows are drawn from the scroll position `f28` with a
// fade at the bottom; the item under the cursor gets its info box.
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
    if (!shopDisableMouse[column] && !shopMouseDecay[column] && !hideAbilityAdjustMouse[column]) {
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
            if (s->f58) {
                _texture *pic = (_texture *)item::getPic(player[p].texIndex, *(item::description **)((char *)s + 0x64));
                textureDrawColor(pic, (int)(s->f44 + 22.0f), (int)(s->f48 + 22.0f), 7, 0x80808080);
                textureDrawColor(pic, (int)(s->f44 + 22.0f), (int)(s->f48 + 25.0f), 7, 0x34000000);
            }
        }
    }
    shopDisableMouse[column] = 0;
    if (shopMouseDecay[column] > 0)
        shopMouseDecay[column]--;
    if (s->f30 == 1)
        shopDisableMouse[column] = s->f30;
    if (s->f50 == 3) {
        runStats(column, 0);
    } else if (s->f50 == 4) {
        runStats(column, 1);
    } else if (s->f50 == 5) {
        if (player[p].f0F2 == 0)
            runStats(column, 2);
        else
            runStats(column, 3);
    } else {
        int w = 32;
        int cx = (int)(s->f44 - (float)s->f00 - 17.0f);
        int hoverCol = cx / w;
        float y = (float)(-(rcursor->height >> 1) - visible + 0x8C);
        int cy = (int)(s->f48 + y + (float)s->f28 - 229.0f);
        int hoverRow = cy / 34;
        if (cy < 0)
            hoverRow = -1;
        if (cx < -4)
            hoverCol = -4;
        shopDrawGradient(s->f00 + 0xF, 0x19D, s->f00 + 0x131, 0x1DE);
        textureDrawColor((_texture *)lumpFindResource((char *)D_00466C00, (char *)D_00467940), column * 0x140, 0x62, 5, 0x80808080);
        iRandState = p * 0x3184B3;
        for (int row = 0; row < 0x4B; row++) {
            for (int c = 0; c < 9; c++) {
                item::description *d;
                if (inv == 0)
                    d = &((GridPage (*)[3])shopGrid)[column][s->f50].cell[c][row];
                else
                    d = &((GridPage (*)[3])invGrid)[column][s->f50].cell[c][row];
                y = (float)(-(rcursor->height >> 1) - visible + buySellVertSpacing * row + 0x8C);
                y -= (float)s->f28;
                if (y < 475.0f && y > -50.0f) {
                    if (hoverRow == row && hoverCol == c)
                        shopDrawInfoBox(p, s, d, inv, 0x46, 0x80, (int)s->f44, (int)(s->f48 + 32.0f));
                    if (inv == 0)
                        shopDrawItemBitmap(column, s, y, d, c, row, 1);
                    else
                        shopDrawItemBitmap(column, s, y, d, c, row, 0);
                }
            }
        }
    }
    shopDrawTaskBar(s);
}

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

// Draws the halo of a picked up item over its bitmap: a 10 by 10 field of halo sprites around (x, y), the alpha of each falling
// off with its distance from the middle.
void shopDrawItemBitmapGlow(_texture *tex, int x, int y)
{
    for (int dy = -5; dy < 5; dy++) {
        for (int dx = -5; dx < 5; dx++) {
            int d = (int)sqrtf((float)(dy * dy + dx * dx));
            int alpha = (int)(expf((float)(-d * d) * 0.064f) * 13.723);
            if (alpha > 255)
                alpha = 255;
            if (alpha < 0)
                alpha = 0;
            textureDrawColorSpecialHalo(tex, x + dx, y + dy, 5, (alpha << 8) | 0x80000000, 0x32, 0, 0x66, 0x280, 0x258);
        }
    }
}
