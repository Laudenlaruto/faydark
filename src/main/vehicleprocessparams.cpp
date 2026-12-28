// Vehicle::processParams (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
#include "creature.h"
#include "vec.h"

extern "C" char *strcpy(char *, const char *);
extern "C" char *strstr(const char *, const char *);
extern "C" int sscanf(const char *, const char *, ...);

void *operator new(unsigned int size) throw();

// What a turret keeps of its model: the rest of the 0x130 bytes is only touched through these fields.
class Turret {
public:
    _modelHeader *model;        // 0x00
    _modelHeader *texture;      // 0x04
    char pad008[0xD - 0x8];
    char capacity;              // 0x0D
    char pad00E[0x110 - 0xE];
    long long chunks;           // 0x110
    char pad118[0x120 - 0x118];
    float offset[3];            // 0x120
    char pad12C[4];
    Turret() { capacity = 8; }
};

struct Stack {
    float v[6];
};

class Vehicle {
public:
    char pad000[0x4C];
    char lump[4];               // 0x4C: the vehicle's model lump
    char pad050[0x400 - 0x50];
    int hold;                   // 0x400
    char pad404[0x78C - 0x404];
    Point3 seatOffset[4];       // 0x78C
    char pad7BC[0x828 - 0x7BC];
    Turret *turrets[4];         // 0x828
    char pad838[0x878 - 0x838];
    int stackCount;             // 0x878
    Stack stacks[4];            // 0x87C
    void processParams(char **params);
};

// Reads the vehicle's parameters ("seatoffset1=x,y,z", "turret0=model.vif,x,y,z", "disable", "stack0=...").
void Vehicle::processParams(char **params)
{
    for (int i = 0; params[i]; i++) {
        int n;
        float x, y, z;
        if (strstr(params[i], "seatoffset")) {
            sscanf(params[i], "seatoffset%d=%f,%f,%f", &n, &x, &y, &z);
            seatOffset[n].x = x;
            seatOffset[n].y = y;
            seatOffset[n].z = z;
        } else if (strstr(params[i], "turret")) {
            char buf[0x40];
            sscanf(params[i], "turret%d=\"%[a-zA-Z0-9_-.]\",%f,%f,%f", &n, buf, &x, &y, &z);
            turrets[n] = new Turret;
            turrets[n]->offset[0] = x;
            turrets[n]->offset[1] = y;
            turrets[n]->offset[2] = z;
            turrets[n]->model = (_modelHeader *)lumpFindResource(lump, buf);
            strcpy(strstr(buf, ".vif"), ".tex");
            turrets[n]->texture = (_modelHeader *)lumpFindResource(lump, buf);
            turrets[n]->chunks = modelGetActiveChunks(turrets[n]->model, 0);
        } else if (strstr(params[i], "disable")) {
            hold = 1;
        } else if (strstr(params[i], "stack")) {
            sscanf(params[i], "stack%d=%f,%f,%f,%f,%f,%f", &n, &stacks[stackCount].v[0], &stacks[stackCount].v[1], &stacks[stackCount].v[2], &stacks[stackCount].v[3], &stacks[stackCount].v[4], &stacks[stackCount].v[5]);
            stackCount++;
        }
    }
}
