// VIRadialFloraSystem: from a place in the world to one in its grid, a new swatch there, and the plants of one that are near.
// The classes are partial.
#define VIVECT3_COPY
#include "vimath.h"
#define VIARRAY_SIZE
#include "vicontainers.h"

extern "C" float sqrtf(float x);
void *operator new(unsigned int size) throw();

class VIScene {
public:
    int GetWorldGridNumRows();
    int GetWorldGridNumCols();
    const VIBBox &GetWorldBBox();
    int GetWorldGridCenter(int column, int row, VIVect3 &center) const;
    int CalcWorldGridOffset(const VIVect3 &location, int &column, int &row, VIVect3 &offset) const;
};

class VIFrustum {
public:
    int Cull(const VISphere &sphere) const;
};

class VICamera {
public:
    int unknown0[7];
    VIVect3 location;           // 0x01C
    int unknown28[66];
    VIFrustum frustum;          // 0x130
};

struct VIRadialFloraInst {
    VIVect4 matrix[4];          // 0x00
    VISphere bounds;            // 0x40
    int buffer;                 // 0x50
    int texture;                // 0x54
    int unknown58[2];
};

struct VIRadialFloraLoc {
    VIRadialFloraLoc() { zone = -1; }

    int zone;                   // 0x00
    VIVect2I grid;              // 0x04: row, column
    VIVect2I cell;              // 0x0C: of 40 units, from the center, by z and x
};

struct VIRadialFloraSwatch {
    VIBBox box;                 // 0x00
    VIRadialFloraLoc at;        // 0x18
    VIArray<VIRadialFloraInst> plants;  // 0x2C
};

struct VIRadialFloraOrder {
    float distance;             // 0x00
    int swatch;                 // 0x04
    int plant;                  // 0x08
};

class VIRadialFloraSystem {
public:
    int CalcRadialLoc(VIVect3 location, VIRadialFloraLoc &at);
    int CalcZoneIndex(VIRadialFloraLoc &at);
    int CreateSwatch(int index, VIRadialFloraLoc &at);
    int CreateFloraInsts(int index);
    int DrawSwatch(int index, VICamera &camera);

    VIScene *scene;             // 0x00
    int unknown4[7];
    VIRadialFloraSwatch *swatches[9];   // 0x20
    int drawCount;              // 0x44
    VIRadialFloraOrder order[700];      // 0x48
};

#define CELL 40.0f

int VIRadialFloraSystem::DrawSwatch(int index, VICamera &camera)
{
    VIVect3 at;
    VIRadialFloraSwatch *swatch = swatches[index];
    for (int i = 0; i < swatch->plants.Size() && drawCount < 700; i++) {
        const VIVect3 &eye = camera.location;
        VIRadialFloraInst &plant = swatch->plants[i];
        at.x = plant.matrix[3].x;
        float x = eye.x - at.x;
        at.y = plant.matrix[3].y;
        float y = eye.y - at.y;
        at.z = plant.matrix[3].z;
        float z = eye.z - at.z;
        float square = x * x + y * y + z * z;
        if (square < CELL * CELL) {
            if (!camera.frustum.Cull(plant.bounds)) {
                order[drawCount].swatch = index;
                order[drawCount].plant = i;
                order[drawCount].distance = sqrtf(square);
                drawCount++;
            }
        }
    }
    return 0;
}

int VIRadialFloraSystem::CreateSwatch(int index, VIRadialFloraLoc &at)
{
    VIVect3 center;
    VIBBox world;
    VIRadialFloraSwatch *swatch = new VIRadialFloraSwatch;
    if (!swatch)
        return -1;
    swatches[index] = swatch;
    swatch->at = at;
    world = scene->GetWorldBBox();
    scene->GetWorldGridCenter(swatch->at.grid.y, swatch->at.grid.x, center);
    swatch->box.min = center;
    swatch->box.min[0] += swatch->at.cell[1] * CELL;
    swatch->box.min[2] += swatch->at.cell[0] * CELL;
    swatch->box.min[1] = world.min[1];
    swatch->box.max = swatch->box.min;
    swatch->box.max[0] += CELL;
    swatch->box.max[2] += CELL;
    swatch->box.max[1] = world.max[1];
    return CreateFloraInsts(index) < 0 ? -1 : 0;
}

#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define MIN(a, b) ((a) > (b) ? (b) : (a))

// Retail sets a register to 1 at the start (0x010D5708), before CalcWorldGridOffset is called, and compares both
// numbers with it (0x010D57A8, 0x010D57B8). With the 1 written into the tests it is set later, and two floats change places.
int VIRadialFloraSystem::CalcRadialLoc(VIVect3 location, VIRadialFloraLoc &at)
{
    int undivided = 1;          // the rows or columns of a world that is one square
    int row;
    int column;
    VIVect3 offset;
    scene->CalcWorldGridOffset(location, column, row, offset);
    at.grid.x = row;
    at.grid.y = column;
    at.cell[0] = (int)(offset[2] * (1.0f / CELL));
    if (offset[2] < 0.0f)
        at.cell[0]--;
    at.cell[1] = (int)(offset[0] * (1.0f / CELL));
    if (offset[0] < 0.0f)
        at.cell[1]--;
    if (scene->GetWorldGridNumRows() != undivided && scene->GetWorldGridNumCols() != undivided) {
        at.cell[0] = MIN(MAX(at.cell[0], -25), 24);
        at.cell[1] = MIN(MAX(at.cell[1], -25), 24);
    }
    if (column >= 0 && column < scene->GetWorldGridNumCols() && row >= 0 && row < scene->GetWorldGridNumRows())
        CalcZoneIndex(at);
    else
        at.zone = -1;
    return 0;
}
