// menuDraw (unit main/menuRun): draws the debug menu.
#include "debugrecall.h"
#include "font.h"
#include "texture.h"
#include "vec.h"

extern const char D_004844F8[];         // "menu_": a name with it is a key of the text table
extern const char D_00484500[];         // " : "
extern const char D_00484508[];         // "on"
extern const char D_00484510[];         // "off"
extern const char D_00464480[];         // "menu_recall"
extern const char D_00464490[];         // "recallpotion"
extern float t_004844E8;                // 0..1: how far the menu has faded in
extern float coreInterfaceBrightness[];
extern float commThresh;
extern int frontEndRunning;
extern int GLISTSIZE;
extern unsigned long long *glistp;
extern unsigned long long *gstart;
float evalHermite(float t, float p0, float p1, float m0, float m1);
unsigned colorScale(unsigned color, float f);
unsigned lerpColor(unsigned a, unsigned b, float t);
unsigned short *textGetString(char *name);
int queryInventoryItem(char *name, int player);
char *strstr(const char *s, const char *what);
int strcmp(const char *a, const char *b);
void usprintf(unsigned short *dst, unsigned short *fmt, float a, float b, float c, float d, float e, float f, float g, float h);
void ustrcpy(unsigned short *dst, unsigned short *src);
void ustrcpy(unsigned short *dst, char *src);
void ustrcat(unsigned short *dst, unsigned short *src);
void ustrcat(unsigned short *dst, char *src);
int fontStringSizeu(Font *f, unsigned short *text, int most);
void fontStart(Font *font, int a, unsigned color, int b);
void fontColor(unsigned color, int a, int b);
void fontPrintCenteredu(int x, int y, unsigned short *text, int most);
void fontEnd();
void rectangleDraw(int x1, int y1, int x2, int y2, int color, unsigned flags);
void textureSmoothBorder(int x, int y, int w, int h, int color, unsigned flags, int a, int b, int c);
void textureDrawBorder(int x, int y, int w, int h, int color, unsigned flags, char *unused, int a, int b);

static inline int roundF(float f) { return f >= 0.0f ? (int)(f + 0.5f) : (int)(f - 0.5f); }

void menuDraw(int x, int y, Menu *menu, unsigned color, unsigned selColor, Font *font, _texture *tex, int player)
{
    if (GLISTSIZE - (glistp - gstart) < 3000) return;
    int n = 0;
    int i;
    for (i = 0; menu[i].name; i++) n += !(menu[i].flags & 1);
    int selected = menu[i].color & 0x7F;
    int previous = menu[i].color >> 8;
    int h = n * 22;
    float wOld = 0.0f;
    float wNew = 0.0f;
    float t = evalHermite(t_004844E8, 0.0f, 1.0f, 0.5f, 0.5f);
    h += 6;
    int widest = 0;
    int scroll = 0;
    int at = selected * 22 - (h >> 1) + 237;
    while (at < 20) { at += 22; scroll += 22; }
    at = selected * 22 - (h >> 1) + scroll + 237;
    while (at > 400) { at -= 22; scroll -= 22; }
    if (scroll) t_004844E8 = 1.0f;
    int yOld = 0;
    int yNew = 0;
    fontStart(font, 7, colorScale(color, coreInterfaceBrightness[0]), -1);
    int line = 0;
    for (i = 0; menu[i].name; i++) {
        if (menu[i].flags & 1) continue;
        unsigned short text[128];
        int tx = x;
        int ty = y - (h >> 1) + line + scroll - 3;
        line += 22;
        if (strstr(menu[i].name, D_004844F8)) {
            if (!strcmp(menu[i].name, D_00464480))
                usprintf(text, textGetString((char *)D_00464480), queryInventoryItem((char *)D_00464490, player), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            else
                ustrcpy(text, textGetString(menu[i].name));
        } else
            ustrcpy(text, menu[i].name);
        int extra = 0;
        switch (menu[i].color) {
        case 3:
            ustrcat(text, (char *)D_00484500);
            ustrcat(text, *menu[i].value ? textGetString((char *)D_00484508) : textGetString((char *)D_00484510));
            extra = 2;
            break;
        case 4:
        case 8:
            extra = 156;
            tx = x - fontStringSizeu(font, text, 1000000) / 2 - 23;
            break;
        }
        int w = extra + fontStringSizeu(font, text, 1000000) + 40;
        if (w > widest) widest = w;
        if (i == previous) { wOld = w; yOld = ty; }
        if (i == selected) { wNew = w; yNew = ty; }
        bool lit = i == selected || i == previous;
        if (lit) {
            if (i == selected) fontColor(colorScale(lerpColor(color, selColor, t_004844E8), coreInterfaceBrightness[0]), -1, 0);
            else fontColor(colorScale(lerpColor(color, selColor, 1.0f - t_004844E8), coreInterfaceBrightness[0]), -1, 0);
        }
        if (menu[i].color == 5) fontColor(colorScale(color, coreInterfaceBrightness[0] * 0.5f), -1, 0);
        if (menu[i].color == 8) fontColor(colorScale(color, coreInterfaceBrightness[0] * 0.5f), -1, 0);
        if (menu[i].color == 6) fontColor(colorScale(0x80202040, coreInterfaceBrightness[0]), -1, 0);
        if (menu[i].color == 7) fontColor(colorScale(0x80402020, coreInterfaceBrightness[0]), -1, 0);
        fontPrintCenteredu(tx, ty, text, 1000000);
        if (lit || menu[i].color == 5 || menu[i].color == 6 || menu[i].color == 7 || menu[i].color == 8)
            fontColor(colorScale(color, coreInterfaceBrightness[0]), -1, 0);
    }
    fontEnd();
    int top = y - (h >> 1) + scroll;
    for (i = 0; menu[i].name; i++) {
        if (menu[i].flags & 1) continue;
        int y0 = top;
        top += 22;
        int left = x - 20;
        int right = x + 120;
        if (menu[i].color != 4 && menu[i].color != 8) continue;
        if (menu[i].color == 8) {
            int mark = (int)(left + 2 + 116 * commThresh);
            rectangleDraw(mark - 1, y0 + 6, mark + 1, y0 + 15, 7, 0x80808080);
        }
        rectangleDraw(left + 2, y0 + 6, (int)(left + 2 + (right - left - 4) * *(float *)menu[i].value), y0 + 15, 7, 0x800C2B40);
        rectangleDraw(left + 2, y0 + 6, right - 2, y0 + 15, 7, 0x80000000);
        rectangleDraw(left, y0 + 4, right, y0 + 17, 7, 0x80808080);
    }
    int bw = roundF(wOld + (wNew - wOld) * t);
    int by = roundF(yOld + (yNew - yOld) * t);
    textureSmoothBorder(320 - bw / 2, by, bw, (by & 1) + 32, 7, 0x300000FF, 0, 0, 0);
    if (!frontEndRunning) {
        int bh = h + 20 > 448 ? 448 : h + 20;
        int bt = y - (h >> 1) - 10 < 0 ? 0 : y - (h >> 1) - 10;
        textureDrawBorder(313 - widest / 2, bt, widest + 14, bh, 7, 0x80808080, 0, 0, 0);
    }
}
