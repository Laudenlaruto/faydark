// The run, delete and always-draw lists of the object system (main/GameObject_2).
#ifndef OBJECTLISTS_H
#define OBJECTLISTS_H

#include "gameobject.h"

extern ListHead runList;
extern ListHead deleteList;
extern ListHead alwaysDrawList;
extern ListHead slowRunList[60];        // objects that run once every 60 frames, one list per frame
extern ListHead mediumRunList[15];
extern int slowListCycle;
extern int mediumListCycle;
extern int objectIgnoreFlags;
extern int ra;                          // return address of the last objectCheck call, for __assert
extern GameObject *(*userCreateByNameFunction)(char *, Point3, short, char **);
extern const char D_00461E50[];         // "object.cc"
extern const char D_00461E60[];         // "o->gridReference.next"
extern const char D_00461E78[];         // "VALIDPTR(o->gridReference.next)"
void __assert(const char *file, unsigned line, const char *expr, int ra);
void objectIterateGrid(void (*f)(GameObject *));
extern "C" int strncmp(const char *, const char *, unsigned int);
extern "C" unsigned int strlen(const char *);
extern "C" int atoi(const char *);
extern "C" double atof(const char *);
extern const char _ctype_[];
#define isupper(c) ((_ctype_ + 1)[(unsigned)(c)] & 01)
extern char D_00483AE8[];               // "name" (writable, like "action")
extern char D_00483AF0[];               // "action" (writable: the tag lookup lower-cases its key in place)
extern const char D_00483AF8[];         // "not%s"
extern GameObject *currentRunningObject;
extern "C" int sprintf(char *, const char *, ...);
int scriptStart(char *name);
extern const float D_0047FCD0;
float worldTestForbidden(_worldHeader *w, Point3 at, float radius);
extern const float D_0047FCC8;         // half the height of the box objectFindEmptySpot searches
extern const float D_0047FCCC;         // 0.5, the weight of the shorter axis in the distance approximation
float worldClipMotion(_worldHeader *w, Point3 pos, Point3 step, float radius, int mask, Point3 *normal);
extern int lastNmBlocksFree;
int blockGetNmFree();
extern int objectKillingEveryone;
extern char objectVisCount;
extern Point3 objectVisPoints[];
extern char objectVisUseCamCenter;
extern Point3 worldViewCenter;
extern char *poolOffset;                // base the save data's string offsets are relative to
extern int (*userFilterFunction)(char *);
struct LightStart {                     // 0x0037F960 (0x24 bytes); objectPutSaveData resets it, roles not identified
    int a, b, c, d, e, f;
    float g, h, i;
};
extern LightStart lightStart;
extern char *poolStart;
extern char *poolEnd;
int getDataForAllObjects(char *buf, int size, int *count, int pass, int *lastPass, int *extra);
extern "C" int strcmp(const char *, const char *);
extern "C" int strcasecmp(const char *, const char *);
extern "C" char *strchr(const char *, int);
extern "C" char *strcpy(char *, const char *);

#endif
