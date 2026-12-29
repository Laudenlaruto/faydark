// Vehicle::Vehicle (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
#include "creature.h"

extern "C" char *strcpy(char *, const char *);
extern "C" int sprintf(char *, const char *, ...);
extern "C" void *memset(void *, int, unsigned int);

struct gameLinePathState;
float worldFindHeight(_worldHeader *w, Point3 p, float r);
void *lumpFindResource(char *lump, char *name);
long long modelGetActiveChunks(_modelHeader *m, int n);
void objectAddToRunList(GameObject *o);
void gameLineInitPathState(gameLinePathState *s, char *tag, Point3 *at);

class Vehicle;
extern Vehicle *vehicleList[];
extern int vehicleCount;

class Vehicle : public GameObject {
public:
    char lump[0x24];                // 0x4C
    _modelHeader *model;            // 0x70
    _modelHeader *texture;          // 0x74
    char pad078[5];
    char c7D;                       // 0x7D
    char pad07E[0x188 - 0x7E];
    long long drawFlags;            // 0x188
    char pad190[0x334 - 0x190];
    int f334;                       // 0x334
    char pad338[0x3BC - 0x338];
    int f3BC;                       // 0x3BC
    char pad3C0[0x3D0 - 0x3C0];
    int seatCount;                  // 0x3D0
    char pad3D4[4];
    char seats[0x10];               // 0x3D8
    char pad3E8[0];
    int wheelCount;                 // 0x3E8
    char pad3EC[0x400 - 0x3EC];
    int hold;                       // 0x400
    char pad404[0x418 - 0x404];
    short angle;                    // 0x418
    char pad41A[2];
    char wheels[0x20];              // 0x41C
    char pad43C[0x660 - 0x43C];
    Point3 startPos;                // 0x660
    char pad66C[0x78C - 0x66C];
    Point3 seatOffset[4];           // 0x78C
    char pad7BC[0x828 - 0x7BC];
    char riders[0x10];              // 0x828
    char pad838[0x838 - 0x838];
    char f838[0x20];                // 0x838
    char pad858[0x858 - 0x858];
    int f858;                       // 0x858
    char pad85C[0x864 - 0x85C];
    int f864;                       // 0x864
    char pad868[0x86C - 0x868];
    int index;                      // 0x86C
    char pad870[0x878 - 0x870];
    int stackCount;                 // 0x878
    char pad87C[0x8E0 - 0x87C];
    char path[4];                   // 0x8E0
    Vehicle(Point3 at, short ang, char **tags, int placed);
    void addPassenger(int who);
    void processParams(char **params);
};

Vehicle::Vehicle(Point3 at, short ang, char **tags, int placed) : GameObject(at, 0, tags)
{
    char name[0x20];
    char vif[0x80];
    c7D = 8;
    char tex[0x80];
    f858 = 0;
    strcpy(name, findTagString("lump", 0));
    sprintf(lump, "%s.lmp", name);
    sprintf(vif, "%s.vif", name);
    sprintf(tex, "%s.tex", name);
    flags |= 0x100001;
    if (!placed)
        pos.z = worldFindHeight(world, pos, 32.0f) + 19.5f;
    model = (_modelHeader *)lumpFindResource(lump, vif);
    texture = (_modelHeader *)lumpFindResource(lump, tex);
    drawFlags = modelGetActiveChunks(model, 0);
    objectAddToRunList(this);
    seatCount = 4;
    addPassenger(-1);
    memset(seats, 0, 0x10);
    stackCount = wheelCount = f334 = f864 = hold = 0;
    f3BC = -1;
    memset(f838, 0, 0x20);
    memset(wheels, 0, 0x20);
    memset(riders, 0, 0x10);
    for (int i = 0; i < 4; i++)
        seatOffset[i].x = seatOffset[i].y = seatOffset[i].z = 0.0f;
    index = vehicleCount;
    vehicleList[vehicleCount++] = this;
    processParams(this->tags);
    startPos = pos;
    angle = ang;
    heading = ang;
    gameLineInitPathState((gameLinePathState *)path, "path", &pos);
}

// The particles of the unit, and a point at zero.
#include "particle.h"
ParticleDef slideDustParticle(80, 80, 60, 60, 80, 80, 60, 0, 30.0f, 120.0f, 0.1f, 2, 0, 4, 0);
ParticleDef slideDustParticleDark(70, 70, 50, 60, 70, 70, 50, 0, 40.0f, 100.0f, 0.1f, 2, 0, 4, 0);
ParticleDef slideDustParticleBig(80, 80, 60, 60, 80, 80, 60, 0, 80.68f, 300.55f, 0.1f, 2, 0, 4, 0);
ParticleDef slideDustParticleBigDark(70, 70, 50, 60, 70, 70, 50, 0, 60.68f, 350.55f, 0.1f, 2, 0, 4, 0);
ParticleDef lavaGoopParticle(234, 61, 4, 128, 92, 88, 64, 22, 25.0f, 50.0f, -4.1f, 2, 1, 8, 0);
ParticleDef lavaSteamParticle(79, 65, 63, 81, 50, 40, 9, 12, 50.0f, 150.0f, -1.8f, 2, 0, 6, 0);
Point3 nullp(0.0f, 0.0f, 0.0f);
