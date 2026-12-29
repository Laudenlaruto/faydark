// Unit main/inventoryLoad: the inventory screen (loading, running, equipping and dropping items).
#include "resource.h"
#include "net.h"
#include "item.h"
#include "player.h"
#include "pad.h"
#include "netlobby.h"
#include "inventory.h"
#include "texture.h"

extern const char D_00466A40[];         // "%cAccept %cBack"
extern const char D_00466A50[];         // "menulong.tex"
extern char D_00484888[];               // "hud.lmp"
extern struct pad netLocalPad[4];

void displayGold(playerStruct *p, screenStruct *s);
void displayWeight(playerStruct *p, screenStruct *s);
void doHelpfulMessage(int p, int owner, screenStruct *s, int a, int b, item::description *item);

extern const char D_00484828[];         // "fx.lmp"
extern const char D_00466548[];         // "menu_char_incr.anm"
void playerRecomputeAbilityModifiers(void);

void givePlayerFeat(long long id, int p, int rank);
void givePlayerSkill(int id, int p);
int playerGetFeatRank(int p, long long id);
void playerSetFeatRank(int p, long long id, int rank);
int playerGetSkillRank(int p, int id);
void playerSetSkillRank(int p, int id, int rank);

extern const char D_00466B98[];         // "invtagred.tex"
extern const char D_00466BA8[];         // "invtaggreen.tex"
extern const char D_00466BB8[];         // "invtagyellow.tex"
extern const char D_00466BD0[];         // "invtagblue.tex"
extern const char D_00466BF0[];         // "shop.lmp"
extern const char D_004662F0[];         // "inventry.lmp"

extern int invMsgHandle;
extern AnimationState8 animState_007CC5C8[];    // the inventory screen's character animation of each player
void netSendMessage(int handle, unsigned char *buf, int len);
void resetPlayerAnimations(int p);
void inventorySetAnim(int p, AnimationState *anim, int flag);

void animGlobalSync(AnimationState *a);
void shopUnpackToGrid(int p, int screen, int flag);

extern int buySellVertSpacing;
extern const char D_00466348[];         // "game_lvl_complet.anm"
void resetMenu(screenStruct *s);
void inventoryUnpack(int p, int screen, bool noShop);

void lightPopSceneLights();
void P_Pop(void);
void engineRemoveTask(void (*task)(void));
void msgHudSetPlayerBusy(char player, char busy);
int netGetLocalPlayerNm(int i);
void DLG_ForceMutexRelease(void);
void engineSetBlur(int amount);
extern int gameControlPaused;
extern char objectDrawEnable;
extern int gameNoDraw;
extern char floorDrawEnable;
extern int gamePause;

void inventoryGridDropItem(int p, int a, char b, int c, int d, int e, int f);
void equipItem(int p, item::description *d, int c);
void unequipItem(int p, item::description *d);
void shopItemSetAttributes(int p, int a, char *b, item::description *d);

// Reads a value of type T from the message and steps over it.
#define MSG_READ(T) (*(T *)(p += sizeof(T), p - sizeof(T)))

extern char multiHelpMessageOn[4];
void displayItems(int p, int who, screenStruct *s, int mode);
extern int padAcceptButton;
extern int padBackButton;
int scriptStart(char *name);
extern const char D_00466330[];         // "*exitInventoryNotify"

#include "light.h"
void hudClearInfoMessage(void);
void P_Push(void);
extern const char D_004663D0[];         // "inventoryRun"
extern const char D_004663E0[];         // "inventoryDraw"

extern const char D_00466A60[], D_00466A70[], D_00466A80[], D_00466A90[], D_00466AA0[], D_00466AB0[], D_00466AC0[],
    D_00466AD0[], D_00466AE0[], D_00466AF0[];     // the players' lump files: sonya2, ragnar2, elf_mdk, eru_male, elf_fdk2,
                                                  // elf_fhi2, elf_fwo2, eru_fem, hem_high, elf_mwo2 (".lmp")
                                                  // the idle animations: dhs, dha, l, b, nw, dw, ohw ("_idleb.anm")
void animAddTransitionTo(AnimationState *a, AnimationHeader *h, float t, int mode);

void hudAddHelpMessage(int p, unsigned short *title, unsigned short *body);
int playerGetPotionsLeft(int p, int which);
void playerRecomputeWeight(int p);
int scriptGetGameState(char *name);
void scriptSetGameState(char *name, int value);
extern const char D_004663F0[];         // "recallpotion"
extern const char D_00466400[];         // "PLAY_firstRecall"
extern const char D_00466418[];         // "HelpfulHint"
extern const char D_00466428[];         // "TutRecallUseBody"
extern const char D_00484838[];         // "heart"
extern const char D_00484840[];         // "shell"

extern const char D_00466470[], D_004667B0[], D_004667C8[], D_004667E0[], D_004664D0[], D_004664E8[], D_00466500[],
    D_00466518[], D_00466530[];     // inv_drop_ mdwp_wd, chain, sm_shield, plate, mdwp_mtl, leather, cloth, potion, jewelry (".anm")

extern char loadFinished asm("loadFinished.1038");     // static of inventoryLoad: set by cdLoadAsync when the file is read
void _shopCheck(int);
void *textureLockCacheBuffer(void);
int lumpAdd(void *lump, const char *name);
void invInitSharedInterfaceTextures(void);
extern const char D_004662F0[];         // "inventry.lmp"

extern void *iconLump, *hudLump;
extern void *moneyTex[7], *scaleTex[7], *selectionBox[4], *taskBar[12], *tinyIcon[9];
extern void *invHeader, *lcursor, *rcursor, *marble, *bevel, *stage, *arrowLeft, *arrowRight;
extern char *iconName[9] asm("iconName.1132");     // static of this unit: the names of the nine tiny icons
extern const char D_00466838[], D_00466848[], D_00466858[], D_00466868[], D_00466878[], D_00466888[], D_00466898[],
    D_004668A8[], D_004668B8[], D_004668C8[], D_004668D8[], D_004668E8[], D_004668F8[], D_00466908[], D_00466918[],
    D_00466928[], D_00466938[], D_00466948[], D_00466958[], D_00466970[], D_00466988[], D_004669A0[], D_004669B8[],
    D_004669D0[], D_004669E8[], D_00466A00[], D_00466A10[], D_00466A30[];
                                                    // "icons.lmp", "gold0%d.tex", "scale0%d.tex", "inv_header.tex",
                                                    // "cursorleft.tex", "cursorright.tex", "bigback.tex", "marblebevel.tex",
                                                    // "stage.tex", "striptop.tex", "stripbottom.tex", "stripright.tex",
                                                    // "stripleft.tex", "tabweapon.tex", ... the tabs and their glow
                                                    // textures, "arrowleft.tex", "arrowright.tex", "tiny%s.tex"

#define INV_TEX(name) ((void *)lumpFind(inventoryLump, (char *)(name))->offset)

#include "gameobject.h"
extern const char D_00466440[], D_00466458[], D_00466488[], D_004664A0[], D_004664B8[];
                                        // inv_drop_ lgwp_wd, smwp_wd, chainmail, lgwp_mtl, smwp_mtl (".anm")
void *blockAlloc(int size);
void removeItemFromInventory(int p, int index, int page, int drop);

extern const char D_004848D8[];         // "circlet"

void menuSwitch(char **labels, int *actions, int p, int arg);
extern "C" int sprintf(char *, const char *, ...);


void matIdent(Matrix34 *m);
void matRot(Matrix34 *m, int axis, short angle);
void worldSetViewMatricies(Point3 *pos, Matrix34 *cam);
void inventoryDrawPlayer(int p, int a, AnimationState *anim, int b);
void textureDrawSuperColor(_texture *tex, int x, int y, int z, unsigned int color, int a, int b, int c, int d, char e, char f);

extern const char D_004848D0[];         // "spear"

extern const char D_00466560[];         // "game_butn_cantdo.anm"
extern const char D_00466608[];         // the table of the reasons an item can not be equipped (10 string keys)
extern const char D_00466630[];         // "ElfNoBigTitle"
extern const char D_00466640[];         // "*bowEquipNotify"
extern const char D_00466650[];         // "bowEquipped"
extern const char D_00466660[];         // "*weaponEquipNotify"
extern const char D_00466678[], D_00466690[], D_004666A8[], D_004666C0[], D_004666D8[], D_004666F0[], D_00466708[],
    D_00466720[], D_00466738[], D_00466750[], D_00466768[], D_00466780[], D_00466798[];   // "inv_equip_*.anm"
void multiHudAddHelpMessage(int p, unsigned short *title, unsigned short *text, int second);
unsigned short *textGetString(char *name);
void inventorySetAnim(int p, AnimationState *anim, int arg);
struct EquipMsgs {
    char *key[9];
};

extern const double D_00466368;         // 41.0: where it starts
extern ParticleDef torchParticle asm("torchParticle_007CC9E8");     // static in the unit; its initialiser is not decompiled yet
extern ParticleDef heatParticle asm("heatParticle_007CCA38");
extern int drawFrameNm;

extern "C" double sin(double x);
void updateCursor(int p, int rows, int cols, int cellH, int cellW, screenStruct *s, int sound);
void textureDrawBorder(int x, int y, int w, int h, int color, unsigned int flags, char *unused, int a, int b);
void fontColor(unsigned int color, int a, int b);

extern const char D_00466370[];         // "dhs_idlec.anm"
extern const char D_00466380[];         // "nw_idlep.anm"
extern const char D_00466390[];         // "nw_idled.anm"
extern const char D_004663A0[];         // "nw_idlec.anm"
extern const char D_004663B0[];         // "stand.vif"
extern const char D_004663C0[];         // "stand.tex"
extern int charAnimTest;                // frames since the idle test animation of the screen began (0 = not running)
extern int worldWaterBumpSpeed;
void matMakeYPRScale34_ReallySlow(Matrix34 *m, Point3 pos, short yaw, short pitch, short roll, float scale);
void matRot(Matrix34 *m, int axis, short angle);
// Player::drawAttachments and Player::playerDrawWeaponEffects, called through their symbols: declaring either in Player
// moves playerNewQuickSpellToggle (layout dependent, see fragile.py).
extern "C" void drawAttachments__6PlayerP11_drawRecordf(Creature *self, _drawRecord *rec, float scale);
extern "C" void playerDrawWeaponEffects__6Playerf(Creature *self, float scale);

