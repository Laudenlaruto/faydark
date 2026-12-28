// updateRamSlot (unit main/convertPointersToIndicies): snapshots the running game into the RAM slot: the info header, the camera, the
// jump gates, the level seeds, every player and the script game state, then the level entities.
#define CAMERA_METHODS
#include "net.h"

struct ActLevel {
    char *name;
    int size;
};
struct InfoHeader {             // the start of a save
    char name[0x14];
    char sub[0x50];
    int playSeconds;            // 0x64
    short playerBytes;          // 0x68: the size of a player's record
    short players;              // 0x6A
    signed char difficulty;     // 0x6C
    signed char f6D;            // 0x6D
    short checksum;             // 0x6E
};
struct Hdr2 {
    signed char a, b;
};
struct __attribute__((packed)) Hdr12 {
    float x, y, z;
};
struct Seeds {
    char b[0x1000];
};
struct PBlob {
    char b[0x5DB0];
};

extern char ramSlot[];
extern Seeds levelSeeds;
extern PBlob tempPlayerStruct[];
extern int actCount;
extern int actLevelCount[];
extern ActLevel *allActs[];
extern char levelName[];
extern Camera *gameCam;
extern int gameAutoMapMode;
extern int curPlaySeconds;
extern unsigned char gameOver;
extern int validLocalPlayer;
extern "C" int strncmp(const char *, const char *, unsigned int);
extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" char *strcpy(char *, const char *);
extern "C" unsigned int strlen(const char *);
int jumpGateSave(char *p);
void convertPointersToIndicies(int p);
int netPlayerIsLocal(int i);
void gameGetFullLevelName(char *buf);
char *scriptGameStateEntry(int i, int *v);
void MC_SaveLevelEntities(char *name);

// The act whose level list holds the level name, or -1.
static inline int nameToAct(char *name)
{
    int i, j;
    for (i = 0; i < actCount; i++) {
        for (j = 0; j < actLevelCount[i]; j++) {
            if (strncmp(allActs[i][j].name, name, strlen(allActs[i][j].name)) == 0)
                goto done;
        }
    }
done:
    return i != actCount ? i : -1;
}

void updateRamSlot(int a, int b)
{
    char name[0x100];
    int value;
    int i;
    if (gameOver)
        strcpy(name, "gameComplete");
    else
        gameGetFullLevelName(name);
    if (nameToAct(name) == -1)
        return;
    char *base = ramSlot;
    char *p = base;
    InfoHeader *h = (InfoHeader *)p;
    if (gameOver)
        strcpy(h->name, "gameComplete");
    else
        strcpy(h->name, levelName + 0x51);
    strcpy(h->sub, levelName + 0xA1);
    h->playSeconds = curPlaySeconds;
    h->players = b ? 1 : nmPlayers;
    h->f6D = a;
    h->difficulty = gameDifficulty;
    h->playerBytes = sizeof(PBlob);
    p += sizeof(InfoHeader);
    p += gameCam->Save(p);
    p += jumpGateSave(p);
    *(Seeds *)p = levelSeeds;
    p += sizeof(Seeds);
    memcpy(p, &gameAutoMapMode, 4);
    p += 4;
    if (b) {
        int count = 1;
        memcpy(p, &count, 4);
        p += 4;
        for (i = 0; i < nmPlayers; i++)
            if (netPlayerIsLocal(i))
                break;
        convertPointersToIndicies(i);
        *(Hdr2 *)p = *(Hdr2 *)&player[i].creature->heading;
        p += 2;
        *(Hdr12 *)p = *(Hdr12 *)&player[i].creature->pos;
        p += 12;
        *(PBlob *)p = tempPlayerStruct[i];
        p += sizeof(PBlob);
        for (i = 1; i < 4; i++) {
            p += 2;
            p += 12;
            p += sizeof(PBlob);
        }
    } else {
        memcpy(p, &nmPlayers, 4);
        p += 4;
        for (i = 0; i < 4; i++) {
            if (i < nmPlayers) {
                convertPointersToIndicies(i);
                if (player[i].creature) {
                    *(Hdr2 *)p = *(Hdr2 *)&player[i].creature->heading;
                    p += 2;
                    *(Hdr12 *)p = *(Hdr12 *)&player[i].creature->pos;
                    p += 12;
                } else {
                    // A dead player is saved where somebody still stands.
                    int who = validLocalPlayer;
                    if (who < 0 || !player[who].creature) {
                        for (int k = 0; k < nmPlayers; k++) {
                            if (player[k].creature) {
                                who = k;
                                break;
                            }
                        }
                    }
                    *(Hdr2 *)p = *(Hdr2 *)&player[who].creature->heading;
                    p += 2;
                    *(Hdr12 *)p = *(Hdr12 *)&player[who].creature->pos;
                    p += 12;
                }
                *(PBlob *)p = tempPlayerStruct[i];
                p += sizeof(PBlob);
            } else {
                p += 2;
                p += 12;
                p += sizeof(PBlob);
            }
        }
    }
    while ((p - base) & 3)
        p++;
    i = 0;
    char *entry;
    do {
        entry = scriptGameStateEntry(i++, &value);
        if (entry) {
            strcpy(p, entry);
            *(int *)(p + 0x20) = value;
            p += 0x24;
        }
    } while (entry);
    MC_SaveLevelEntities(name);
}
