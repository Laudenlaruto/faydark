// Font printing (unit main/fontStringSize).
#ifndef FONT_H
#define FONT_H

struct Font;

int _fontStringSize(Font *f, char *text, int arg);
int _fontStringSizeu(Font *f, unsigned short *text, int arg);
void _fontPrintu(int x, int y, unsigned short *text, int color);

void fontPrintf(int x, int y, char *fmt, ...);
int fontStringSize(Font *f, char *text, int arg);
int fontStringSizeu(Font *f, unsigned short *text, int arg);
void fontPrintu(int x, int y, unsigned short *text, int color);

#endif
