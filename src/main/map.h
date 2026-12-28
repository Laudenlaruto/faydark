// The automap (main/map): a namespace of functions over file-level state.
// GCC 2 mangles its globals like class statics (`_3map$revealed`).
#ifndef MAP_H
#define MAP_H

struct _worldHeader;
struct Point3;
struct Point2;

namespace map {
extern float mapOffset[2];      // where the map's origin sits on the screen
extern int revealed;            // the whole map has been revealed
extern int mapwidth;
extern int mapheight;
void revealEntireMap(void);
extern int iconListCount;      // icons in the current level's list

void init(int level);
int isRevealed();
int willDraw(_worldHeader *world, float scale);
void earlyInit(_worldHeader *world);
void writeMap(unsigned char *out);
void readMap(unsigned char *in);
void revealMap(Point3 at);
void worldToMap(Point2 *in, float *x, float *y);
int addIcon(Point3 *pos, int ladderUp, char *icon, int heading, char *offset, char *halfSize, char *value, char *script);
}

#endif
