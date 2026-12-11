// MC_SaveCheckPoint (unit main/convertPointersToIndicies), on its own: saves the game to the RAM slot at a check point when a
// player is alive, and records where each player stands as the spawn point.
#include "net.h"

struct ActLevel {
    char *name;
    int size;
};
extern int actLevelCount[];
extern ActLevel *allActs[];
extern int actCount;
extern int curAct;
extern int MC_CheckPointAge;
extern int playersAlive[4];
extern Point3 MC_SpawnPoint[];
extern char D_00474CF0[];
extern char D_00485A18[];
extern "C" int strcmp(const char *, const char *);
extern "C" int strncmp(const char *, const char *, unsigned int);
extern "C" unsigned int strlen(const char *);
void gameGetFullLevelName(char *buf);
int MC_HasThisLevelBeenSaved(void);
unsigned short *getLongLevelName(char *name);
unsigned short *textGetString(char *name);
void updateRamSlot(int a, int b);

#ifdef NONMATCHING
// NONMATCHING draft, 143/197 aligned (0x314 vs 0x30c): the alive scan and prologue match; in the act search retail keeps the
// act count in a1 and the outer index/offset in s5/s4 with the list base in s8 (we use a0 and swap s7/s8), and spills b before a.
void MC_SaveCheckPoint(int a, int b, int c)
{
    char buf[0x100];
    int i, j, alive = 0;
    for (int k = 0; k < nmPlayers; k++) {
        Creature *cr = player[k].creature;
        if (cr && !(cr->flags & 8) && player[k].hp > 0.0f)
            alive = 1;
    }
    if (!alive)
        return;
    if (curAct != -1) {
        int act;
        gameGetFullLevelName(buf);
        for (i = 0; i < actCount; i++) {
            for (j = 0; j < actLevelCount[i]; j++) {
                char *s = allActs[i][j].name;
                if (strncmp(allActs[i][j].name, buf, strlen(s)) == 0)
                    goto done;
            }
        }
    done:
        act = (i != actCount) ? i : -1;
        if (act == -1) {
            hudSetInfoMessage(textGetString(D_00474CF0), 0xB4, -1, 0);
            return;
        }
        if (strcmp(allActs[act][0].name, buf) == 0 && !MC_HasThisLevelBeenSaved()) {
            // first level of the act, not saved yet: save quietly
        } else if (strcmp(buf, D_00485A18) != 0) {
            if (b != 0)
                hudSetInfoMessage(getLongLevelName(buf), 0xB4, -1, 0);
            else
                hudSetInfoMessage(textGetString(D_00474CF0), 0xB4, -1, 0);
        }
    }
    updateRamSlot(a, 0);
    MC_CheckPointAge = 0;
    for (i = 0; i < nmPlayers; i++) {
        Creature *cr = player[i].creature;
        if (cr)
            MC_SpawnPoint[i] = cr->pos;
        else
            MC_SpawnPoint[playersAlive[0]] = player[playersAlive[0]].creature->pos;
    }
}
#endif
