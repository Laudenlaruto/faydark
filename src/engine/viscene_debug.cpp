// VIScene::DebugResources: how much there is of everything. The classes are partial.
#define VIARRAY_SIZE
#include "vicontainers.h"

extern "C" int printf(const char *format, ...);

class VISprite {
public:
    int unknown0[13];
    int type;                   // 0x34
};

class VIHSpriteAnim {
public:
    int Size() const { return size + sizeof(VIHSpriteAnim); }

    int unknown0[12];
    int size;                   // 0x30
    int unknown34;
};

class VIStaticLighting {
public:
    int unknown0[2];
    int numColors;              // 0x08
    int unknownC;
};

class VIActor {
public:
    int unknown0[40];
};

struct VIZoneNode { int unknown0[6]; };
struct VIZoneLeaf { int unknown0[2]; };
struct VIWorldNode { int unknown0[6]; };
struct VIWorldLeaf { int unknown0[1]; };

struct VIZoneRoom {
    int unknown0[28];
    int size;                   // 0x70
    int unknown74;
};

class VIZone {
public:
    int unknown0[17];
    VIArray<VIZoneNode> nodes;  // 0x44
    VIArray<VIZoneLeaf> leaves; // 0x4C
    int unknown54[2];
    VIArray<VIZoneRoom> rooms;  // 0x5C
    int unknown64[123];
};

class VIScene {
public:
    struct VISceneOccup { int unknown0[6]; };

    int DebugResources();

    int unknown0[14];
    VIArray<VIWorldNode> nodes; // 0x038
    VIArray<VIWorldLeaf> leaves;    // 0x040
    int unknown48;
    VIArray<VIZone> zones;      // 0x04C
    int unknown54[222];
    VIList<VIActor> actors;     // 0x3CC
    VIList<VISceneOccup> occups;    // 0x3D8
    VIPool<VISprite *> sprites; // 0x3E4
    VIPool<VIHSpriteAnim *> animations; // 0x3FC
    int unknown414[6];
    VIPool<VIStaticLighting *> lightings;   // 0x42C
};

int VIScene::DebugResources()
{
    int counts[15];
    int i, j;
    int number, size, total;

    for (i = 0; i < 15; i++)
        counts[i] = 0;
    for (i = sprites.Begin(); i != sprites.End(); i = sprites.Next(i))
        counts[sprites[i]->type]++;
    printf("Sprites: %d\n", sprites.Size());
    printf(" Simple: %d\n", counts[1]);
    printf(" Skin: %d\n", counts[3]);
    printf(" HSprite: %d\n", counts[4]);
    printf(" CSprite: %d\n", counts[5]);
    printf(" Name: %d\n", counts[6]);
    printf(" LOD: %d\n", counts[7]);
    printf(" PLight: %d\n", counts[8]);
    printf(" SndSprite: %d\n", counts[9]);
    printf(" Group: %d\n", counts[11]);
    printf(" StreamAudio: %d\n", counts[12]);
    printf(" Flora: %d\n", counts[13]);
    printf(" EffectVolume: %d\n", counts[14]);
    printf("Actors: %d\n", actors.Size());
    printf("Actors Size: %d\n", actors.Size() * sizeof(VIActor));
    printf("Actor Occups: %d\n", occups.Size());
    printf("Actor Occups Size: %d\n", occups.Size() * sizeof(VISceneOccup));

    size = 0;
    for (i = animations.Begin(); i != animations.End(); i = animations.Next(i))
        size += animations[i]->Size();
    total = size;
    printf("Animations: %d\n", animations.Size());
    printf("Animations Size: %d\n", total);

    size = 0;
    number = 0;
    for (i = 0; i < zones.Size(); i++) {
        number += zones[i].rooms.Size();
        for (j = 0; j < zones[i].rooms.Size(); j++)
            size += zones[i].rooms[j].size + sizeof(VIZoneRoom);
    }
    total += size;
    printf("Rooms: %d\n", number);
    printf("Rooms Size: %d\n", size);

    number = nodes.Size();
    size = nodes.Size() * sizeof(VIWorldNode);
    number += leaves.Size();
    size += leaves.Size() * sizeof(VIWorldLeaf);
    for (i = 0; i < zones.Size(); i++) {
        number += zones[i].nodes.Size();
        size += zones[i].nodes.Size() * sizeof(VIZoneNode);
        number += zones[i].leaves.Size();
        size += zones[i].leaves.Size() * sizeof(VIZoneLeaf);
    }
    printf("Scene Tree Nodes: %d\n", number);
    printf("Scene Tree Nodes Size: %d\n", size);
    total += size;

    number = lightings.Size();
    size = 0;
    for (i = lightings.Begin(); i != lightings.End(); i = lightings.Next(i)) {
        size += sizeof(VIStaticLighting);
        size += lightings[i]->numColors * 4;
    }
    total += size;
    printf("Static Lighting Objects: %d\n", number);
    printf("Static Lighting Objects Size: %d\n", size);
    printf("Total Scene Allocations: %d\n", total);
    return total;
}
