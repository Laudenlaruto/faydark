// Declarations for the network lobby functions of main/GameObject (netStartNetworkGameFrame...).
// Kept apart from net.h and included late in gameobject.cpp: identifiers declared early in that file change how GCC's
// CSE hashes names in the functions that follow (see tools/fragile.py).
#ifndef NETLOBBY_H
#define NETLOBBY_H

#include "net.h"

struct Font;

// A NetPartner copied as plain data (retail swaps partners through a 0x44E0-byte local without running constructors).
struct NetPartnerBlob {
    char b[0x44E0];
};

struct PadInfo {
    char pad00[0xC];
    unsigned int buttons;       // 0xC
    char pad10[0x160 - 0x10];
};

extern char netBroadCastStart;
extern int drawFrameNm;
extern char levelName[];
extern Font *defaultFont;
extern PadInfo pad;

void playerInit(int index, int cls, char *name, signed char a, signed char b, signed char c, signed char d, char *e);
void fontStart(Font *font, int a, unsigned int color, int b);
void fontPrintCentered(int x, int y, char *text, int color);
void fontEnd();
extern "C" char *strcpy(char *dst, const char *src);
int netStartNetworkGameFrame();

#endif
