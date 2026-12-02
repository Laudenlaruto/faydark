// main/convertPointersToIndicies (the memory card code)
#include "net.h"
#include "netlobby.h"

extern char ramSlot[0xB29C8];       // the saved game being built in RAM: header, then camera/jump gate parts, then players
int jumpGateSaveFootPrint(void);
void convertPointersToIndicies(int);

struct McDirEntry {             // MCA_DirContents: the memory card's directory, 0x40 bytes per save
    char pad00[9];
    unsigned char sec, min, hour, day, month;   // 0x09: the save's time stamp
    unsigned short year;        // 0x0E
    char pad10[0x30];
};
extern McDirEntry MCA_DirContents[];

// Whether directory entry a is at least as recent as b (compares year, month, day, then hour/min/sec as one number).
int moreRecent(int a, int b)
{
    McDirEntry *x = &MCA_DirContents[a];
    McDirEntry *y = &MCA_DirContents[b];
    unsigned int ka, kb;
    if (x->year < y->year)
        return 0;
    if (y->year < x->year)
        return 1;
    if (x->month < y->month)
        return 0;
    if (y->month < x->month)
        return 1;
    if (x->day < y->day)
        return 0;
    if (y->day < x->day)
        return 1;
    ka = (x->hour << 16) | (x->min << 8) | x->sec;
    kb = (y->hour << 16) | (y->min << 8) | y->sec;
    if (ka < kb)
        return 0;
    return 1;
}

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
