// Font printing (unit main/fontStringSize).
#ifndef FONT_H
#define FONT_H

// One glyph of a font (16 bytes), as far as the size code reads it.
struct FontGlyph {
    char pad00[0x0C];
    short advance;                  // 0x0C: width in 1/16 pixel
    short kern;                     // 0x0E: index of its first kerning entry, or -1
};

// A kerning entry (6 bytes): after glyph `prev`, glyph `cur` moves by `amount` (entries of one glyph are consecutive).
struct FontKern {
    unsigned short prev;            // 0x00
    unsigned short cur;             // 0x02
    short amount;                   // 0x04
};

struct Font {
    char pad00[0x08];
    FontGlyph *glyphs;              // 0x08
    FontKern *kerns;                // 0x0C
    char pad10[0x04];
    short glyphOf[256];             // 0x14: glyph number of each 8-bit character (0 = none)
};

extern char supersampleMode;
extern Font *curFont;
extern char language;               // 5 = Japanese (a "word" is one character)

void ustrcpy(unsigned short *dst, char *src);
int fontPrintWrapCentered(int cx, int y, char *text, int maxWidth, int clipTop, int clipBottom, int lineHeight);

int _fontStringSize(Font *f, char *text, int arg);
int _fontStringSizeu(Font *f, unsigned short *text, int arg);
void _fontPrintu(int x, int y, unsigned short *text, int color);

void fontPrintf(int x, int y, char *fmt, ...);
int fontStringSize(Font *f, char *text, int arg);
int fontStringSizeu(Font *f, unsigned short *text, int arg);
void fontPrintu(int x, int y, unsigned short *text, int color);

#endif