struct GridPage {               // one page of a screen's item grid: 9 columns of 75 cells
    item::description cell[9][75];
};
typedef item::description ItemGrid[3][9][75];      // a screen's item grid: a page for each category, 9 columns of 75 cells
struct CharInfo {
    int charClass;              // 0x50 in PlayerGold
    int texIndex;               // 0x54
    char f058;                  // 0x58
    signed char level;          // 0x59
};
struct ItemPage {               // a page of the inventory: the items and how many there are
    item::description items[64];
    int count;                  // 0x1200
    int pad;
};
struct PlayerView {             // PlayerGold with its character and its inventory pages as the records they are
    char pad000[0x50];
    CharInfo info;              // 0x50
    char pad05C[0x148 - 0x5C];
    ItemPage pages[3];          // 0x148
};

// The functions of this unit, in the original's order below.
void inventoryDraw(int p);
void inventoryInit(void);
void inventoryReset(void);
void inventoryAdjustSkill(int p, char type, long long id);
void inventoryAdjustAbility(int p, int which);
void inventoryGetItemIndex(int p, char *name, int *index, int *page);
void inventoryDrawPlayerColor(int color, int column, int shop);
void displayAcceptBack(void);
void inventorySwitchDualWield(int p, item::description *d);
int inventoryPadFindButton(int buttons);
void inventoryExit(int screen, int p, int last);
void invShutDown(int);
void inventoryRun(int p);
int addItemToInventory(int p, item::description *item, int hint);
int inventoryLoad(void);
void removeItemFromInventory(int p, int index, int page, int which);
int inventoryCheckWieldingStatus(int p, item::description *d);
void inventoryGridDropItem(int p, int index, char page, int col, int row, int screen, int mode);
void equipItem(int p, item::description *d, int silent);
void menuSwitch(char **labels, int *actions, int p, int who);
void inventoryDrawPlayer(int p, int side, AnimationState *anim, int screen);
void msgResetPlayerAnimations(int a, int b);
void msgLevelUp(int a, int b);
void msgInventoryExit(int a, int b, int c);
void msgInventoryAdjustAbility(int a, int b);
void msgInventoryAdjustSkill(int a, char b, long long c);
void msgEquipItem(int slot, item::description *d, int hand);
void msgInventoryGridDropItem(int a, int b, char c, int d, int e, int f, int g);

// The functions of this unit, in the original's order below.


// The message announcing a player's weapon class. The int parameters are what retail's full-word load of the player shows.
static inline void invWriteWeaponMsg(unsigned char *msg, int player, int weapon)
{
    msg[0] = 5;
    msg[1] = player;
    msg[2] = weapon;
}

// Looks at the character models from the front, for the inventory screens.
static inline void setInventoryCamera()
{
    Point3 pos(0.0f, -108.0f, 0.0f);
    Matrix34 view;
    matIdent(&view);
    matRot(&view, 0, 0x4000);
    matRot(&view, 2, 0);
    worldSetViewMatricies(&pos, &view);
}


// Finishes a load in progress, then frees the inventory resources.
void inventoryUnload(void)
{
    int state = inventoryLoadState;
    if (state != 0 && state != 2) {
        do {
            cdWait();
            inventoryLoad();
            state = inventoryLoadState;
        } while (state != 2);
    }
    textureReleaseCacheBuffer();
    if (inventoryLump) {
        lumpUnload(inventoryLump);
        inventoryLump = 0;
    }
    invGrid = 0;
    shopGrid = 0;
    inventoryLoadState = 0;
    coreStartLoading();
}

void msgResetPlayerAnimations(int a, int b)
{
    unsigned char buf[0x190];
    buf[0] = 5;
    buf[1] = a;
    buf[2] = b;
    netSendMessage(invMsgHandle, buf, 3);
}

void msgLevelUp(int a, int b)
{
    unsigned char buf[0x190];
    buf[0] = 9;
    buf[1] = a;
    buf[2] = b;
    netSendMessage(invMsgHandle, buf, 3);
}

void msgDrinkPotion(int a, int b, int c, int d, int e)
{
    unsigned char buf[0x190];
    buf[0] = 10;
    buf[1] = a;
    *(short *)(buf + 2) = b;
    *(short *)(buf + 4) = c;
    *(short *)(buf + 6) = d;
    *(short *)(buf + 8) = e;
    netSendMessage(invMsgHandle, buf, 10);
}

// Loads the inventory resources in steps (called every frame until it returns 1): reserves
// the texture cache buffer, starts reading "inventry.lmp" into it, clears the item grid that follows the lump and, once the
// read is finished, adds it as a lump.
int inventoryLoad(void)
{
    _shopCheck(0x9A);
    switch (inventoryLoadState) {
    case 0: {
        char *mem = (char *)textureLockCacheBuffer();
        if (mem && !cdIsBusy()) {
            inventoryLoadState = 1;
            cdLoadAsync((char *)D_004662F0, mem, &loadFinished, 0, 0);
            invGrid = mem + 0x300000;
            for (int t = 0; t < 4; t++)
                for (int x = 0; x < 75; x++)
                    for (int y = 0; y < 9; y++)
                        for (int k = 0; k < 3; k++)
                            ((ItemGrid *)invGrid)[t][k][y][x].entry = 0;
            shopUnpackToGrid(inventory[0].f34, 0, 0);
            shopGrid = mem + 0x400000;
        }
        break;
    }
    case 1:
        if (loadFinished) {
            char *mem = (char *)textureLockCacheBuffer();
            if (mem == 0)
                *(int *)mem = 0;
            lumpAdd(mem, D_004662F0);
            inventoryLoadState = 2;
            inventoryLump = mem;
            invInitSharedInterfaceTextures();
            return 1;
        }
        break;
    case 2:
        return 1;
    }
    _shopCheck(0xCB);
    return 0;
}

// The messages of the inventory screens, as sent by msgEquipItem, msgUnequipItem, msgInventoryExit and the like.
void invMsgCallback(unsigned char *p, int n)
{
    switch (MSG_READ(signed char)) {
    case 0: {
        int pl = MSG_READ(signed char);
        int b = MSG_READ(short);
        int c = MSG_READ(int);
        int d = MSG_READ(short);
        char e = MSG_READ(signed char);
        int f = MSG_READ(signed char);
        int g = MSG_READ(signed char);
        return inventoryGridDropItem(pl, c, e, b, d, f, g);
    }
    case 1: {
        int c = MSG_READ(signed char);
        int pl = MSG_READ(short);
        item::description *d = MSG_READ(item::description *);
        return equipItem(pl, d, c);
    }
    case 2: {
        MSG_READ(signed char);
        int pl = MSG_READ(short);
        item::description *d = MSG_READ(item::description *);
        return unequipItem(pl, d);
    }
    case 4: {
        int a = MSG_READ(signed char);
        int b = MSG_READ(signed char);
        int c = MSG_READ(signed char);
        return inventoryExit(a, b, c);
    }
    case 5: {
        int pl = MSG_READ(signed char);
        int set = MSG_READ(signed char);
        player[pl].animSet = set;
        return resetPlayerAnimations(pl);
    }
    case 6: {
        int pl = MSG_READ(signed char);
        int which = MSG_READ(short);
        return inventoryAdjustAbility(pl, which);
    }
    case 7: {
        int pl = MSG_READ(signed char);
        int type = MSG_READ(signed char);
        MSG_READ(signed char);
        long long id = MSG_READ(int);
        return inventoryAdjustSkill(pl, type, id);
    }
    case 8: {
        int pl = MSG_READ(signed char);
        MSG_READ(short);
        int a = MSG_READ(int);
        int b = MSG_READ(int);
        int c = MSG_READ(int);
        return shopItemSetAttributes(pl, a, (char *)b, (item::description *)c);
    }
    case 9: {
        int pl = MSG_READ(signed char);
        int v = MSG_READ(short);
        player[pl].f058 = v;
        break;
    }
    case 10: {
        int pl = MSG_READ(signed char);
        int a = MSG_READ(short);
        int b = MSG_READ(short);
        int c = MSG_READ(short);
        int d = MSG_READ(short);
        return ((Player *)player[pl].creature)->drinkPotion(a, b, c, d);
    }
    }
}

// Draws the gold and weight of an open inventory screen, then its help message.
void inventoryDraw(int p)
{
    InventoryState *s = &inventory[p];
    PlayerGold *g = &player[inventory[p].f34];
    if (s->f4C != 2) {
        displayGold((playerStruct *)g, (screenStruct *)s);
        displayWeight((playerStruct *)g, (screenStruct *)s);
        if (s->f4C != 2)
            return;
    }
    return doHelpfulMessage(p, inventory[p].f34, (screenStruct *)s, -2, 1, 0);
}

// Runs the inventory screen of player `p` for a frame: leaving it for good once both screens are done, accepting a second
// player's button press into the screen, and the back button (closes the help text, then the menu, then the screen).
void inventoryRun(int p)
{
    InventoryState *s = &inventory[p];
    if ((inventory[0].f4C == 2 && inventory[1].f4C == 2) || (localNmPlayersAlive == 1 && inventory[p].f4C == 2))
        return invShutDown(p);
    if (s->f4C == 2) {
        int btn = inventoryPadFindButton(padAcceptButton);
        if (inventory[0].f34 == btn)
            return;
        if (inventory[1].f34 == btn)
            return;
        if (btn < 0)
            return;
        if (inventory[p].f34 == btn)
            return;
CharInfo *g = &((PlayerView *)&player[btn])->info;
if (g->level > g->f058)
            return msgInventoryExit(p, btn, 1);
        else
            return msgInventoryExit(p, btn, 0);
    } else if (s->f4C == 0) {
        displayItems(p, inventory[p].f34, (screenStruct *)&inventory[p], s->f58 == 1 ? 3 : 2);
        int who = inventory[p].f34;
        int pressed = netLocalPad[who].pressed;
        if ((pressed & padBackButton) || (pressed & 0x100)) {
            if (multiHelpMessageOn[who])
                return;
            if (s->f58) {
                s->f58 = 0;
            } else if (s->f30) {
                s->f30 = 0;
            } else {
                for (int i = 0; i < nmPlayers; i++) {
                    if (player[i].pages[0].used >= 2)
                        scriptStart((char *)D_00466330);
                }
                s->f4C = 2;
                s->f34 = -1;
            }
        }
    }
}

