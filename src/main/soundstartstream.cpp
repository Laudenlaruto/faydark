// soundStartStream (unit main/sound), on its own: in sound.cpp it changes the code of soundStartGlobalMusic, further down.
#include "resource.h"
#include "sound.h"
#include "soundsequence.h"
#include "animationstate.h"
#include "math3d.h"

extern "C" char *strcpy(char *dest, const char *src);

// Adds a part to the queue of a stream: a piece of a file, or the whole file when no size is given.
void soundStartStream(int id, char *file, int flags, int start, int size, int mode, int a, int b)
{
    int lsn, fsize;
    int n = stream[id].count;
    if (n < 8 && cdDirectoryLookup(file, &lsn, &fsize, 0)) {
        fsize = (fsize + 15) & ~15;
        strcpy(stream[id].part[n].name, file);
        int bytes = fsize;
        stream[id].part[n].flags = flags;
        stream[id].part[n].f10 = start;
        stream[id].part[n].f18 = start;
        stream[id].part[n].mode = mode;
        if (size >= 0)
            bytes = size;
        stream[id].part[n].f28 = b;
        stream[id].part[n].f24 = a;
        stream[id].part[n].f1C = bytes;
        stream[id].part[n].f14 = bytes;
        stream[id].count++;
        soundPrintStream(id);
    }
}
