// The inventory screen (unit main/inventoryLoad), as far as the code decompiled so far reads it.
#ifndef INVENTORY_H
#define INVENTORY_H

// The state of one player's inventory screen (0x74 bytes), indexed by player.
struct InventoryState {
    int f00;                    // 0x00
    int f04;                    // 0x04
    int f08;                    // 0x08: 0x140 at start
    int f0C;                    // 0x0C: 0x1C0 at start
    char f10;                   // 0x10: set on the stats screen when an inventory screen is left (inventoryExit)
    char pad11[0x14 - 0x11];
    int f14;                    // 0x14: the direction a screen's cursor is moving in (shop getMoveDir: 1, -1, 4 or 2, 0 at rest)
    int f18;                    // 0x18: cleared by inventoryReset
    int f1C;                    // 0x1C: cleared when the screen is opened (inventoryStart)
    int f20;                    // 0x20: likewise
    int f24;                    // 0x24: cleared by inventoryReset
    int f28;                    // 0x28: cleared when the screen is opened
#ifdef INVENTORY_STONE
    int f2C;                    // 0x2C: the cursor blends to its new place while set (shop updateCursor)
#else
    char pad2C[0x30 - 0x2C];
#endif
    int f30;                    // 0x30: a sub-menu is open (the back button closes it first)
    int f34;                   // 0x34: the player this screen belongs to (-1 at start)
    int f38;                    // 0x38: the player again (inventoryUnpack)
    float f3C;                  // 0x3C: the cursor's progress along its move (shop updateCursor), cleared when a screen is left
    float f40;                  // 0x40: cleared when a player picks another player's screen (shopRun)
    float f44;                  // 0x44: x of the screen's anchor (inventoryUnpack: the screen's column * 320 + 100)
    float f48;                  // 0x48: y of the anchor (200)
    int f4C;                    // 0x4C: 2 at start
    int f50;                    // 0x50: 5 when the screen is left for the next one (inventoryExit)
#ifdef INVENTORY_STONE          // shopgrid.cpp, shopdaemon.cpp
    int f54;                    // 0x54: the row the shop's menu goes back to (shopInventoryGridRun)
#else
    char pad54[0x58 - 0x54];
#endif
    int f58;                    // 0x58: 1 while the help text is shown (the back button closes it first)
    char pad5C[4];
    void *f60;                  // 0x60: the item the screen has picked up (item::description *)
#ifdef INVENTORY_STONE
    item::description *f64;     // 0x64: the stone that is to be worked into another item (shopInventoryGridRun)
    int f68;                    // 0x68: the column of the stone in the grid
    int f6C;                    // 0x6C: and its row
#else
    char pad64[0x70 - 0x64];
#endif
    int f70;                    // 0x70
};

struct playerStruct;            // PlayerGold (net.h defines it)
struct screenStruct : InventoryState {};    // InventoryState under the name retail's mangled functions give it (the shop and stats
                                            // screens share its start)

extern InventoryState inventory[];
extern InventoryState statsScreen[];
extern int nmPlayers;
extern int localNmPlayersAlive;
extern void *inventoryLump;             // the loaded inventory resources; 0 when the screen is not loaded
extern int inventoryDrawDelay;          // frames to wait before the screen is first run
extern char interfaceOn;

extern int inventoryLoadState;          // 0: not loaded, 2: loaded, else loading
extern void *invGrid;                   // the inventory's item grid, while the screen is loaded
extern void *shopGrid;

void inventoryRun(int player);
void inventoryExit(int screen, int p, int last);
void msgInventoryExit(int screen, int p, int last);
int inventoryPadFindButton(int buttons);
void inventoryUnpack(int p, int screen, bool noShop);
void invShutDown(int);
int inventoryLoad(void);
void textureReleaseCacheBuffer(void);
void coreStartLoading(void);
int queryInventoryItem(char *name, int player);
void removeItemFromInventory(int player, int index, int page, int drop);
int addItemToInventory(int player, item::description *item, int page);

#endif