void msgInventoryExit(int a, int b, int c)
{
    unsigned char buf[0x190];
    buf[0] = 4;
    buf[1] = a;
    buf[2] = b;
    buf[3] = c;
    netSendMessage(invMsgHandle, buf, 4);
}

// Forgets the open item menus of every player.
void inventoryReset(void)
{
    int n = nmPlayers;
    if (n > 0) {
        InventoryState *s = inventory;
        do {
            n--;
            s->f18 = 0;
            s->f24 = 0;
            s++;
        } while (n != 0);
    }
}

// Runs the inventory screen of the local players once the draw delay is over (the second player's screen first when two share
// the display, then the first one if the interface is on).
void inventoryFrameRun(void)
{
    if (!inventoryLump)
        return;
    if (inventoryDrawDelay > 0) {
        inventoryDrawDelay--;
        return;
    }
    if (localNmPlayersAlive == 1)
        inventoryRun(0);
    else if (localNmPlayersAlive >= 2) {
        inventoryRun(1);
        if (interfaceOn)
            inventoryRun(0);
    }
}

void msgInvItemSetAttributes(int a, int b, char *c, item::description *d)
{
    unsigned char buf[0x190];
    buf[0] = 8;
    buf[1] = a;
    *(short *)(buf + 2) = 0;
    *(int *)(buf + 4) = b;
    *(char **)(buf + 8) = c;
    *(item::description **)(buf + 12) = d;
    netSendMessage(invMsgHandle, buf, 16);
}

void msgInventoryAdjustAbility(int a, int b)
{
    unsigned char buf[0x190];
    buf[0] = 6;
    buf[1] = a;
    *(short *)(buf + 2) = b;
    netSendMessage(invMsgHandle, buf, 4);
}

// Spends an ability point of player `p` on attribute `which`.
void inventoryAdjustAbility(int p, int which)
{
    PlayerGold *g = &player[p];
    if (g->abilityPoints) {
        g->baseAttr[which]++;
        g->abilityPoints--;
    }
    if (netPlayerIsLocal(p))
        soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484828, (char *)D_00466548), 0, 1.0f);
    if (g->abilityPoints == 0) {
        g->abilityPoints = 0;
        g->f0F2 = 1;
    }
    playerRecomputeAbilityModifiers();
}

void msgInventoryAdjustSkill(int a, char b, long long c)
{
    unsigned char buf[0x190];
    buf[0] = 7;
    buf[1] = a;
    buf[2] = b;
    buf[3] = 0;
    *(int *)(buf + 4) = (int)c;
    netSendMessage(invMsgHandle, buf, 8);
}

void msgEquipItem(int slot, item::description *d, int hand)
{
    unsigned char buf[0x190];
    buf[0] = 1;
    buf[1] = hand;
    *(short *)(buf + 2) = slot;
    *(int *)(buf + 4) = (int)d;
    netSendMessage(invMsgHandle, buf, 8);
}

void msgUnequipItem(int slot, item::description *d)
{
    unsigned char buf[0x190];
    buf[0] = 2;
    buf[1] = 0;
    *(short *)(buf + 2) = slot;
    *(item::description **)(buf + 4) = d;
    netSendMessage(invMsgHandle, buf, 8);
}

// Leaves the inventory of column `screen` for player `p`: the menu is reset and the screen laid out again; when `last` is
// set the player is told (and the others, over the network) that the screen was left, and the stats screen is flagged.
void inventoryExit(int screen, int p, int last)
{
    signed char msg[0x190];
    InventoryState *s = &inventory[screen];
    resetMenu((screenStruct *)s);
    int v = s->f70;
    s->f4C = 0;
    s->f18 = v;
    s->f24 = v * buySellVertSpacing;
    inventoryUnpack(p, screen, false);
    if (last) {
        int who = inventory[screen].f34;
        if (netPlayerIsLocal(who))
            soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484828, (char *)D_00466348), 0, 1.0f);
        msg[0] = 9;
        msg[1] = who;
        int level = player[who].level;
        msg[2] = level;
        netSendMessage(invMsgHandle, (unsigned char *)msg, 3);
        inventory[screen].f50 = 5;
        player[who].f0F1 = who;
        player[who].f0F2 = 0;
        if (netNetworkMode)
            statsScreen[0].f10 = 1;
        else
            statsScreen[screen].f10 = 1;
    }
}

#include "vec.h"

// A random point of the unit ball (rejection sampling on the global generator).
static inline void eRandBall(Point3 *p)
{
    do {
        eRandState = eRandState * 1664525 + 1013904223;
        p->x = (float)(int)(eRandState >> 16) * 0.0000152587890625f * 2.0f - 1.0f;
        eRandState = eRandState * 1664525 + 1013904223;
        p->y = (float)(int)(eRandState >> 16) * 0.0000152587890625f * 2.0f - 1.0f;
        eRandState = eRandState * 1664525 + 1013904223;
        p->z = (float)(int)(eRandState >> 16) * 0.0000152587890625f * 2.0f - 1.0f;
    } while (p->x * p->x + p->y * p->y + p->z * p->z > 1.0f);
}

static inline void setAll(Point3 &p, float v) { p.x = v; p.y = v; p.z = v; }
static inline void addTo(Point3 &p, const Point3 &b) { p.x = b.x + p.x; p.y = b.y + p.y; p.z = b.z + p.z; }

// The sparks of the torch of the inventory screen at a spot that drifts with `t` (double arithmetic): a flame particle with a
// random upward velocity, and every 8th frame a heat haze particle.
void drawInventoryTorch(int t)
{
    Point3 vel, pos;
    Point3 base((float)(41.0 - (double)t * 162.313), 151.0f, 46.0f);
    for (int n = 0; n < 1; n++) {
        eRandBall(&vel);
        vel *= 2.0f;
        vel.z += 4.8f;
        eRandBall(&pos);
        pos *= 2.0f;
        if (pos.z < 0.0f)
            pos.z = -pos.z;
        float x = pos.x + base.x, y = pos.y + base.y, z = pos.z + base.z;
        pos.x = x;
        pos.y = y;
        pos.z = z;
        P_AddParticle(&torchParticle, &pos, &vel, 0.0f);
        eRandBall(&pos);
        pos.z = 0.0f;
        setAll(pos, pos.z);
        addTo(pos, base);
        if (!(drawFrameNm & 7)) {
            vel.z += 10.0f;
            P_AddParticle(&heatParticle, &pos, &vel, 0.0f);
        }
    }
}

// Draws the character of player `p` in column `side` of the inventory screens (1 = the right-hand one, 2 = the shop's, 0 = the
// left-hand ones): the character is spun by the right stick of the pad that owns the screen, and now and then an idle
// animation is started (the choice of animation depends on the weapon style, `charAnimTest` runs a longer one once the stick
// buttons were pressed), then the model of the stand and its texture are drawn behind it.
void inventoryDrawPlayer(int p, int side, AnimationState *anim, int screen)
{
    Point3 pos(32.0f, -36.0f, 403.0f);
    Point3 at;
    Matrix34 m;
    if ((unsigned)p < 5) {
        if (player[p].creature) {
            struct pad *pd = &netLocalPad[inventory[screen].f34];
            animAdvanceAnimation(anim, &pos, 0, 0);
            player[p].f5BF0 += (int)(pd->rightX * 608.0f);
            unsigned long long chunks = player[p].creature->activeChunks;
            if (side == 1) {
                at.x = 47.0f;
                at.y = 30.0f;
                at.z = -44.0f;
                matMakeYPRScale34_ReallySlow(&m, at, player[p].f5BF0 - 0x4000, -0x57, -0x37, 1.189998f);
            } else if (side == 2) {
                at.x = -43.446f;
                at.y = 30.0f;
                at.z = -44.0f;
                matMakeYPRScale34_ReallySlow(&m, at, player[p].f5BF0 - 0x2C78, -0x57, -0x37, 1.189998f);
            } else if (side == 0) {
                if (p == 0) {
                    at.x = -17.0f;
                    at.y = 0;
                    at.z = 3.0f;
                    matMakeYPRScale34_ReallySlow(&m, at, player[0].f5BF0 - 0x2BF6, -0x57, -0x37, 0.470001f);
                } else {
                    at.x = 19.0f;
                    at.y = 0;
                    at.z = 3.0f;
                    matMakeYPRScale34_ReallySlow(&m, at, player[p].f5BF0 - 0x399E, -0x57, -0x37, 0.47f);
                }
            }
            drawAttachments__6PlayerP11_drawRecordf(
                ((Player *)player[p].creature), modelDraw(((Player *)player[p].creature)->modelHeader, *(_texture **)((char *)((Player *)player[p].creature) + 0x540), 4, pos, &m, anim, chunks, 0, 0), 1.5f);
                        eRandState = eRandState * 0x19660D + 0x3C6EF35F;
            int roll = (int)(eRandState >> 16) % 0x10000;
            if (player[p].animSet == 1) {
                int cls = player[p].charClass;
                if ((cls == 0 || cls == 2) && animState_007CC5C8[0].count == 1 && roll < 0xE1)
                    animAddOneShot(anim, (AnimationHeader *)lumpFindResource(**(char ***)((char *)player[p].creature + 0x24), (char *)D_00466370), 0.3f, 0.3f, 0);
            } else if (player[p].animSet == 5) {
                if (player[p].charClass == 0) {
                    if (charAnimTest != 0)
                        charAnimTest++;
                    if (charAnimTest == 0x117) {
                        for (int i = 15; i >= 0; i--)
                            player[p].equipped[i] = 0;
                    }
                    if (charAnimTest == 0 && worldWaterBumpSpeed != 0) {
                        if (((netLocalPad[inventory[screen].f34].buttons) & 0x400) && ((netLocalPad[inventory[screen].f34].buttons) & 0x200)) {
                            charAnimTest = 1;
                            animAddOneShot(anim, (AnimationHeader *)lumpFindResource((char *)D_00484828, (char *)D_00466380), 0.3f, 0.3f, 0);
                        }
                    } else if (player[p].equipped[12] == 0 && animState_007CC5C8[0].count == 1 && roll < 0xC3 &&
                               charAnimTest != 0) {
                        animAddOneShot(anim, (AnimationHeader *)lumpFindResource((char *)D_00484828, (char *)D_00466390), 0.3f, 0.3f, 0);
                    }
                    if (player[p].equipped[4] == 0 && charAnimTest == 0 && player[p].equipped[3] == 0 &&
                        animState_007CC5C8[0].count == 1 && roll < 0xC3)
                        animAddOneShot(anim, (AnimationHeader *)lumpFindResource(**(char ***)((char *)player[p].creature + 0x24), (char *)D_004663A0), 0.3f, 0.3f, 0);
                } else {
                    if (player[p].equipped[4] == 0 && charAnimTest == 0 && player[p].equipped[3] == 0 &&
                        animState_007CC5C8[0].count == 1 && roll < 0xC3)
                        animAddOneShot(anim, (AnimationHeader *)lumpFindResource(**(char ***)((char *)player[p].creature + 0x24), (char *)D_004663A0), 0.3f, 0.3f, 0);
                }
            }
            _modelHeader *stand = (_modelHeader *)lumpFindResource((char *)D_004662F0, (char *)D_004663B0);
            _texture *standTex = (_texture *)lumpFindResource((char *)D_004662F0, (char *)D_004663C0);
            at.x = 492.0f;
            at.y = 1465.0f;
            at.z = -491.0f;
            int standRoll = -0x334;
            if (side == 2) {
                at.x = -494.0f;
                standRoll = 0x518;
            }
            matMakeYPRScale34_ReallySlow(&m, at, 0, 0, standRoll, 14.616776f);
            matRot(&m, 2, (short)player[p].f5BF0);
            modelDraw(stand, standTex, 4, pos, &m, 0, -1, 0, 0);
            playerDrawWeaponEffects__6Playerf(player[p].creature, 1.0f);
        }
    }
}

