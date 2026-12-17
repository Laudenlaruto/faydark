// The automap (main/map): a namespace of functions over file-level state.
// GCC 2 mangles its globals like class statics (`_3map$revealed`).
#ifndef MAP_H
#define MAP_H

struct _worldHeader;
struct Point3;

namespace map {
extern int revealed;            // the whole map has been revealed
extern int iconListCount;       // icons in the current level's list

void init(int level);
int isRevealed();
int willDraw(_worldHeader *world, float scale);
void earlyInit(_worldHeader *world);
int addIcon(Point3 *pos, int ladderUp, char *icon, int heading, char *offset, char *halfSize, char *value, char *script);
}

#endif
