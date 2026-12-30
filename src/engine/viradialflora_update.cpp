// VIRadialFloraSystem::Update: keeps the nine swatches of plants round a place. The classes are partial.
#define VIVECT3_COPY
#include "vimath.h"
#define OR ||

#define SWATCHES 3              // in each direction
#define CELLS 50                // in a square of the world's grid, from -25

class VIScene {
public:
    int GetWorldGridNumRows();
    int GetWorldGridNumCols();
};

struct VIRadialFloraSwatch;

struct VIRadialFloraLoc {
    VIRadialFloraLoc() { zone = -1; }

    int zone;               // 0x00
    VIVect2I grid;          // 0x04
    VIVect2I cell;          // 0x0C
};

class VIRadialFloraSystem {
public:
    int Update(const VIVect3 &at);
    int CalcRadialLoc(VIVect3 at, VIRadialFloraLoc &location);
    int CalcZoneIndex(VIRadialFloraLoc &location);
    int CreateSwatch(int index, VIRadialFloraLoc &location);
    int ReleaseSwatch(int index);

    VIScene *scene;             // 0x00
    int unknown4[2];
    VIRadialFloraLoc current;   // 0x0C
    VIRadialFloraSwatch *swatches[SWATCHES * SWATCHES]; // 0x20
};

#ifdef NONMATCHING
// 331/337: only the registers in which spilled values are loaded, from 0x30C on: retail is one further in their rotation, so one more
// spilled value was loaded between 0x2C8 and 0x30C and not needed in the end. The order of the two addresses at 0x344 follows from it.
// A test there does it (of `single`, of `row`, or of current.cell or current.grid) whose arm sets two variables that are set again before
// they are used: the first life analysis drops the arm, the jump and the load of its operand stay until after reload. With
// if (single) { row = 7; column = 8; } behind the loop over kept[] all 337 are right. That is a means to find the cause, not the source:
// what was tested there is open. An arm with a single assignment shows nothing, GCC makes a conditional move of it.
// 61 forms of `single` (int, bool, a member function with one to three returns, the other sense, a switch that is always 1): none better.
static inline int Differ(const VIVect2I &a, const VIVect2I &b) { return a.x != b.x || a.y != b.y; }

int VIRadialFloraSystem::Update(const VIVect3 &at)
{
    VIRadialFloraSwatch *kept[SWATCHES * SWATCHES];
    VIVect2I shift;
    VIRadialFloraLoc centre;
    VIRadialFloraLoc place;
    int i;
    int row;
    int column;

    int single;
    if (scene->GetWorldGridNumRows() == 1 OR scene->GetWorldGridNumCols() == 1)
        single = 1;
    else
        single = 0;
    CalcRadialLoc(at, centre);
    if (centre.zone != current.zone || Differ(centre.cell, current.cell) || Differ(centre.grid, current.grid)) {
        for (i = 0; i < SWATCHES * SWATCHES; i++)
            kept[i] = 0;
        shift[0] = current.cell[0] - centre.cell[0];
        shift[1] = current.cell[1] - centre.cell[1];
        shift[0] += (current.grid[0] - centre.grid[0]) * CELLS;
        shift[1] += (current.grid[1] - centre.grid[1]) * CELLS;
        i = 0;
        int first = shift[0] * SWATCHES + shift[1];
        for (row = 0; row < SWATCHES; row++) {
            for (column = 0; column < SWATCHES; column++) {
                if (swatches[i]) {
                    if (row + shift[0] >= 0 && row + shift[0] < SWATCHES && column + shift[1] >= 0 && column + shift[1] < SWATCHES) {
                        kept[first + i] = swatches[i];
                        swatches[i] = 0;
                    } else {
                        ReleaseSwatch(i);
                    }
                }
                i++;
            }
        }
        for (i = 0; i < SWATCHES * SWATCHES; i++)
            swatches[i] = kept[i];
    }

    i = 0;
    place.cell[0] = centre.cell[0] - 1;
    place.grid[0] = centre.grid[0];
    if (!single && place.cell[0] < -CELLS / 2) {
        place.grid[0]--;
        place.cell[0] += CELLS;
    }
    for (row = 0; row < SWATCHES; row++) {
        place.cell[1] = centre.cell[1] - 1;
        place.grid[1] = centre.grid[1];
        if (!single && place.cell[1] < -CELLS / 2) {
            place.grid[1]--;
            place.cell[1] += CELLS;
        }
        for (column = 0; column < SWATCHES; column++) {
            if (!swatches[i] && place.grid[0] >= 0 && place.grid[0] < scene->GetWorldGridNumRows() &&
                place.grid[1] >= 0 && place.grid[1] < scene->GetWorldGridNumCols()) {
                CalcZoneIndex(place);
                if (CreateSwatch(i, place) < 0)
                    return -1;
            }
            place.cell[1]++;
            if (!single && place.cell[1] >= CELLS / 2) {
                place.grid[1]++;
                place.cell[1] = -CELLS / 2;
            }
            i++;
        }
        place.cell[0]++;
        if (!single && place.cell[0] >= CELLS / 2) {
            place.grid[0]++;
            place.cell[0] = -CELLS / 2;
        }
    }
    current = centre;
    return 0;
}
#endif