// (The light and the camera position are built with Point3's constructor: what retail's stores
// through a pointer to the first field come from.)
// Draws the inventory screens of one or two local players: the character models in front of the stage, the headers and
// marble backgrounds, and the item grids.
void inventoryFrameDraw(void)
{
    if (!inventoryLump) {
        inventoryLoad();
    } else if (inventoryDrawDelay > 0) {
        inventoryDrawDelay--;
    } else {
        Point3 light(-0.5f, -0.5f, 0.5f);
        lightSetSceneLights(light, 0x65, 0x6B, 0x4E, 0, 0x26, 0x28, 0x30, 0, 0x80);
        if (localNmPlayersAlive == 1) {
            setInventoryCamera();
            inventoryDrawPlayer(inventory[0].f34, 1, (AnimationState *)&animState_007CC5C8[inventory[0].f34], 0);
            textureDrawColor((_texture *)invHeader, 0, 0, 0, 0x80808080);
            textureDrawColor((_texture *)marble, 0, 0x69, 0, 0x80808080);
            textureDrawColor((_texture *)stage, 0x13F, 0, 0, 0x80808080);
            inventoryDraw(0);
        } else {
            if (inventory[1].f4C == 2) {
                setInventoryCamera();
                inventoryDrawPlayerColor(inventory[0].f34, 0, 0);
                inventoryDrawPlayer(inventory[0].f34, 1, (AnimationState *)&animState_007CC5C8[inventory[0].f34], 0);
                textureDrawColor((_texture *)stage, 0x13F, 0, 0, 0x80808080);
            } else {
                inventoryDrawPlayerColor(inventory[0].f34, 0, 0);
                inventoryDrawPlayerColor(inventory[1].f34, 1, 0);
                textureDrawColor((_texture *)invHeader, 0x140, 0, 0, 0x80808080);
                textureDrawColor((_texture *)marble, 0x140, 0x69, 0, 0x80808080);
            }
            if (inventory[0].f4C == 2) {
                setInventoryCamera();
                inventoryDrawPlayer(inventory[1].f34, 2, (AnimationState *)&animState_007CC5C8[inventory[1].f34], 1);
                textureDrawSuperColor((_texture *)stage, 0, 1, 0, 0x80808080, 0, 0, 0x280, 0x200, 1, 0);
            } else {
                textureDrawColor((_texture *)invHeader, 0, 0, 0, 0x80808080);
                textureDrawColor((_texture *)marble, 0, 0x69, 0, 0x80808080);
            }
            if (inventory[0].f4C != 2 && inventory[1].f4C != 2)
                textureDrawColor((_texture *)bevel, 0x13A, 0, 6, 0x80808080);
            setInventoryCamera();
            inventoryDraw(1);
            if (interfaceOn)
                inventoryDraw(0);
        }
    }
}

// Opens the inventory screens for player `p` (both when the game is not networked): the scene is dimmed and lit for the
// character, the screen's tasks are added and, when `announce` is set, the others are told that the screen was opened.
void inventoryStart(int p, int announce)
{
    Point3 dir;
    unsigned char msg[0x190];
    if (!netPlayerIsLocal(p))
        return;
    if (!netNetworkMode && DLG_SetMutex())
        return;
    interfaceOn = 1;
    engineSetBlur(0x80);
    hudClearInfoMessage();
    P_Push();
    Point3 *pd = &dir;
    pd->x = -0.5f;
    dir.y = -0.5f;
    dir.z = 0.5f;
    lightPushSceneLights(dir, 0x65, 0x6B, 0x4E, 0, 0x26, 0x28, 0x30, 0, 0x80);
    gameNoDraw = 1;
    floorDrawEnable = 0;
    objectDrawEnable = 0;
    int n = 2;
    if (netNetworkMode)
        n = 1;
    for (int i = 0; i < n; i++) {
        inventory[i].f34 = -1;
        inventory[i].f38 = p;
        inventory[i].f4C = 2;
        inventory[i].f18 = 0;
        inventory[i].f1C = 0;
        inventory[i].f24 = 0;
        inventory[i].f28 = 0;
        inventory[i].f20 = 0;
    }
    gameCam->SetMode(0);
    msgHudSetPlayerBusy(p, 1);
    player[p].f5BF0 = 0;
    if (!netNetworkMode)
        gamePause = 1;
    inventoryUnpack(p, 0, true);
    inventoryDrawDelay = 2;
    engineAddTask(inventoryFrameRun, 0x32, (char *)D_004663D0, 1);
    engineAddTask(inventoryFrameDraw, 0x32, (char *)D_004663E0, 1);
    if (announce) {
        soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484828, (char *)D_00466348), 0, 1.0f);
        PlayerGold *g = &player[p];
        int level = g->level;
        msg[0] = 9;
        msg[2] = level;
        msg[1] = p;
        netSendMessage(invMsgHandle, msg, 3);
        inventory[0].f50 = 5;
        statsScreen[0].f10 = 1;
        player[p].f0F1 = p;
        player[p].f0F2 = 0;
    }
}

// Puts `item` on the first free place of its page of player p's inventory (stackable items join the stack of an identical
// one), returning the place, or -1 when there is none (or the player already has that heart or shell). The first recall potion
// of the game (when `hint` is set, on the hard difficulty) shows a help message.
int addItemToInventory(int p, item::description *item, int hint)
{
    item::itemTableEntry *entry = item->entry;
    ItemPage *page = &((PlayerView *)&player[p])->pages[(int)entry->category];
    if (item->flags & 0x100) {
        item::description *d;
        int i;
        for (i = 0, d = page->items; i < 64; d++, i++) {
            if (d->entry != entry || page->items[i].flags != item->flags)
                continue;
            if (d->prefix != item->prefix)
                continue;
            if (d->suffix == item->suffix) {
                if (gameDifficulty == 1 && hint && !strcmp(entry->name, (char *)D_004663F0) &&
                    !scriptGetGameState((char *)D_00466400)) {
                    scriptSetGameState((char *)D_00466400, 1);
                    hudAddHelpMessage(p, textGetString((char *)D_00466418), textGetString((char *)D_00466428));
                }
                d->quantity += item->quantity;
                playerRecomputeWeight(p);
                playerGetPotionsLeft(p, 0);
                playerGetPotionsLeft(p, 1);
                return i;
            }
        }
    }
    if (!strcmp(entry->name, (char *)D_00484838) || !strcmp(item->entry->name, (char *)D_00484840)) {
        for (int i = 0; i < page->count; i++) {
            item::description *d = &page->items[i];
            if (d->entry && !strcmp(d->entry->name, item->entry->name))
                return -1;
        }
    }
    if (!page->items[page->count].entry) {
    page->items[page->count] = *item;
    if (hint && !strcmp(item->entry->name, (char *)D_004663F0) && !scriptGetGameState((char *)D_00466400)) {
        scriptSetGameState((char *)D_00466400, 1);
        hudAddHelpMessage(p, textGetString((char *)D_00466418), textGetString((char *)D_00466428));
    }
    playerGetPotionsLeft(p, 0);
    playerGetPotionsLeft(p, 1);
    page->items[page->count].pad22 = page->count;
    return page->count++;
    }
    return -1;
}

