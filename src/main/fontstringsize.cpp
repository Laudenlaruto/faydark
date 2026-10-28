// Unit main/fontStringSize: the public font entry points.
#include "font.h"

int fontStringSize(Font *f, char *text, int arg)
{
    return _fontStringSize(f, text, arg);
}

int fontStringSizeu(Font *f, unsigned short *text, int arg)
{
    return _fontStringSizeu(f, text, arg);
}

void fontPrintu(int x, int y, unsigned short *text, int color)
{
    _fontPrintu(x, y, text, color);
}
