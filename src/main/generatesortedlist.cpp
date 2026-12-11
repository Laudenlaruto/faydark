// generateSortedListAndInfoHeaders (unit main/generateSortedListAndInfoHeaders): orders the card's slot saves by date (newest
// first, at most 10) into sortedDir and reads each one's header and players.
struct DirEntry {
    char pad00[0x20];
    char name[0x20];
};

struct playerStruct;
extern DirEntry MCA_DirContents[];
extern DirEntry sortedDir[];
extern char slotInfoHeaders[][0x70];
extern int sortedPlayerRace[][4];
extern int sortedDirCount;
extern int MCA_LastDirCount;
extern char D_00485AE8[];

extern "C" char *strstr(const char *a, const char *b);
int moreRecent(int a, int b);
int MCA_Cmd(int a, int b, int c, int d);
void loadPlayerInfo(int n, int *words, playerStruct *players);

#ifdef NONMATCHING
// NONMATCHING: 146/148 identical; only the register of the final loop's slt differs (retail v0, ours v1 because the next
// iteration's order[i] load already holds v1). Left for the permuter.
void generateSortedListAndInfoHeaders(void)
{
    int order[64];
    int count = 0;
    int i, j, k;

    for (i = 0; i < MCA_LastDirCount; i++) {
        if (strstr(MCA_DirContents[i].name, D_00485AE8)) {
            for (j = 0; j < count && !moreRecent(i, order[j]); j++)
                ;
            for (k = count; k > j; k--)
                order[k] = order[k - 1];
            order[j] = i;
            count++;
        }
    }
    if (count > 10)
        count = 10;
    for (i = 0; i < count; i++) {
        sortedDir[i] = MCA_DirContents[order[i]];
        MCA_Cmd(0, (int)sortedDir[i].name, 1, 0);
        MCA_Cmd(3, (int)slotInfoHeaders[i], 0x70, 0);
        loadPlayerInfo(2, sortedPlayerRace[i], 0);
        MCA_Cmd(1, 0, 0, 0);
    }
    sortedDirCount = count;
}
#endif
