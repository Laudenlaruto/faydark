// Unit main/Line: the "game lines" (polylines placed in the level editor).

struct Line {
    char *name;                         // 0x00
    int count;                         // 0x04: number of points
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

extern "C" int strcasecmp(const char *, const char *);

// The index of the line called `name`, -1 for none.
int gameLineGet(char *name)
{
    int i = 0;
    if (gameLineCount > 0) {
        Line **p = gameLines;
        do {
            Line *l = *p++;
            if (strcasecmp(l->name, name) == 0)
                return i;
            i++;
        } while (i < gameLineCount);
    }
    return -1;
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

struct Point3;
extern "C" void *memset(void *, int, unsigned int);

// Where a critter has got to along a line: 0x38 bytes.
struct gameLinePathState {
    Point3 *start;                      // 0x00
    char pad04[0x10];
    char *path;                         // 0x14
    char pad18[4];
    int f1C;                            // 0x1C
    int f20;                            // 0x20
    char pad24[0x38 - 0x24];
};

// Starts following the line `path` from `start`.
void gameLineInitPathState(gameLinePathState *s, char *path, Point3 *start)
{
    memset(s, 0, 0x38);
    s->start = start;
    s->path = path;
    s->f20 = -1;
    s->f1C = -1;
}
