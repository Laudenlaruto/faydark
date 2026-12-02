// main/convertPointersToIndicies (the memory card code)
#include "net.h"
#include "netlobby.h"

extern char ramSlot[0xB29C8];       // the saved game being built in RAM: header, then camera/jump gate parts, then players
int jumpGateSaveFootPrint(void);
void convertPointersToIndicies(int);

// Starts player p from its packed entry (41 bytes each: name, class, look bytes) and converts the pointers of the save.
void MC_BuildPackedPlayer(playerEntry *e, int p)
{
    char *q = (char *)(p * 0x29 + (int)e);
    playerInit(p, q[0x20], q, q[0x21], q[0x22], q[0x24], q[0x23], q + 0x25);
    convertPointersToIndicies(p);
}

// Sets the number of players the RAM slot holds (in its header and again in the player table after the camera's and
// jump gates' parts of the save).
void MC_SetRamNmPlayers(int n)
{
    char *p = ramSlot;
    *(unsigned short *)(p + 0x6A) = n;
    p += 0x70;
    p = gameCam->GetSaveFootPrint() + p;
    p += jumpGateSaveFootPrint();
    MC_ByteCopy(p + 0x1004, &n, 4);
}

// The RAM slot's saved player i (of 4), or 0 when i is out of range.
PlayerGold *MC_GetRamPlayerPtr(int i)
{
    char *p = ramSlot + 0x70;
    p = gameCam->GetSaveFootPrint() + p;
    p += jumpGateSaveFootPrint();
    p += 0x1008;
    for (int k = 0; k < 4; k++) {
        p += 0xE;
        if (k == i)
            return (PlayerGold *)p;
        p += 0x5DB0;
    }
    return 0;
}
