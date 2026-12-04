// Unit main/Line: the "game lines" (polylines placed in the level editor).

struct Line {
    int f00;
    int count;                          // 0x04: number of points
    int closed;                         // 0x08
    char pad0C[4];
    float length;                       // 0x10: total length
    char *points;                       // 0x14: 0x40 bytes a point
};

extern Line *gameLines[];
extern int gameLineCount;

// Adds `line` to the table.
void gameLineAdd(Line *line)
{
    int *p = &gameLineCount;
    int n = *p;
    int next = n + 1;
    gameLines[n] = line;
    *p = next;
}

// The length of line `i`.
float gameLineGetLineLen(int i)
{
    return gameLines[i]->length;
}

// Point `n` (wrapped) of line `i`.
char *gameLineGetVert(int i, int n)
{
    Line *l = gameLines[i];
    return l->points + (n % l->count) * 64;
}
