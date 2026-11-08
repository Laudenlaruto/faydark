// Unit main/fontStringSize: the public font entry points.
#include "font.h"

typedef char *va_list;      // no <stdarg.h> in the build
#define va_start(ap, last) ((ap) = (va_list)__builtin_next_arg(last))
extern "C" int vsprintf(char *buf, const char *fmt, va_list ap);
void ustrcpy(unsigned short *dst, char *src);

#ifdef NONMATCHING
// 9/45 aligned, 0xa0 against retail's 0xb4: retail keeps the va_list in a stack slot (stores it at sp+0 before the
// vsprintf call and keeps one more register) as if `ap` were volatile (the upstream C declares `char *volatile ap`);
// no <stdarg.h> in the build, so va_start is spelled with __builtin_next_arg.
// printf to the screen: the text is formatted, widened to UTF-16 and printed with the default color.
void fontPrintf(int x, int y, char *fmt, ...)
{
    char text[0x400];
    unsigned short wide[0x400];
    va_list ap;
    va_start(ap, fmt);
    vsprintf(text, fmt, ap);
    ustrcpy(wide, text);
    fontPrintu(x, y, wide, 100000);
}
#endif

#ifdef NONMATCHING
// 33/65 aligned, 0x110 vs 0x10c: the logic is retail's (g <= 0 uses glyph 0; kerning run of the glyph); retail walks the
// kerning run with a second pointer (v1 = &k[1].cur) and keeps `width` in t1 where ours uses another register.
// Tried: do/while vs while loop, `amount << (ss ? 4 : 3)`, glyph pointer vs index; permuter 2 minutes without gain.
// The width in pixels of the first `n` characters of text (stops at the end of the string), with the kerning of each
// pair of glyphs; widths are in 1/16 pixel inside (kerning in 1/8 unless supersampling).
int _fontStringSize(Font *f, char *text, int n)
{
    int width = 0;
    int prev = -1;
    if (!n)
        return 0;
    if (!*text)
        return 0;
    do {
        int g = f->glyphOf[(unsigned char)*text];
        if (g <= 0) {
            width += f->glyphs[0].advance << 4;
        } else {
            if (f->glyphs[g].kern >= 0) {
                FontKern *k = &f->kerns[f->glyphs[g].kern];
                if (k->cur == g) {
                    do {
                        if (k->prev == prev) {
                            if (supersampleMode)
                                width += k->amount << 4;
                            else
                                width += k->amount << 3;
                            break;
                        }
                        k++;
                    } while (k->cur == g);
                }
            }
            width += f->glyphs[g].advance << 4;
        }
        prev = g;
        n--;
        text++;
    } while (n != 0 && *text);
    return width >> 4;
}
#endif

#ifdef NONMATCHING
// 17/50 aligned, 0xc8 vs retail's 0xb8: retail keeps the tag word read-modify-write (ld/or/sd of q[0] after the
// other stores) and reloads nmChars/nmDirectQWords at the second use, as if the packet writes could alias them; ours
// folds the `|= 1` into the constant and orders the stores differently. The tag is not yet written the way the original
// macro did.
// Closes the characters queued under the open GIF tag and starts a new one that draws in `color` (its alpha is `alpha`);
// unless `keep`, the color becomes the one fontEnd restores.
void fontColor(unsigned color, int alpha, int keep)
{
    unsigned long long *q = (unsigned long long *)p.cur;
    *reglistLoopCount += nmChars * 2;
    nmDirectQWords += nmChars * 2;
    nmChars = 0;
    q[0] = (unsigned long long)0x8000 << 45;
    q[1] = 0xE;
    ((unsigned *)&q[2])[0] = color;
    ((unsigned *)&q[2])[1] = 0;
    q[3] = 1;
    q[0] |= 1;
    p.cur = (unsigned *)(q + 6);
    reglistLoopCount = (unsigned short *)&q[4];
    q[5] = 0x53;
    q[4] = ((unsigned long long)0x24000000 << 32) | 0x8000;
    p.gif = (unsigned *)q;
    nmDirectQWords += 3;
    if (!keep) {
        lastFontColor = color;
        lastFontCharAlpha = alpha;
        fontCharAlpha = alpha;
    }
}
#endif

