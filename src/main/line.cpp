// Unit main/Line: the "game lines" (polylines placed in the level editor).

struct Point3 {
    float x, y, z;
};

void *blockAlloc(int size);
void blockFree(void *p);
void operator delete(void *p);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

struct Line {
    Line(Point3 at, short heading, char **tags);
    ~Line();
    void operator delete(void *p) { blockFree(p); }
    char *name;                        // 0x00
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

// Deletes every line of the table.
void gameLineClear(void)
{
    int i = 0;
    if (gameLineCount > 0) {
        Line **p = gameLines;
        do {
            Line *l = *p++;
            if (l != 0)
                delete l;
            i++;
        } while (i < gameLineCount);
    }
    gameLineCount = 0;
}

// Builds a line from the level's tags and adds it to the table.
void gameLineAdd(Point3 at, short heading, char **tags)
{
    Line **slot = &gameLines[gameLineCount++];
    Line *l = (Line *)blockAlloc(0x18);
    if (l)
        new (l) Line(at, heading, tags);
    *slot = l;
}

// Matched by the permuter farm (10 changed lines from the draft).
void gameLineDelete(Line * line) {
    int i;
    int cnt = gameLineCount;
    for (i = 0; i < cnt; i++) {
        if (gameLines[i] == line) {
            int j;
            int m;
            if (line != 0) {
                delete(line);
            }
            ;
            for (j = i + 1; j < gameLineCount; j++) {
                gameLines[j - 1] = gameLines[j];
            }
            break;
        }
    }
    gameLineCount--;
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

extern "C" void *memset(void *, int, unsigned int);

// Where a critter has got to along a line: 0x38 bytes.
struct gameLinePathState {
    Point3 *start;                      // 0x00
    char pad04[0x10];
    char *path;                         // 0x14
    char pad18[4];
    int line;                           // 0x1C: index of the line
    int index;                          // 0x20: the point it has got to
    char pad24[0x38 - 0x24];
};

// Starts following the line `path` from `start`.
void gameLineInitPathState(gameLinePathState *s, char *path, Point3 *start)
{
    memset(s, 0, 0x38);
    s->start = start;
    s->path = path;
    s->index = -1;
    s->line = -1;
}

// The point `n` ahead of where the path has got to (wrapped).
void gameLineGetNextPoint(gameLinePathState *s, int n, Point3 *out)
{
    Line *l = gameLines[s->line];
    int i = s->index + n;
    Point3 *p = (Point3 *)(l->points + (i % l->count) * 64);
    *out = *p;
}

void memFree(void *);

// The line at index `i` of the table.
Line *gameLineGetPtr(int i)
{
    return gameLines[i];
}

Line::~Line()
{
    memFree(points);
}
