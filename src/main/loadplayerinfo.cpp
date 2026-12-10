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
int MCA_Cmd(int a, int b, int c, int d);

// NONMATCHING draft, 59/76 aligned: retail frame is 64 (ours 48), keeps 23900 in a register and swaps which args sit in s1/s2.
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