#ifdef NONMATCHING
// 34/93 aligned, 0x188 vs retail's 0x180: the logic is retail's (same kerning walk as _fontStringSize), but retail keeps
// the constants 10 and 0x7FF out of the loop-invariant set (it rebuilds them in the delay slot / at the compare) and
// keeps `f` itself in a register where ours hoists f + 4; that moves every register after it.
// The width in pixels of the first `n` characters of 16-bit text, as _fontStringSize; the characters below 256 use the
// font's table (an unknown one takes the glyph of '-'), the others are searched in the glyph list, and a newline adds
// nothing.
int _fontStringSizeu(Font *f, unsigned short *text, int n)
{
    int width = 0;
    int prev = -1;
    if (!n)
        return 0;
    if (!*text)
        return 0;
    do {
        unsigned short c = *text;
        unsigned short g;
        if (c == '\n') {
            g = 0x7FF;
        } else if (c < 256) {
            g = f->glyphOf[c];
            if ((short)g < 0)
                g = f->glyphOf['-'];
        } else {
            g = 0;
            int count = f->nmGlyphs;
            if (count > 0) {
                FontGlyph *p = f->glyphs;
                int i = 0;
                do {
                    if (p->code == c) {
                        g = i;
                        break;
                    }
                    p++;
                    i++;
                } while (i < count);
            }
        }
        if (g != 0x7FF) {
            if (g == 0) {
                width += f->glyphs[0].advance << 4;
            } else {
                if (f->glyphs[g].kern >= 0) {
                    FontKern *k = &f->kerns[f->glyphs[g].kern];
                    if (k->cur == g) {
                        do {
                            if (k->prev == prev) {
                                if (supersampleMode)
                                    width += k->amount << 4;
                                else
                                    width += k->amount << 3;
                                break;
                            }
                            k++;
                        } while (k->cur == g);
                    }
                }
                width += f->glyphs[g].advance << 4;
            }
            prev = g;
        }
        n--;
        text++;
    } while (n != 0 && *text);
    return width >> 4;
}
#endif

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

#ifdef NONMATCHING
// 105/154 aligned, 0x278 vs 0x268: the logic is retail's (language 5 wraps after every character; a newline adds a
// million to the line width to force a break). Retail loads the current character with lbu into two registers (one used
// as a char through sll/sra, one as the loop test) and tests the first char of a word through them; plain `char c` gives
// lb and a different branch layout. `unsigned char` + `char` copies are worse (86/156).
// Prints the text word-wrapped to maxWidth, every line centered on cx, lineHeight apart; a line is only drawn when its y
// is between clipTop and clipBottom. Returns the height used.
int fontPrintWrapCentered(int cx, int y, char *text, int maxWidth, int clipTop, int clipBottom, int lineHeight)
{
    int startY = y;
    int lineWidth = 0;
    char *lineStart = text;
    char *p = text;
    char c = *p;
    while (c) {
        char *e;
        if (language == 5) {
            e = p;
            if (c)
                e = p + 1;
        } else {
            e = p;
            if (c && c != ' ' && c != '\n') {
                e++;
                while (*e && *e != ' ' && *e != '\n')
                    e++;
            }
            if (*e == ' ')
                e++;
        }
        int w = _fontStringSize(curFont, p, e - p);
        if (lineWidth + w >= maxWidth) {
            if (clipTop < y && y < clipBottom) {
                unsigned short buf[0x400];
                int len = p - lineStart;
                int x = cx - (_fontStringSize(curFont, lineStart, len) >> 1);
                ustrcpy(buf, lineStart);
                _fontPrintu(x, y, buf, len);
            }
            lineStart = p;
            y += lineHeight;
            lineWidth = w;
        } else {
            lineWidth += w;
        }
        if (*e == '\n') {
            lineWidth += 1000000;
            e++;
        }
        p = e;
        c = *p;
    }
    if (lineStart < p) {
        if (clipTop < y && y < clipBottom) {
            unsigned short buf[0x400];
            int len = p - lineStart;
            int x = cx - (_fontStringSize(curFont, lineStart, len) >> 1);
            ustrcpy(buf, lineStart);
            _fontPrintu(x, y, buf, len);
        }
        y += lineHeight;
    }
    return y - startY;
}
#endif
