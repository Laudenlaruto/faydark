// drawUpFrom (unit main/keyboardGetNextKey), on its own: it draws one chat line.
#include "netlobby.h"
#include "font.h"

extern Font *smallFont;
void strcpy(unsigned short *dst, const char *src);

#ifdef NONMATCHING
// NONMATCHING: 53/156 aligned, size 0x210 vs 0x270 (the widening loops and the argument set-up differ). Draws the speaker's name ("name: ", or "> " without one) in the player's colour
// and the text after it in a dimmed one, wrapped to the width, ending at y; returns the y of the top of the line.
int drawUpFrom(int x, int y, const unsigned char *text, const unsigned char *name, int width, unsigned int color)
{
    unsigned short nameBuf[64];
    unsigned short textBuf[128];
    if (text == 0) {
        nameBuf[0] = 0;
    } else {
        int n = 0;
        if (name != 0) {
            while (name[n] != 0) {
                nameBuf[n] = name[n];
                n++;
            }
            nameBuf[n] = ':';
            nameBuf[n + 1] = ' ';
            nameBuf[n + 2] = 0;
        } else {
            nameBuf[0] = '>';
            nameBuf[1] = ' ';
            nameBuf[2] = 0;
        }
        n = 0;
        while (text[n] != 0) {
            textBuf[n] = text[n];
            n++;
        }
        textBuf[n] = 0;
    }
    int w = fontStringSizeu(smallFont, nameBuf, 1000000);
    int w2 = width - w;
    int x2 = x + w;
    int top = y - fontPrintWrapu(x2, y, textBuf, w2, 0xE6, 0x244, 0x15);
    fontColor(color, -1, 0);
    fontPrintWrapu(x, top, nameBuf, width, 0xE6, 0x244, 0x15);
    fontColor(((color & 0xFF) >> 1) | ((color >> 24) << 24) | ((((color >> 16) & 0xFF) >> 1) << 16) | ((color >> 1) & 0x7F00), -1, 0);
    fontPrintWrapu(x2, top, textBuf, w2, 0xE6, 0x244, 0x15);
    return top;
}
#endif
