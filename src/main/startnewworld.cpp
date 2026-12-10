// Unit main/startNewWorld: game startup and core loop helpers.
#include "pad.h"
extern float coreInterfaceBrightness[4];
extern char cutMode;
void worldPlotRouteProcess(int);

void coreInterfaceFlare(int n)
{
    coreInterfaceBrightness[n] = 2.0f;
}

void plotRouteTask()
{
    if (cutMode != 0) {
        return;
    }
    worldPlotRouteProcess(0);
}

struct _texture;
void textureDrawColor(_texture *tex, int x, int y, int z, unsigned int color);
void *lumpFindResource(char *lump, char *name);
extern int frameNm;
extern char language;
extern char D_0047AAD0[];
extern char D_0047AAE0[];
extern char D_0047AAF0[];
extern char D_0047AB08[];
extern char D_0047AB28[];
extern char D_0047AB48[];
extern char D_0047AB68[];

// Shows the legal text picture for the current language over the legal screen; true once ten seconds have passed.
int displayLegalScreen()
{
    textureDrawColor((_texture *)lumpFindResource(D_0047AAD0, D_0047AAE0), 0, 0, 3, 0x80808080);
    switch (language) {
    case 0:
    case 5:
        textureDrawColor((_texture *)lumpFindResource(D_0047AAD0, D_0047AAF0), 0, 0x100, 3, 0x80808080);
        break;
    case 1:
        textureDrawColor((_texture *)lumpFindResource(D_0047AAD0, D_0047AB08), 0, 0x100, 3, 0x80808080);
        break;
    case 3:
        textureDrawColor((_texture *)lumpFindResource(D_0047AAD0, D_0047AB28), 0, 0x100, 3, 0x80808080);
        break;
    case 4:
        textureDrawColor((_texture *)lumpFindResource(D_0047AAD0, D_0047AB48), 0, 0x100, 3, 0x80808080);
        break;
    case 2:
        textureDrawColor((_texture *)lumpFindResource(D_0047AAD0, D_0047AB68), 0, 0x100, 3, 0x80808080);
        break;
    }
    if (frameNm > 600)
        return 1;
    return 0;
}

extern char D_0047ABA8[];
extern char D_0047ABB8[];
extern char D_0047ABD0[];
extern int skipIntro;
extern struct pad pad[4];

// Shows the studio logo; true once it has been up for five seconds or the first two pads pressed something.
int displaySOELogo()
{
    textureDrawColor((_texture *)lumpFindResource(D_0047ABA8, D_0047ABB8), 0xC0, 0x14A, 3, 0x80808080);
    textureDrawColor((_texture *)lumpFindResource(D_0047ABA8, D_0047ABD0), 0x40, 0x32, 3, 0x80808080);
    if (frameNm >= 0x12D)
        return 1;
    if (pad[0].pressed | pad[1].pressed) {
        skipIntro = 1;
        return 1;
    }
    return 0;
}
