// Unit main/ShopDaemon.
#include "resource.h"
#include "net.h"
#include "item.h"
#include "netlobby.h"
#include "inventory.h"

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
