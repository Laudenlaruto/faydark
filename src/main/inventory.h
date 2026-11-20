// The inventory screen (unit main/inventoryLoad), as far as the code decompiled so far reads it.
#ifndef INVENTORY_H
#define INVENTORY_H

// The state of one player's inventory screen (0x74 bytes), indexed by player.
struct InventoryState {
    char pad00[0x18];
    int f18;                    // 0x18: cleared by inventoryReset
    char pad1C[0x24 - 0x1C];
    int f24;                    // 0x24: cleared by inventoryReset
    char pad28[0x74 - 0x28];
};

extern InventoryState inventory[];
extern int nmPlayers;
extern int localNmPlayersAlive;
extern void *inventoryLump;             // the loaded inventory resources; 0 when the screen is not loaded
extern int inventoryDrawDelay;          // frames to wait before the screen is first run
extern char interfaceOn;

extern int inventoryLoadState;          // 0: not loaded, 2: loaded, else loading
extern void *invGrid;                   // the inventory's item grid, while the screen is loaded
extern void *shopGrid;

void inventoryRun(int player);
void inventoryLoad(void);
void textureReleaseCacheBuffer(void);
void coreStartLoading(void);
int queryInventoryItem(char *name, int player);

#endif
