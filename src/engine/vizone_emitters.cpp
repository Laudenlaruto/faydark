// VIZone::QueryEmittersRoom.

class VICamera;
class VISphere {
public:
    float f[4];
};
class VIEmitterQuery;

class VIScene {
public:
    int QueryEmittersActor(int actor, const VICamera &camera, const VISphere &sphere, VIEmitterQuery &query);
};

struct VISceneEmitterQueryVars {
    int f0;
    VIScene *scene;
    VICamera *camera;
    VISphere sphere;
    VIEmitterQuery *query;
};

struct VIZoneActorNode {
    int f0;
    int actor;
    int f8;
    int fC;
    VIZoneActorNode *next;
};

struct VIZoneRoom {
    char pad0[0x68];
    VIZoneActorNode *actors;
    char pad6C[0x78 - 0x6C];
};

class VIZone {
public:
    int QueryEmittersRoom(int room, VISceneEmitterQueryVars &vars);

    char pad0[0x60];
    VIZoneRoom *mRooms;

    VIZoneRoom &Room(int i) { return mRooms[i]; }
};

int VIZone::QueryEmittersRoom(int room, VISceneEmitterQueryVars &vars)
{
    VIZoneActorNode *node;

    for (node = Room(room).actors; node != (VIZoneActorNode *)-1; node = node->next) {
        if (vars.scene->QueryEmittersActor(node->actor, *vars.camera, vars.sphere, *vars.query) < 0) {
            return -1;
        }
    }
    return 0;
}
