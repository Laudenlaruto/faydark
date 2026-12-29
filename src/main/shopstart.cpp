// main/shopDaemon's shopStart, in a file of its own.
#ifdef NONMATCHING
#include "resource.h"
#include "net.h"
#include "item.h"
#include "inventory.h"
#include "gameobject.h"
#include "animationstate.h"

extern int gameNoDraw;
extern int gamePause;
extern int drawFrameNm;
extern int startFrame;
extern int shopRunning, shopIntro;
extern int waitingForStreamSpool;
extern char objectDrawEnable;
extern char floorDrawEnable;
extern int shopDisableMouse[2];
extern int shopMouseDecay[2];
extern item::list shopList[3];          // the shop's three item lists
extern InventoryState shop[];           // each player's shop screen
extern void *coins, *shopTick;          // the shop's two sounds
extern AnimationState *animStatePtr;
extern AnimationState animState_007CCAD8;
extern char *healthPotion[9] asm("healthPotion.1093");  // the names of the healing potions, three strengths for each difficulty
extern char *manaPotion[9] asm("manaPotion.1092");      // and of the potions for the energy

void *lumpFindResource(char *lump, char *name);
int netPlayerIsLocal(int p);
int netGetLocalPlayerNm(int i);
int playerNetDead(void);
void msgHudSetPlayerBusy(char player, char busy);
void hudClearInfoMessage(void);
int engineTaskActive(char *name);
void engineSetBlur(int amount);
void shopFrame(void);

struct ItemPage {               // a list of the shop: the items and how many there are
    item::description items[64];
    int count;                  // 0x1200
    int pad;
};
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

// Draft, about 693 of 736, same size: left are the registers of the first list's count and of the count in the second list's loop, and the
// order of the start values of the last loop (retail keeps 447 and 1 behind the counters, so its loop was longer before the loop pass).
// Opens the shop for player `p`. With `stock` set its lists are filled instead, for a party of `level`: arrows and the special
// potions, then random weapons, armour and other goods whose value grows with the difficulty and the place in the list; the
// first list is then sorted, the dearest first.
void shopStart(int p, int stock, int level)
{
    if (stock == 0 && netPlayerIsLocal(p) != 0)
        interfaceOn = 1;
    float scale = 0.0f;
    float base = 0.0f;
    if (stock != 0) {
        lumpLoad("shop.lmp");
        scale = (float)level * 2.0f * (float)gameDifficulty;
        base = (float)(gameDifficulty - 1) * 7.0f;
        int n, tries;
        {
            ItemPage *list = (ItemPage *)&shopList[0];
            list->count = 0;
            tries = 0;
            n = 0;
            item::create("arrows", &list->items[list->count++], -1, 0);
            item::create("firepotion", &list->items[list->count++], -1, 0);
            item::create("explodingpotion", &list->items[list->count++], -1, 0);
            item::create("gaspotion", &list->items[list->count++], -1, 0);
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
            item::create("recallpotion", &list->items[list->count++], -1, 0);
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
        if (engineTaskActive("pauseMenu"))
            gameCam->Push();
        else
            gameCam->SetMode(0);
        engineSetBlur(0x80);
        waitingForStreamSpool = 0;
        coins = lumpFindResource("shop.lmp", "coins.vag");
        shopTick = lumpFindResource("shop.lmp", "shoptick.vag");
        for (int i = 0; i < 2; i++) {
            ((ShopState *)inventory)[i].f50 = 0;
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
        engineAddTask(shopFrame, 0x32, "shop", 1);
    }
}
#endif
