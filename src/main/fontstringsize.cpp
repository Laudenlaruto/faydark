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
