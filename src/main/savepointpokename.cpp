// Savepoint::msg_getPokeName (unit main/Container), on its own: the shared Savepoint declaration is not usable standalone.
extern int nmPlayers;
extern int nmPlayersAlive;
extern int MC_CheckPointAge;
extern char netNetworkMode;
extern char D_00470728[];
extern char D_00470738[];
extern char D_00470748[];
extern char D_00470760[];
extern char D_00470770[];
int MC_Busy(void);
int gameCheckNoSaveZone(void);
void hudSetInfoMessage(unsigned short *text, int frames, int slot, char flag);
char *textGetString(char *key);
void ustrcpy(unsigned short *dst, unsigned short *src);

struct PlayerObject {
    char pad000[0x530];
    int dead;                   // 0x530
};

struct PlayerSlot {
    char pad000[0x5570];
    PlayerObject *obj;          // 0x5570
    char pad5574[0x5DB0 - 0x5574];
};
extern PlayerSlot player[];

class Savepoint {
public:
    char pad000[0xC7];
    signed char fC7;            // 0xC7
    int msg_getPokeName(unsigned short *out, int who);
};

int Savepoint::msg_getPokeName(unsigned short *out, int who)
{
    int i;
    if (MC_Busy())
        return 0;
    if (gameCheckNoSaveZone()) {
        for (i = 0; i < nmPlayers; i++) {
            if (player[i].obj && player[i].obj->dead)
                break;
        }
        if (i == nmPlayersAlive)
            hudSetInfoMessage((unsigned short *)textGetString(D_00470728), 180, -1, 0);
        else
            hudSetInfoMessage((unsigned short *)textGetString(D_00470738), 180, -1, 0);
        return 0;
    }
    if (netNetworkMode) {
        if (MC_CheckPointAge >= 0x709 && fC7 == -1) {
            ustrcpy(out, (unsigned short *)textGetString(D_00470748));
        } else {
            unsigned short *t = (unsigned short *)textGetString(D_00470760);
            ustrcpy(out, t);
        }
        return 1;
    }
    ustrcpy(out, (unsigned short *)textGetString(D_00470770));
    return 1;
}