// The grid is [which][page][9 columns][75 rows] of descriptions. Takes the item `index` of a page out of player p's inventory:
// it is unequipped, the items behind it move up one place (anything worn or held that pointed at them follows), and the places
// of the inventory grid that show the page are renumbered.
void removeItemFromInventory(int p, int index, int page, int which)
{
    int i;
    PlayerGold *g = &player[p];
    ItemPage *pg = &((PlayerView *)g)->pages[page];
    int kind = pg->items[index].entry->armorKind;
    if (kind == 5 || kind == 6) {
        if (&pg->items[index] == g->equipped[5])
            g->equipped[5] = 0;
        else if (&pg->items[index] == g->equipped[6])
            g->equipped[6] = 0;
    } else if (&pg->items[index] == g->equipped[kind]) {
        g->equipped[kind] = 0;
    }
    if (g->weaponSets[g->weaponSet] == &pg->items[index]) {
        g->animSet = 5;
        resetPlayerAnimations(p);
    }
    for (int i = 0; i < 2; i++) {
        if (g->weaponSets[i] == &pg->items[index]) {
            g->weaponSets[i] = 0;
            break;
        }
    }
    for (i = index; i < pg->count - 1; i++) {
        pg->items[i] = pg->items[i + 1];
        for (int j = 0; j < 16; j++) {
            if (g->equipped[j] == &pg->items[i + 1])
                g->equipped[j] = &pg->items[i];
        }
        for (int j = 0; j < 2; j++) {
            if (g->weaponSets[j] == &pg->items[i + 1])
                g->weaponSets[j] = &pg->items[i];
            if (g->weaponSets[2] == &pg->items[i + 1])
                g->weaponSets[2] = &pg->items[i];
        }
        pg->items[i + 1].entry = 0;
    }
    if (netPlayerIsLocal(p) && interfaceOn && invGrid) {
        GridPage *grid = &((GridPage (*)[3])invGrid)[which][page];
        for (int i = 0; i < 75; i++) {
            for (int j = 0; j < 9; j++) {
                if (grid->cell[j][i].entry) {
                    for (int k = 0; k < 64; k++) {
                        if (grid->cell[j][i].compareToItem(&pg->items[k]))
                            grid->cell[j][i].pad22 = k;
                    }
                }
            }
        }
    }
    for (i = index; i < pg->count - 1; i++)
        pg->items[i].pad22--;
    for (; i < 64; i++)
        pg->items[i].entry = 0;
    pg->count--;
    playerRecomputeAbilityModifiers();
}

// Jewelry is both the last flag tested and the default: retail has the same call on both sides of the test
// (tools/fakematch_exceptions.txt).
// Drops the selected item (or part of a stack: 20 potions at a time) of the player's inventory screen on the floor
// in front of the player, with the sound of its material.
void dropItem(int p, item::description *d, int index, int drop)
{
    char name[0x40];
    InventoryState *s = &inventory[p];
    PlayerGold *g = &player[p];
    long long flags = d->flags;
    if (flags & 0x800000) {
        if ((unsigned)((unsigned char)d->entry->weaponKind - 1) < 4)
            sprintf(name, D_00466440);
        else if (flags & 0x20000000)
            sprintf(name, D_00466458);
        else
            sprintf(name, D_00466470);
    } else if (flags & 0x200000) {
        sprintf(name, D_00466488);
    } else if (flags & 0x40000) {
        if ((unsigned)((unsigned char)d->entry->weaponKind - 1) < 3)
            sprintf(name, D_004664A0);
        else if (flags & 0x20000000)
            sprintf(name, D_004664B8);
        else
            sprintf(name, D_004664D0);
    } else if (flags & 0x100000) {
        sprintf(name, D_004664E8);
    } else if (flags & 0x80000) {
        sprintf(name, D_00466500);
    } else if (flags & 0x1000000) {
        sprintf(name, D_00466518);
    } else if (flags & 0x4000000) {
        sprintf(name, D_00466530);
    } else if (flags & 0x2000000) {
        sprintf(name, D_00466530);
    } else if (flags & 0x10000000) {
        sprintf(name, D_00466530);
    } else {
        sprintf(name, D_00466530);
    }
    if (netPlayerIsLocal(p))
        soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484828, name), 0, 1.0f);
    Point3 spot;
    spot = objectFindEmptySpot(player[p].creature->pos, 0x30, 0xC, 0);
    if (g->animSet == 7)
        inventorySwitchDualWield(p, d);
    if (g->weaponSets[g->weaponSet] == d) {
        g->animSet = 5;
        resetPlayerAnimations(p);
    }
    int n;
    if (((item::description *)s->f60)->entry->armorKind == 8)
        n = ((item::description *)s->f60)->quantity < 20 ? ((item::description *)s->f60)->quantity : 20;
    else
        n = 1;
    ((item::description *)s->f60)->quantity = ((item::description *)s->f60)->quantity - n;
    ItemProp *prop = new (blockAlloc(sizeof(ItemProp))) ItemProp(spot, d, 0);
    if (prop)
        prop->contents.quantity = n;
    if (((item::description *)s->f60)->quantity <= 0) {
        removeItemFromInventory(p, index, d->entry->category, drop);
        inventorySetAnim(p, &animState_007CC5C8[p], 0);
        s->f60 = 0;
    } else {
        s->f18 = s->f70;
    }
    playerRecomputeWeight(p);
    playerRecomputeAbilityModifiers();
}

// Spends a skill point of player `p` on the feat (`type` 0) or the skill `id`, up to rank 20.
void inventoryAdjustSkill(int p, char type, long long id)
{
    PlayerGold *g = &player[p];
    if (g->skillPoints <= 0)
        return;
    if (type == 0) {
        if (playerGetFeatRank(p, id) < 20) {
            g->skillPoints--;
            givePlayerFeat(id, p, -1);
            return playerSetFeatRank(p, id, playerGetFeatRank(p, id) + 1);
        }
    } else {
        int skill = (int)id;
        if (playerGetSkillRank(p, skill) < 20) {
            g->skillPoints--;
            if (playerGetSkillRank(p, skill) <= 0) {
                if (skills[skill]->f08 == 3)
                    return playerSetSkillRank(p, skill, 1);
                return givePlayerSkill(skill, p);
            }
            playerSetSkillRank(p, skill, playerGetSkillRank(p, skill) + 1);
        }
    }
}

// FAKEMATCH: identical branches: retail tests the flag 0x2000000 and prints the same name on both sides of the test, as in dropItem
// (tools/fakematch_exceptions.txt). Exact with it; needs the owner's agreement for this function.
// Equips the item `d` of player p: refused (with a message naming the reason) when the player can not wield it; else it goes
// to its place: a weapon to the weapon set of its hand (a bow or the 6th kind: the second set; an off-hand weapon with the
// feat 0x40000 to the second slot), other items to their body slot, the previous owner of the place is displaced, the
// animation set follows the weapon, and the sound of the item's material plays unless `silent`.
void equipItem(int p, item::description *d, int silent)
{
    PlayerGold *g = &player[p];
    if (!d->entry || d->entry->armorKind == 0xF)
        return;
    int status = inventoryCheckWieldingStatus(p, d);
    if (status != 0) {
        if (netPlayerIsLocal(p))
            soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484828, (char *)D_00466560), 0, 1.0f);
        EquipMsgs msgs = *(EquipMsgs *)D_00466608;
        int second = 0;
        if (inventory[0].f38 != p)
            second = inventory[1].f38 == p;
        multiHudAddHelpMessage(p, textGetString((char *)D_00466630), textGetString(msgs.key[status]), second);
        return;
    }
    signed char hand = -1;
    if (d->entry->category == 0) {
        if (d->entry->armorKind != 8) {
    if (d->entry->weaponKind != 4 && d->entry->weaponKind != 6) {
        hand = 0;
        scriptStart((char *)D_00466660);
    } else {
        scriptStart((char *)D_00466640);
        scriptSetGameState((char *)D_00466650, 1);
        hand = 1;
    }
        }
    }
    if (d->entry->armorKind == 3) {
        hand = 0;
        if (g->weaponSets[0])
            equipItem(p, g->weaponSets[0], 0);
    }
    if (hand != -1) {
        player[p].weaponSet = hand;
        if (d->entry->category == 0) {
            for (int i = 0; i < 2; i++) {
                if (g->weaponSets[i] == d)
                    g->weaponSets[i] = 0;
            }
            if (d->entry->armorKind == 0 && playerGetFeatRank(p, 0x40000) > 0 && g->weaponSets[0] &&
                g->weaponSets[0]->entry->armorKind == 0) {
                if (g->equipped[0] != g->weaponSets[0])
                    equipItem(p, g->weaponSets[0], 0);
                g->weaponSets[2] = d;
            } else {
                g->weaponSets[hand] = d;
            }
        }
    }
    int slot = d->entry->armorKind;
    if (g->equipped[slot] != d) {
        int cat = d->entry->category;
        if (cat == 0) {
            g->animSet = d->entry->weaponKind;
            if (d->entry->armorKind == 2) {
                g->equipped[2] = 0;
                g->equipped[0] = 0;
                g->equipped[1] = 0;
                if (d->entry->weaponKind != 4 && d->entry->weaponKind != 6) {
                    g->equipped[3] = 0;
                    g->weaponSets[2] = 0;
                }
            } else if (d->entry->armorKind == 0) {
                if (g->equipped[2] && g->equipped[2]->entry->category == 0) {
                    g->equipped[2] = 0;
                    g->equipped[0] = 0;
                }
                if (playerGetFeatRank(p, 0x40000) > 0 && g->equipped[0]) {
                    slot = 1;
                    g->animSet = 7;
                    g->equipped[3] = 0;
                }
            }
            if (d->entry->armorKind != 8) {
                resetPlayerAnimations(p);
                inventorySetAnim(p, &animState_007CC5C8[p], 0);
            }
        } else if (cat == 1) {
            if (slot == 3) {
                if (g->equipped[2] && g->equipped[2]->entry->category == 0) {
                    g->equipped[2] = 0;
                    g->weaponSets[g->weaponSet] = 0;
                    g->animSet = 5;
                    resetPlayerAnimations(p);
                    inventorySetAnim(p, &animState_007CC5C8[p], 0);
                } else if (g->weaponSets[2]) {
                    g->weaponSets[2] = 0;
                    g->equipped[1] = 0;
                    g->animSet = 0;
                    resetPlayerAnimations(p);
                    inventorySetAnim(p, &animState_007CC5C8[p], 0);
                }
            }
        } else if (cat == 2) {
            if (slot == 5) {
                if (g->equipped[5] && !g->equipped[6])
                    slot = 6;
            }
        }
        g->equipped[slot] = d;
    }
    if (!silent) {
        char name[0x40];
        long long flags = d->flags;
        if (flags & 0x800000) {
            if ((unsigned char)(d->entry->weaponKind - 1) < 4)
                sprintf(name, D_00466678);
            else if (flags & 0x20000000)
                sprintf(name, D_00466690);
            else
                sprintf(name, D_004666A8);
        } else if (flags & 0x200000) {
            sprintf(name, D_004666C0);
        } else if (d->entry->armorKind == 3) {
            sprintf(name, D_004666D8);
        } else if (flags & 0x400000) {
            sprintf(name, D_004666F0);
        } else if (flags & 0x40000) {
            if ((unsigned char)(d->entry->weaponKind - 1) < 3)
                sprintf(name, D_00466708);
            else if (flags & 0x20000000)
                sprintf(name, D_00466720);
            else
                sprintf(name, D_00466738);
        } else if (flags & 0x100000) {
            sprintf(name, D_00466750);
        } else if (flags & 0x80000) {
            sprintf(name, D_00466768);
        } else if (flags & 0x1000000) {
            sprintf(name, D_00466780);
        } else if (flags & 0x4000000) {
            sprintf(name, D_00466798);
        } else if (flags & 0x2000000) {
            sprintf(name, D_00466798);
        } else {
            sprintf(name, D_00466798);
        }
        if (netPlayerIsLocal(p))
            soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484828, name), 0, 1.0f);
    }
    inventorySetAnim(p, &animState_007CC5C8[p], 0);
    playerRecomputeAbilityModifiers();
}

