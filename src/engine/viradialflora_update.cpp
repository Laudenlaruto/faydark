// VIRadialFloraSystem::Update: keeps the nine swatches of plants round a place. The classes are partial.
#define VIVECT3_COPY
#include "vimath.h"

#define SWATCHES 3              // in each direction
#define CELLS 50                // in a square of the world's grid, from -25

class VIScene {
public:
    int GetWorldGridNumRows();
    int GetWorldGridNumCols();
};

struct VIRadialFloraSwatch;

class VIRadialFloraSystem {
public:
    struct VIRadialFloraLoc {
        VIRadialFloraLoc() : zone(-1) {}

        int zone;               // 0x00
        VIVect2I grid;          // 0x04
        VIVect2I cell;          // 0x0C
    };

    int Update(const VIVect3 &at);
    int CalcRadialLoc(VIVect3 at, VIRadialFloraLoc &location);
    int CalcZoneIndex(VIRadialFloraLoc &location);
    int CreateSwatch(int index, VIRadialFloraLoc &location);
    int ReleaseSwatch(int index);

    VIScene *scene;             // 0x00
    int unknown4[2];
    int zone;                   // 0x0C
    VIVect2I grid;              // 0x10
    VIVect2I cell;              // 0x18
    VIRadialFloraSwatch *swatches[SWATCHES * SWATCHES]; // 0x20
};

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
    int index;

    int single = scene->GetWorldGridNumRows() == 1 || scene->GetWorldGridNumCols() == 1;
    CalcRadialLoc(at, centre);
    if (centre.zone != zone || Differ(centre.cell, cell) || Differ(centre.grid, grid)) {
        for (i = 0; i < SWATCHES * SWATCHES; i++)
            kept[i] = 0;
        shift.x = cell.x - centre.cell.x;
        shift.y = cell.y - centre.cell.y;
        shift.x += (grid.x - centre.grid.x) * CELLS;
        shift.y += (grid.y - centre.grid.y) * CELLS;
        index = 0;
        for (row = 0; row < SWATCHES; row++) {
            for (column = 0; column < SWATCHES; column++) {
                if (swatches[index]) {
                    if (row + shift.x >= 0 && row + shift.x < SWATCHES && column + shift.y >= 0 && column + shift.y < SWATCHES) {
                        kept[shift.x * SWATCHES + shift.y + index] = swatches[index];
                        swatches[index] = 0;
                    } else {
                        ReleaseSwatch(index);
                    }
                }
                index++;
            }
        }
        for (i = 0; i < SWATCHES * SWATCHES; i++)
            swatches[i] = kept[i];
    }

    index = 0;
    place.grid.x = centre.grid.x;
    place.cell.x = centre.cell.x - 1;
    if (!single && place.cell.x < -CELLS / 2) {
        place.grid.x--;
        place.cell.x += CELLS;
    }
    for (row = 0; row < SWATCHES; row++) {
        place.cell.y = centre.cell.y - 1;
        place.grid.y = centre.grid.y;
        if (!single && place.cell.y < -CELLS / 2) {
            place.grid.y--;
            place.cell.y += CELLS;
        }
        for (column = 0; column < SWATCHES; column++) {
            if (!swatches[index] && place.grid.x >= 0 && place.grid.x < scene->GetWorldGridNumRows() &&
                place.grid.y >= 0 && place.grid.y < scene->GetWorldGridNumCols()) {
                CalcZoneIndex(place);
                if (CreateSwatch(index, place) < 0)
                    return -1;
            }
            place.cell.y++;
            if (!single && place.cell.y >= CELLS / 2) {
                place.grid.y++;
                place.cell.y = -CELLS / 2;
            }
            index++;
        }
        place.cell.x++;
        if (!single && place.cell.x >= CELLS / 2) {
            place.grid.x++;
            place.cell.x = -CELLS / 2;
        }
    }
    zone = centre.zone;
    grid = centre.grid;
    cell = centre.cell;
    return 0;
}
