// Unit main/inventoryLoad: the inventory screen (loading, running, equipping and dropping items).
#include "resource.h"
#include "net.h"
#include "item.h"
#include "pad.h"
#include "netlobby.h"
#include "inventory.h"

extern const char D_00466A40[];         // "%cAccept %cBack"
extern const char D_00466A50[];         // "menulong.tex"
extern char D_00484888[];               // "hud.lmp"
extern struct pad netLocalPad[4];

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

// The first living local player whose pad just pressed one of `buttons`, -1 when there is none.
int inventoryPadFindButton(int buttons)
{
    for (int i = 0; i < nmPlayers; i++) {
        if (player[i].hp > 0 && netPlayerIsLocal(i) && (netLocalPad[i].pressed & buttons))
            return i;
    }
    return -1;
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
