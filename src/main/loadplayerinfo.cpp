// loadPlayerInfo (unit main/convertPointersToIndicies), on its own: reads the header and each player slot (or just their
// leading word) from the memory card file.
struct playerStruct {
    char pad000[0x54];
    int texIndex;               // 0x54
    char pad058[0x5DB0 - 0x58];
};
class Camera {
public:
    int GetSaveFootPrint();
};
extern Camera *gameCam;
extern char importInfoHeader[];
int jumpGateSaveFootPrint(void);
void MCA_Cmd(int a, int b, int c, int d);

// How many bytes there are from one address to another.
static inline int bytesBetween(void *from, void *to)
{
    return (char *)to - (char *)from;
}

// When only the armour texture words are wanted, each seek grows by the bytes from the end of one word to the next player's.
void loadPlayerInfo(int n, int *words, playerStruct *players)
{
    if (words == 0) {
        MCA_Cmd(2, 0, 0, 0);
        MCA_Cmd(3, (int)importInfoHeader, 0x70, 0);
    }
    MCA_Cmd(2, gameCam->GetSaveFootPrint() + jumpGateSaveFootPrint() + 0x1078, 0, 0);
    for (int i = 0; i < n; i++) {
        if (words == 0) {
            MCA_Cmd(2, 0xE, 1, 0);
            MCA_Cmd(3, (int)&players[i], sizeof(playerStruct), 0);
        } else {
            MCA_Cmd(2, 0xE + 0x54 + i * (bytesBetween(&players->texIndex, &players[1]) - 4), 1, 0);
            MCA_Cmd(3, (int)&words[i], 4, 0);
        }
    }
}