// Takes an item off the player (clears the place it was worn or held in) and plays the matching drop sound for its material.
void unequipItem(int p, item::description *d)
{
    char name[0x40];
    PlayerGold *g = &player[p];
    int slot = d->entry->armorKind;
    int category = d->entry->category;
    if (category == 0) {
        if (g->weaponSets[2] && slot == 0) {
            inventorySwitchDualWield(p, d);
        } else {
            if (d->entry->armorKind != 8) {
                if (g->weaponSets[g->weaponSet] == d) {
                    g->animSet = 5;
                    resetPlayerAnimations(p);
                    inventorySetAnim(p, &animState_007CC5C8[p], 0);
                }
            }
            g->equipped[slot] = 0;
            for (int i = 0; i < 2; i++) {
                if (g->weaponSets[i] == d)
                    g->weaponSets[i] = 0;
            }
        }
    } else if (category == 1) {
        g->equipped[slot] = 0;
    } else if (category == 2) {
        if (g->equipped[6] == d)
            g->equipped[6] = 0;
        else if (g->equipped[5] == d)
            g->equipped[5] = 0;
        else if (slot == 7)
            g->equipped[7] = 0;
        else if (slot == 14)
            g->equipped[14] = 0;
    }
    long long flags = d->flags;
    if (flags & 0x800000)
        sprintf(name, D_00466470);
    else if (flags & 0x200000)
        sprintf(name, D_004667B0);
    else if (d->entry->armorKind == 3)
        sprintf(name, D_004667C8);
    else if (flags & 0x400000)
        sprintf(name, D_004667E0);
    else if (flags & 0x40000)
        sprintf(name, D_004664D0);
    else if (flags & 0x100000)
        sprintf(name, D_004664E8);
    else if (flags & 0x80000)
        sprintf(name, D_00466500);
    else if (flags & 0x1000000)
        sprintf(name, D_00466518);
    else if (flags & 0x4000000)
        sprintf(name, D_00466530);
    else if (flags & 0x2000000)
        sprintf(name, D_00466530);
    else
        sprintf(name, D_00466530);
    if (netPlayerIsLocal(p))
        soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484828, name), 0, 1.0f);
    inventorySetAnim(p, &animState_007CC5C8[p], 0);
    playerRecomputeAbilityModifiers();
}

// Takes the off-hand weapon away: unequipping the main hand weapon of a pair sends the unequip message for the off-hand one,
// unequipping the off-hand one puts the player back to the one-handed animations.
void inventorySwitchDualWield(int p, item::description *d)
{
    PlayerGold *g = &player[p];
    if (d == g->weaponSets[0]) {
        g->weaponSets[0] = 0;
        g->equipped[0] = 0;
        msgEquipItem(p, g->weaponSets[2], 0);
        g->weaponSets[2] = 0;
        g->equipped[1] = 0;
    } else if (d == g->weaponSets[2]) {
        g->weaponSets[2] = 0;
        g->equipped[1] = 0;
        g->animSet = 0;
        resetPlayerAnimations(p);
        inventorySetAnim(p, &animState_007CC5C8[p], 0);
    }
}

// How many items called `name` player `p` carries, over the three inventory pages.
int queryInventoryItem(char *name, int p)
{
    int count = 0;
    PlayerGold::InventoryPage *page = &player[p].pages[0];
    for (int n = 2; n >= 0; n--, page++) {
        for (int i = 0; i < page->used; i++) {
            item::description *d = (item::description *)&page->slots[i];
            if (!strcmp(d->entry->name, name))
                count += d->quantity;
        }
    }
    return count;
}

// The loops compare against `s->f60` (re-read in the loop, which GCC hoists into copies of the first load).
// Opens the pop-up menu of the item the screen holds: a stack can be dropped (its label shows the amount), a worn item can be
// unequipped, anything else equipped or dropped.
void equipMenu(int p, int arg)
{
    PlayerGold *g = &player[p];
    InventoryState *s = &inventory[p];
    item::description *d = (item::description *)s->f60;
    int worn = 0;
    for (int i = 0; i < 16; i++) {
        if (g->equipped[i] == (item::description *)s->f60)
            worn = 1;
    }
    for (int i = 0; i < 2; i++) {
        if (g->weaponSets[i] == (item::description *)s->f60)
            worn = 1;
    }
    if (d->flags & 0x100) {
        int actions[] = {4};
        if (d->entry->armorKind == 8) {
            char *labels[] = {"Drop x 20", 0};
            if (d->quantity < 20)
                sprintf(labels[0], "Drop x %d", d->quantity);
            menuSwitch(labels, actions, p, arg);
        } else {
            char *labels[] = {"Drop", 0};
            menuSwitch(labels, actions, p, arg);
        }
        return;
    }
    if (worn) {
        char *labels[] = {"Unequip", "Drop", 0};
        int actions[] = {6, 4};
        menuSwitch(labels, actions, p, arg);
    } else {
        char *labels[] = {"Equip", "Drop", 0};
        int actions[] = {5, 4};
        menuSwitch(labels, actions, p, arg);
    }
}

// The pop-up menu of the inventory screen (equipMenu's): the labels, one per line from y 0x14D, the one under the cursor in
// the highlight colour (accept on it chooses: the screen's state becomes the label's action, 0 closing the menu), the two
// cursors swinging around it, the frame, and the back button closing the menu.
void menuSwitch(char **labels, int *actions, int p, int who)
{
    InventoryState *s = &inventory[p];
    int mid = s->f00 + s->f08 / 2;
    int chosen = -1;
    int count = 0;
    while (labels[count])
        count++;
    updateCursor(p, 0, count, 0, 0x1E, (screenStruct *)s, 1);
    for (int i = 0; i < count; i++) {
        if (s->f18 == i) {
            fontStart(defaultFont, 5, 0x80323C3C, -1);
            fontColor(0x8049616A, -1, 0);
            fontPrintCentered(mid, 0x14D + i * 0x1E, labels[i], 10000);
            fontEnd();
            if ((netLocalPad[inventory[who].f34].pressed & padAcceptButton) && s->f3C == 0.0f) {
                chosen = i;
                resetMenu((screenStruct *)s);
                s->f4C = actions[i];
            }
        } else {
            fontStart(defaultFont, 5, 0x80323C3C, -1);
            fontColor(0x80323C3C, -1, 0);
            fontPrintCentered(mid, 0x14D + i * 0x1E, labels[i], 10000);
            fontEnd();
        }
    }
    if (chosen != -1 && actions[chosen] == 0) {
        s->f18 = s->f70;
        s->f24 = s->f70 * buySellVertSpacing;
    }
    if (s->f4C != 0) {
float rate = 0.1f;
        _texture *rc = (_texture *)rcursor;
        int w = rc->width;
        textureDrawColor(rc, mid - w - (int)(sin((double)p * 1.5 + (double)((float)drawFrameNm * rate)) * 10.0) - 0x50,
                         s->f24 + 0x150, 1, 0x80808080);
        _texture *lc = (_texture *)lcursor;
        textureDrawColor(lc, mid + (int)(sin((double)p * 1.5 + (double)((float)drawFrameNm * rate)) * 10.0) + 0x50,
                         s->f24 + 0x150, 1, 0x80808080);
    }
    textureDrawBorder(s->f00 + 0x14, s->f04 + 0x118, 0x118, 0xA0, 1, 0x80808080, 0, 0, 0);
    if ((netLocalPad[inventory[who].f34].pressed & padBackButton) && !multiHelpMessageOn[p]) {
        resetMenu((screenStruct *)s);
        s->f18 = s->f70;
        s->f24 = s->f70 * buySellVertSpacing;
        s->f4C = 0;
    }
    displayAcceptBack();
}

