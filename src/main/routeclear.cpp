// Route lattice (unit main/routeClear).
#include "route.h"

void routeClear()
{
    int free;
    int i;
    int j;
    nodecount = 0;
    nodeused = 0;
    for (i = 0; i < 512; i++) {
        nodes_00438F08[i].f3C = -1;
        if (i == 511)
            nodes_00438F08[i].next = -1;
        else
            nodes_00438F08[i].next = i + 1;
        nodes_00438F08[i].parent = -2;
        for (j = 7; j >= 0; j--)
            nodes_00438F08[i].links[j] = -1;
    }
    free = -2;
    for (j = 7; j >= 0; j--)
        clustercache[j].state = free;
    freeroot = 0;
}
