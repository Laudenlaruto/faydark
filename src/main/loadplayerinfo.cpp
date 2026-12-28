// loadPlayerInfo (unit main/convertPointersToIndicies), on its own: reads the header and each player slot (or just their
// leading word) from the memory card file.
struct playerStruct;
class Camera {
public:
    int GetSaveFootPrint();
};
extern Camera *gameCam;
extern char importInfoHeader[];
int jumpGateSaveFootPrint(void);
void MCA_Cmd(int a, int b, int c, int d);

// NONMATCHING: 17 of 76 rows differ, 4 instructions short: retail adds 23900 from a saved register and then takes 4 off the relative seek
// (addu, addiu -4), which every form written here folds to one addiu of 23896.
#ifdef NONMATCHING
void loadPlayerInfo(int n, int *words, playerStruct *players)
{
    if (words == 0) {
        MCA_Cmd(2, 0, 0, 0);
        MCA_Cmd(3, (int)importInfoHeader, 0x70, 0);
    }
    MCA_Cmd(2, gameCam->GetSaveFootPrint() + jumpGateSaveFootPrint() + 0x1078, 0, 0);
    if (n > 0) {
        int *w = words;
        int seek = 0x62;
        char *p = (char *)players;
        do {
            if (words == 0) {
                MCA_Cmd(2, 0xE, 1, 0);
                MCA_Cmd(3, (int)p, 0x5DB0, 0);
            } else {
                MCA_Cmd(2, seek, 1, 0);
                MCA_Cmd(3, (int)w, 4, 0);
            }
            n--;
            seek = (seek + 23900) - 4;
            w++;
            p += 0x5DB0;
        } while (n != 0);
    }
}
#endif