// The "Accept / Back" help line at the bottom of the screen.
void displayAcceptBack(void)
{
    char text[0x80];
    sprintf(text, D_00466A40, padAcceptButtonFontChar, padBackButtonFontChar);
    fontStart(defaultFont, 7, 0x80464646, -1);
    fontPrintCentered(0x140, 0x1B, text, 10000);
    fontEnd();
    textureDrawColor((_texture *)lumpFindResource(D_00484888, (char *)D_00466A50), 0xC9, 0x17, 7, 0x80808080);
}

void msgInventoryGridDropItem(int a, int b, char c, int d, int e, int f, int g)
{
    unsigned char buf[0x190];
    buf[0] = 0;
    buf[1] = a;
    *(short *)(buf + 2) = d;
    *(int *)(buf + 4) = b;
    *(short *)(buf + 8) = e;
    buf[10] = c;
    buf[11] = f;
    buf[12] = g;
    netSendMessage(invMsgHandle, buf, 13);
}

int inventoryItemCheckSlot(int p, item::description *d)
{
    for (int i = 0; i < 16; i++) {
        if (d == player[p].equipped[i])
            return i;
    }
    return -100000000;
}

// Looks for the last item of player `p` whose name `name` contains; `*index` is its slot and `*page` its page, -1 and
// unchanged when there is none.
void inventoryGetItemIndex(int p, char *name, int *index, int *page)
{
    *index = -1;
    PlayerGold::InventoryPage *pg = &player[p].pages[0];
    for (int k = 0; k < 3; k++, pg++) {
        for (int i = 0; i < pg->used; i++) {
            item::description *d = (item::description *)&pg->slots[i];
            if (strstr(name, d->entry->name)) {
                *index = i;
                *page = k;
            }
        }
    }
}

// The first living local player whose pad just pressed one of `buttons`, -1 when there is none.
int inventoryPadFindButton(int buttons)
{
    for (int i = 0; i < nmPlayers; i++) {
        if (player[i].hp > 0 && netPlayerIsLocal(i) && (netLocalPad[i].pressed & buttons))
            return i;
    }
    return -1;
}

// Draws the colour tag of player `color` in column `column` of the inventory (or shop) screen.
void inventoryDrawPlayerColor(int color, int column, int shop)
{
    char *tag[4] = {(char *)D_00466B98, (char *)D_00466BA8, (char *)D_00466BB8, (char *)D_00466BD0};
    if ((unsigned)color < 4) {
        if (shop)
            textureDrawColor((_texture *)lumpFindResource((char *)D_00466BF0, tag[color]), column * 320 + 0x83, 0x15, 1,
                             0x80808080);
        else
            textureDrawColor((_texture *)lumpFindResource((char *)D_004662F0, tag[color]), column * 320 + 0x83, 0x15, 1,
                             0x80808080);
    }
}

// Loads the lumps the inventory screens share (the inventory, the icons and the hud) and looks up their textures.
void invInitSharedInterfaceTextures(void)
{
    char name[0x10];
    char name2[0x10];
    char tiny[0xA0];
    inventoryLump = lumpLoad((char *)D_004662F0);
    iconLump = lumpLoad((char *)D_00466838);
    hudLump = lumpLoad(D_00484888);
    for (int i = 0; i < 7; i++) {
        sprintf(name, D_00466848, i);
        moneyTex[i] = INV_TEX(name);
    }
    for (int i = 0; i < 7; i++) {
        sprintf(name2, D_00466858, i);
        scaleTex[i] = INV_TEX(name2);
    }
    invHeader = INV_TEX(D_00466868);
    lcursor = INV_TEX(D_00466878);
    rcursor = INV_TEX(D_00466888);
    marble = INV_TEX(D_00466898);
    bevel = INV_TEX(D_004668A8);
    stage = INV_TEX(D_004668B8);
    selectionBox[0] = INV_TEX(D_004668C8);
    selectionBox[1] = INV_TEX(D_004668D8);
    selectionBox[2] = INV_TEX(D_004668E8);
    selectionBox[3] = INV_TEX(D_004668F8);
    taskBar[0] = INV_TEX(D_00466908);
    taskBar[1] = INV_TEX(D_00466918);
    taskBar[2] = INV_TEX(D_00466928);
    taskBar[3] = INV_TEX(D_00466938);
    taskBar[4] = INV_TEX(D_00466948);
    taskBar[5] = INV_TEX(D_00466958);
    taskBar[6] = INV_TEX(D_00466970);
    taskBar[7] = INV_TEX(D_00466988);
    taskBar[8] = INV_TEX(D_004669A0);
    taskBar[9] = INV_TEX(D_004669B8);
    taskBar[10] = INV_TEX(D_004669D0);
    taskBar[11] = INV_TEX(D_004669E8);
    arrowLeft = INV_TEX(D_00466A00);
    arrowRight = INV_TEX(D_00466A10);
    for (int i = 0; i < 9; i++) {
        sprintf(tiny, D_00466A30, iconName[i]);
        tinyIcon[i] = INV_TEX(tiny);
    }
    lcursor = INV_TEX(D_00466878);
    rcursor = INV_TEX(D_00466888);
}

// Starts the idle animation of the player's
// weapon style (animSet) on `anim`, loaded from the lump of the player's character.
void inventorySetAnim(int p, AnimationState *anim, int flag)
{
    char lump[0x50];
    if (!player[p].creature)
        return;
    switch (player[p].texIndex) {
    case 1:
        strcpy(lump, "sonya2.lmp");
        break;
    case 0:
        strcpy(lump, "ragnar2.lmp");
        break;
    case 8:
        strcpy(lump, "elf_mdk.lmp");
        break;
    case 6:
        strcpy(lump, "eru_male.lmp");
        break;
    case 9:
        strcpy(lump, "elf_fdk2.lmp");
        break;
    case 5:
        strcpy(lump, "elf_fhi2.lmp");
        break;
    case 3:
        strcpy(lump, "elf_fwo2.lmp");
        break;
    case 7:
        strcpy(lump, "eru_fem.lmp");
        break;
    case 4:
        strcpy(lump, "hem_high.lmp");
        break;
    case 2:
        strcpy(lump, "elf_mwo2.lmp");
        break;
    default:
        return;
    }
    float blend = 0.3f;
    if (flag)
        blend = 0.0f;
    if (player[p].animSet == 1) {
        char *name = "dhs_idleb.anm";
        if (!animGetAnimComponent(anim, (AnimationHeader *)lumpFindResource(lump, name)))
            animAddTransitionTo(anim, (AnimationHeader *)lumpFindResource(lump, name), blend, 0x43);
    } else if (player[p].animSet == 2) {
        char *name = "dha_idleb.anm";
        if (!animGetAnimComponent(anim, (AnimationHeader *)lumpFindResource(lump, name)))
            animAddTransitionTo(anim, (AnimationHeader *)lumpFindResource(lump, name), blend, 0x43);
    } else if (player[p].animSet == 3) {
        char *name = "l_idleb.anm";
        if (!animGetAnimComponent(anim, (AnimationHeader *)lumpFindResource(lump, name)))
            animAddTransitionTo(anim, (AnimationHeader *)lumpFindResource(lump, name), blend, 0x43);
    } else if (player[p].animSet == 4) {
        char *name = "b_idleb.anm";
        if (!animGetAnimComponent(anim, (AnimationHeader *)lumpFindResource(lump, name)))
            animAddTransitionTo(anim, (AnimationHeader *)lumpFindResource(lump, name), blend, 0x43);
    } else if (player[p].animSet == 5) {
        char *name = "nw_idleb.anm";
        if (!animGetAnimComponent(anim, (AnimationHeader *)lumpFindResource(lump, name)))
            animAddTransitionTo(anim, (AnimationHeader *)lumpFindResource(lump, name), blend, 0x43);
    } else if (player[p].animSet == 7) {
        char *name = "dw_idleb.anm";
        if (!animGetAnimComponent(anim, (AnimationHeader *)lumpFindResource(lump, name)))
            animAddTransitionTo(anim, (AnimationHeader *)lumpFindResource(lump, name), blend, 0x43);
    } else {
        char *name = "ohw_idleb.anm";
        if (!animGetAnimComponent(anim, (AnimationHeader *)lumpFindResource(lump, name)))
            animAddTransitionTo(anim, (AnimationHeader *)lumpFindResource(lump, name), blend, 0x43);
    }
}

// Whether player `p` wears or wields `d`: weapons (but not ammunition) are looked for among the held items of the weapon sets,
// everything else among the worn items.
int itemEquipped(int p, item::description *d)
{
    PlayerGold *g = &player[p];
    if (!d)
        return 0;
    if (!d->entry)
        return 0;
    if (d->entry->category == 0 && d->entry->armorKind != 8) {
        for (int i = 0; i < 2; i++) {
            if (d == g->weaponSets[i])
                return 1;
        }
        if (d == g->weaponSets[2])
            return 1;
    } else {
        for (int i = 0; i < 16; i++) {
            if (g->equipped[i] == d)
                return 1;
        }
    }
    return 0;
}

// Starts the inventory screens of the two local players empty. (Indexing `inventory[i]` in an upward loop is what gets the
// counter reversed after the hoisted constants; a pointer stepped by hand loaded the counter first.)
void inventoryInit(void)
{
    memset(inventory, 0, 0x1D0);
    for (int i = 0; i < 2; i++) {
        inventory[i].f4C = 2;
        inventory[i].f08 = 0x140;
        inventory[i].f0C = 0x1C0;
        inventory[i].f00 = 0;
        inventory[i].f04 = 0;
        inventory[i].f34 = -1;
    }
}

