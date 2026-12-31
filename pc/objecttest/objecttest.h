#pragma once
struct ObjectSeen {             // what every object has
    const char *type, *name;
    char **tags;
    const float *pos;
    float radius, height;
    int flags;
    short heading;
    unsigned seed;
    char c28, c29;
    void *object;
};
extern "C" {
const char *levelInTable(int number);           // "goblin1_f0": the levels the game knows, some with an entrance; 0 behind the last
void loadLevel(const char *level, const char *entrance, unsigned random);
void visitObjects(void (*tell)(const ObjectSeen *));
// The pose of a creature: its animation goes on by `seconds`, then the matrices of its bones, 12 short numbers each; how many bones, 0 without an animation
int pose(void *object, float seconds, const short **rows);
void randomStates(unsigned *a, unsigned *b);
}