// FAKEMATCH: identical branches: retail tests the flag 0x2000000 and prints the same name on both sides of the test, as in dropItem
// (tools/fakematch_exceptions.txt). Exact with it; needs the owner's agreement for this function.
// Drops (or gives away: `mode` 0 drops one on the floor, 1 only removes it, 2 or more silently) one item or part of a stack of
// the grid cell (col, row) of the inventory screen `screen`, for item `index` of page `page` of player p: the sound of the
// material, the weapon taken out of the hands (the second one of a dual wield first), the quantity lowered (also in the cells
// of the grid that show the same stack) and the whole item removed when nothing is left.
void inventoryGridDropItem(int p, int index, char page, int col, int row, int screen, int mode)
{
    char name[0x40];
    PlayerGold *g = &player[p];
    ItemPage *list = &((PlayerView *)&player[p])->pages[page];
    item::description *d = &list->items[index];
    if (!d->entry)
        return;
    *((char *)g->creature + 0x46A) = 0;     // a flag of the player's creature (no name yet)
    if (mode < 2) {
        long long flags = d->flags;
        if (flags & 0x800000) {
            if ((unsigned char)(d->entry->weaponKind - 1) < 4)
                sprintf(name, D_00466440);
            else if (flags & 0x20000000)
                sprintf(name, D_00466458);
            else
                sprintf(name, D_00466470);
        } else if (flags & 0x200000) {
            sprintf(name, D_004667B0);
        } else if (d->entry->armorKind == 3) {
            sprintf(name, D_004667C8);
        } else if (flags & 0x400000) {
            sprintf(name, D_004667E0);
        } else if (flags & 0x40000) {
            if ((unsigned char)(d->entry->weaponKind - 1) < 3)
                sprintf(name, D_004664A0);
            else if (flags & 0x20000000)
                sprintf(name, D_004664B8);
            else
                sprintf(name, D_004664D0);
        } else if (flags & 0x100000) {
            sprintf(name, D_004664E8);
        } else if (flags & 0x80000) {
            sprintf(name, D_00466500);
        } else if (flags & 0x1000000) {
            sprintf(name, D_00466518);
        } else if (flags & 0x4000000) {
            sprintf(name, D_00466530);
        } else if (flags & 0x2000000) {
            sprintf(name, D_00466530);
        } else {
            sprintf(name, D_00466530);
        }
        if (netPlayerIsLocal(p))
            soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484828, name), 0, 1.0f);
    }
    if (g->animSet == 7)
        inventorySwitchDualWield(p, d);
    if (g->weaponSets[g->weaponSet] == d) {
        g->animSet = 5;
        resetPlayerAnimations(p);
    }
    int n;
    if (d->entry->armorKind == 8 || strstr(d->entry->name, D_004848D0))
        n = d->quantity < 20 ? d->quantity : 20;
    else
        n = 1;
    d->quantity -= n;
    if (netPlayerIsLocal(p) && invGrid) {
        item::description (*grid)[75] = ((ItemGrid *)invGrid)[screen][(int)d->entry->category];
        for (int r = 0; r < 75; r++) {
            for (int c = 0; c < 9; c++) {
                if (grid[c][r].compareToItem(d))
                    grid[c][r].quantity -= n;
            }
        }
    }
    if (mode == 0) {
        Point3 spot;
        spot = objectFindEmptySpot(player[p].creature->pos, 0x30, 0xC, 0);
        ItemProp *prop = new (blockAlloc(0x190)) ItemProp(spot, d, 0);
        if (prop)
            prop->contents.quantity = n;
    }
    if (d->quantity <= 0) {
        int category = d->entry->category;
        if (netPlayerIsLocal(p) && invGrid) {
            GridPage *grid = &((GridPage (*)[3])invGrid)[screen][(int)d->entry->category];
            for (int r = 0; r < 75; r++) {
                for (int c = 0; c < 9; c++) {
                    if ((c != col || r != row) && grid->cell[c][r].compareToItem(d))
                        grid->cell[c][r].entry = 0;
                }
            }
            grid->cell[col][row].entry = 0;
        }
        removeItemFromInventory(p, index, category, screen);
        inventorySetAnim(p, &animState_007CC5C8[p], 0);
    }
    playerRecomputeWeight(p);
    playerRecomputeAbilityModifiers();
}

// Why player p cannot use item `d` (0 when they can): the class cannot wield that kind of weapon or armour (1), the level (2),
// an attribute (3-6) or a skill (7, 8) the item asks for is too low, or the item is made for another class (1).
int inventoryCheckWieldingStatus(int p, item::description *d)
{
    int result = 0;
    PlayerGold *g = &player[p];
    if (d->entry->category == 1) {
        if (d->flags & 0x80000) {
            result = player[p].charClass != 4;
        } else if (!strstr(d->entry->name, D_004848D8)) {
            if (player[p].charClass == 4)
                result = 1;
        }
    } else if (g->charClass == 1) {
            if (d->entry->weaponKind == 3)
                result = 1;
            if (d->entry->weaponKind == 4)
                result = 1;
            if (d->entry->flags == 8 || d->entry->flags == 4)
                result = 1;
    } else if (g->charClass == 3) {
            if (d->entry->weaponKind == 2)
                result = 1;
            if (d->entry->weaponKind == 1)
                result = 1;
            if (d->entry->weaponKind == 3)
                result = 1;
    } else if (g->charClass == 4) {
            if (d->entry->weaponKind == 2)
                result = 1;
            if (d->entry->weaponKind == 1)
                result = 1;
            if (d->entry->weaponKind == 4)
                result = 1;
            if (d->entry->flags == 8 || d->entry->flags == 4)
                result = 1;
            if (d->flags & (0x8000LL << 21))
                result = 0;
    }
    int level = g->f058;
    if (level < getAttribute(d, 0xE))
        result = 2;
    if (g->attr[0] < getAttribute(d, 0xF))
        result = 3;
    if (g->attr[1] < getAttribute(d, 0x10))
        result = 4;
    if (g->attr[2] < getAttribute(d, 0x11))
        result = 5;
    if (g->attr[3] < getAttribute(d, 0x12))
        result = 6;
    int rank = playerGetSkillRank(p, 0x3C);
    if (rank < getAttribute(d, 0x27))
        result = 7;
    rank = playerGetSkillRank(p, 0x3D);
    if (rank < getAttribute(d, 0x28))
        result = 8;
    if (getAttribute(d, 0x13)) {
        if (g->charClass != getAttribute(d, 0x13) - 1)
            result = 1;
    }
    return result;
}

// +0x30/0x40) take other registers; tried eight store orders.
// Sets up the character animation and the position of the screen of player `p` in column `screen` (the shop packs its
// grid unless it is told not to).
void inventoryUnpack(int p, int screen, bool noShop)
{
    AnimationState8 *a = &animState_007CC5C8[p];
    animInitState(a);
    inventorySetAnim(p, a, 1);
    animGlobalSync(a);
    int x = screen * 320;
    inventory[screen].f44 = x + 100.0f;
    inventory[screen].f48 = 200.0f;
    inventory[screen].f00 = x;
    inventory[screen].f4C = 0;
    inventory[screen].f34 = p;
    inventory[screen].f38 = p;
    statsScreen[screen].f34 = p;
    if (!noShop)
        shopUnpackToGrid(p, screen, 0);
}

// Quest items (flag bit 39) are shared: the other players lose the ones they hold on the third page, then get a copy of each
// one player `p` holds there.
void inventorySyncQuestItems(int p)
{
    for (int i = 0; i < nmPlayers; i++) {
        if (i != p) {
            PlayerView *other = (PlayerView *)&player[i];
            ItemPage *l = &other->pages[2];
            ItemPage *m = &((PlayerView *)&player[p])->pages[2];
            for (int j = 0; j < l->count; j++) {
                if (l->items[j].flags & (1LL << 39)) {
                    removeItemFromInventory(i, j, 2, 0);
                    j--;
                }
            }
            for (int j = 0; j < m->count; j++) {
                if (m->items[j].flags & (1LL << 39))
                    addItemToInventory(i, &m->items[j], 1);
            }
        }
    }
}

// Closes the inventory screens: the scene is restored (lights, particles, camera), the screen's tasks and resources are
// released (the body of inventoryUnload, inlined), every local player's weapon is announced and the game is released.
void invShutDown(int)
{
    if (!interfaceOn)
        return;
    lightPopSceneLights();
    P_Pop();
    gameCam->SetMode(1);
    engineRemoveTask(inventoryFrameRun);
    int state = inventoryLoadState;
    if (state != 0 && state != 2) {
        do {
            cdWait();
            inventoryLoad();
            state = inventoryLoadState;
        } while (state != 2);
    }
    textureReleaseCacheBuffer();
    if (inventoryLump) {
        lumpUnload(inventoryLump);
        inventoryLump = 0;
    }
    invGrid = 0;
    shopGrid = 0;
    inventoryLoadState = 0;
    coreStartLoading();
    engineRemoveTask(inventoryFrameDraw);
    msgHudSetPlayerBusy(netGetLocalPlayerNm(0), 0);
    for (int i = 0; i < 2; i++) {
        if (netPlayerIsLocal(inventory[i].f38)) {
            unsigned char msg[0x190];
            PlayerGold *g = &player[inventory[i].f38];
            int set = g->weaponSet;
            item::description *weapon = g->weaponSets[set];
            int kind = 5;
            if (weapon) {
                if (g->equipped[1] && set == 0)
                    kind = 7;
                else
                    kind = weapon->entry->weaponKind;
            }
            invWriteWeaponMsg(msg, inventory[i].f38, kind);
            netSendMessage(invMsgHandle, msg, 3);
        }
    }
    if (!netNetworkMode)
        DLG_ForceMutexRelease();
    gameControlPaused = 60;
    gameNoDraw = 0;
    floorDrawEnable = 1;
    objectDrawEnable = 1;
    gamePause = 0;
    engineSetBlur(0x80);
    interfaceOn = 0;
}

// The animations of the characters on the inventory screen, and the particles of the unit.
#include "particle.h"
AnimationState8 animState_007CC5C8[4];
extern ParticleDef torchParticle asm("torchParticle_007CC9E8");
ParticleDef torchParticle(238, 210, 100, 180, 105, 63, 4, 0, 30.0f, 5.0f, 0.95f, 2, 1, 0, 0);
extern ParticleDef heatParticle asm("heatParticle_007CCA38");
ParticleDef heatParticle(5, 128, 128, 402, 128, 128, 128, -68, 38.0f, 34.0f, 0.0f, 2, 3, 0, 0);
