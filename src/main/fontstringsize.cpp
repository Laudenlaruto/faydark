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

extern unsigned short *vifDirectQWordCount;     // the DIRECT size word of the open VIF packet
extern int engineScissory1;
extern int engineScissory2;
extern char coreLoadingScreenRunning;
extern int drawBucket;
extern unsigned *glistp;
_drawRecord *drawAddToList(void *list, int bucket, _texture *tex, _drawRecord *rec, int mode);

#ifdef NONMATCHING
extern int restrictChars;

// Draft, 32/123 aligned, 0x64 bytes short (same packet-store ordering caveat as fontColor). Starts the font drawing with `font`, queued in
// bucket `bucket`, text color `color` and character alpha `alpha`: opens a DMA packet (qword-aligned DIRECT block, GIF
// tag with the fixed state registers and the color) and the first character run.
void fontStart(Font *font, int bucket, unsigned int color, int alpha)
{
    Packet pk;
    pk.cur = glistp;
    p = pk;
    drawBucket = bucket;
    char *t = (char *)p.cur;
    curFont = font;
    char *a = t + 12;
    restrictChars = 100000;
    fontCharAlpha = alpha;
    p.cur = (unsigned *)a;
    nmChars = 0;
    lastFontColor = color;
    ((unsigned *)t)[2] = 0x11000000;
    p.tag = (unsigned *)t;
    while (((int)a & 0xF) != 0xC)
        *a++ = 0;
    char *gif = a + 4;
    vifDirectQWordCount = (unsigned short *)a;
    *(unsigned long long *)(a + 4) = (unsigned long long)0x8000 << 45;
    *(unsigned long long *)(a + 0xC) = 0xE;
    *(unsigned long long *)(a + 0x1C) = 0x3F;
    *(unsigned long long *)(a + 0x14) = 0;
    *(unsigned long long *)(a + 0x2C) = 6;
    *(unsigned long long *)(a + 0x24) = 0;
    *(unsigned long long *)(a + 0x3C) = 0x14;
    *(unsigned long long *)(a + 0x34) = 1;
    *(unsigned long long *)(a + 0x4C) = 1;
    *(unsigned long long *)(a + 0x5C) = 0x42;
    *(unsigned long long *)(a + 0x54) = 0x44;
    *(unsigned long long *)(a + 0x64) = 0x156;
    *(unsigned long long *)(a + 0x6C) = 0;
    *(unsigned long long *)(a + 0x7C) = 0x47;
    *(unsigned long long *)(a + 0x74) = 0x3001D;
    *(unsigned long long *)(a + 4) |= (((a + 0x84 - gif) >> 3) - 2) >> 1;
    *(unsigned *)a = 0x50000000;
    p.cur = (unsigned *)(a + 0x94);
    *(unsigned *)(a + 0x44) = color;
    *(unsigned *)(a + 0x48) = 0;
    p.gif = (unsigned *)gif;
    reglistLoopCount = (unsigned short *)(a + 0x84);
    *(unsigned long long *)(a + 0x8C) = 0x53;
    *(unsigned long long *)(a + 0x84) = ((unsigned long long)0x24000000 << 32) | 0x8000;
    nmDirectQWords = ((char *)p.cur - gif) >> 4;
    scissored = 0;
}

// Draft, 38/64 aligned, 0x10 bytes short (same packet-store ordering caveat as fontColor; the upstream C writes the
// display list through volatile pointers). Clips the font to the rectangle (x1, y1)-(x2, y2) (x doubled for the GS, so up to 0x280): closes the
// open GIF tag and starts a new one holding the scissor register, then continues the character run after it.
void fontScissor(int x1, int y1, int x2, int y2)
{
    *reglistLoopCount += nmChars * 2;
    if (x2 > 0x280)
        x2 = 0x280;
    if (x1 < 0)
        x1 = 0;
    if (y1 < 0)
        y1 = 0;
    if (y2 >= 0x1C0)
        y2 = 0x1BF;
    unsigned long long *q = (unsigned long long *)p.cur;
    nmDirectQWords += nmChars * 2;
    nmChars = 0;
    q[0] = (unsigned long long)0x8000 << 45;
    q[1] = 0xE;
    q[3] = 0x40;
    q[2] = ((unsigned long long)(x1 * 2)) | ((unsigned long long)(x2 * 2 - 1) << 16) | ((unsigned long long)y1 << 32) |
           ((unsigned long long)y2 << 48);
    p.cur = (unsigned *)(q + 6);
    p.gif = (unsigned *)q;
    q[0] |= 1;
    reglistLoopCount = (unsigned short *)(q + 4);
    q[5] = 0x53;
    q[4] = ((unsigned long long)0x24000000 << 32) | 0x8000;
    scissored = 1;
    nmDirectQWords += 3;
}

void _fontPrintu(int x, int y, unsigned short *text, int n);

extern int fontLastPrintedPosition;     // how many characters of the text the last wrapped print drew
extern int restrictChars;
extern int GLISTSIZE;
extern unsigned long long *gstart;
extern int engineFullFrameMode;
extern int scanMask;
void subfontPrintu(int x, int y, unsigned short *text, int n);

// Closes the characters queued under the open GIF tag and opens a new one whose first register write is the scan mask
// word `mask` (register 0x22), as fontColor does for a color.
static void fontScanRun(unsigned long long mask)
{
    unsigned long long *q = (unsigned long long *)p.cur;
    *reglistLoopCount += nmChars * 2;
    nmDirectQWords += nmChars * 2;
    nmChars = 0;
    q[0] = (unsigned long long)0x8000 << 45;
    q[1] = 0xE;
    q[2] = mask;
    q[3] = 0x22;
    p.cur = (unsigned *)(q + 6);
    p.gif = (unsigned *)q;
    q[0] |= 1;
    reglistLoopCount = (unsigned short *)(q + 4);
    q[5] = 0x53;
    q[4] = ((unsigned long long)0x24000000 << 32) | 0x8000;
    nmDirectQWords += 3;
}

#include "texture.h"
extern unsigned char D_0048698B;        // character alpha used when fontCharAlpha is -1
int engineGetField();
void drawTexture(Packet &pk, int a, int b, int c, int d, int e, int f, int g, int h);

// Draft, 118/341 aligned, 0x1C bytes long (same packet-store ordering caveat as fontColor; the arguments of the drawTexture overload
// that m2c lost are passed as zeros). Draws up to `n` characters of 16-bit text at (x, y) with the current font: each
// glyph (looked up from the 8-bit table, or searched in the glyph list above 255) adds its quad to the packet, moves
// the pen by its advance and by the kerning of the previous glyph; the glyphs 0x5B..0x68 are drawn dimmed. Rows are
// 1/16 pixel (doubled in x with supersampling, which also shifts odd lines by a field).
void subfontPrintu(int x, int y, unsigned short *text, int n)
{
    if ((unsigned)(y + 100) < 0x385U && n != 0) {
        int prevGlyph = -1;
        int dimmed = 0;
        int fieldShift;
        int unitShift;
        int penStep;
        int px;
        int py;
        if (supersampleMode) {
            py = y * 16 + 0x7200;
            px = (x << 5) + 0x5800;
            if (py & 0x10) {
                py = !(engineGetField() & 1) ? y * 16 + 0x71F0 : y * 16 + 0x7210;
                fieldShift = (engineGetField() & 1) ? (curFont->texture->height >> 1) * 16 : -4;
            } else if (engineGetField() & 1) {
                fieldShift = 0;
            } else {
                fieldShift = (curFont->texture->height >> 1) * 16 - 4;
            }
            penStep = 5;
            unitShift = 3;
        } else {
            fieldShift = 0;
            penStep = 4;
            px = x * 16 + 0x6C00;
            unitShift = 4;
            py = y * 16 + 0x7200;
        }
        while (*text) {
            Font *f = curFont;
            unsigned short c = *text;
            unsigned short g = 0x7FF;
            if (c != '\n') {
                if (c >= 0x100) {
                    g = 0;
                    for (int i = 0; i < f->nmGlyphs; i++) {
                        if (f->glyphs[i].code == c) {
                            g = i;
                            break;
                        }
                    }
                } else {
                    short idx = f->glyphOf[c];
                    g = idx >= 0 ? idx : f->glyphOf['-'];
                }
            }
            if (g != 0x7FF) {
                if (g > 0) {
                    FontGlyph *gl = &f->glyphs[g];
                    int u0 = gl->f02 * 16;
                    int w0 = gl->f06 << unitShift;
                    int v0 = gl->f04 * 16;
                    int w1 = gl->f08 << unitShift;
                    int dy = gl->f0A << unitShift;
                    if (gl->kern >= 0) {
                        FontKern *k = &f->kerns[gl->kern];
                        if (k->cur == g) {
                            while (k->prev != prevGlyph) {
                                k++;
                                if (k->cur != g)
                                    break;
                            }
                            if (k->cur == g && k->prev == prevGlyph)
                                px += supersampleMode ? k->amount * 16 : k->amount * 8;
                        }
                    }
                    if ((unsigned)(g - 0x5B) >= 0xEU) {
                        if (dimmed) {
                            dimmed = 0;
                            fontColor(lastFontColor, lastFontCharAlpha, 0);
                        }
                    } else {
                        dimmed = 1;
                        fontColor((((fontCharAlpha == -1) ? D_0048698B : (unsigned char)fontCharAlpha) << 24) | 0x606060,
                                  -1, 1);
                    }
                    if (engineFullFrameMode) {
                        drawTexture(p, curFont->texture->height, px, py + dy * 2, v0, w1, 0, 0, 0);
                        px += f->glyphs[g].advance << 5;
                    } else if (supersampleMode) {
                        unsigned long long *q = (unsigned long long *)p.cur;
                        q[0] = (((long long)(fieldShift + w0 + 4)) << 16) | (u0 + 4);
                        q[1] = px | ((long long)(py + dy * 2) << 16);
                        q[2] = (((long long)(fieldShift + w1 + 4)) << 16) | (v0 + 4);
                        q[3] = (px + (v0 - u0) * 2) | ((long long)(py + (dy + (w1 - w0)) * 2) << 16);
                        p.cur = (unsigned *)(q + 4);
                        px += f->glyphs[g].advance << 5;
                    } else {
                        int top = py + dy;
                        unsigned long long *q = (unsigned long long *)p.cur;
                        q[0] = (((long long)(w0 + 8)) << 16) | (u0 + 8);
                        q[3] = ((px + v0) - u0) | ((long long)(top + (w1 - w0)) << 16);
                        q[1] = px | ((long long)top << 16);
                        q[2] = (((long long)(w1 + 8)) << 16) | (v0 + 8);
                        p.cur = (unsigned *)(q + 4);
                        px += f->glyphs[g].advance * 16;
                    }
                    nmChars++;
                } else {
                    px += f->glyphs[0].advance << penStep;
                }
            }
            prevGlyph = g;
            text++;
            n--;
            if (n == 0 || !*text)
                break;
        }
        if (dimmed)
            fontColor(lastFontColor, lastFontCharAlpha, 0);
    }
}

// Draft, 24/172 aligned, 0xD0 bytes short (retail has the run opening expanded three times in place, here a static
// function; same packet-store ordering caveat as fontColor). Prints `n` characters of 16-bit text at (x, y):
// in interlaced (full-frame) mode as the two fields one after the other, each under its own scan mask word (2 then 3,
// 0 afterwards), otherwise straight with subfontPrintu; only if the display list has room.
void _fontPrintu(int x, int y, unsigned short *text, int n)
{
    if (GLISTSIZE - ((unsigned long long *)glistp - gstart) >= 6000) {
        if (!engineFullFrameMode) {
            subfontPrintu(x, y, text, n);
            return;
        }
        fontScanRun(2);
        scanMask = 2;
        subfontPrintu(x, y, text, n);
        fontScanRun(3);
        scanMask = 3;
        subfontPrintu(x, y, text, n);
        fontScanRun(0);
        scanMask = 0;
    }
}

// Draft, 71/158 aligned, same size. Prints `text` left-aligned at x, word-wrapped to `maxWidth` pixels (a word longer than the
// line is cut where it no longer fits), lines `lineHeight` apart; only the lines between clipTop and clipBottom are
// drawn and no more than restrictChars characters in all (fontLastPrintedPosition is how many were drawn). Returns the
// height used.
int fontPrintWrapu(int x, int y, unsigned short *text, int maxWidth, int clipTop, int clipBottom, int lineHeight)
{
    int startY = y;
    fontLastPrintedPosition = 0;
    unsigned short *lineStart = text;
    unsigned short *p = text;
    int lineWidth = 0;
    int done = 0;
    int full = 0;
    if (*lineStart) {
        do {
            unsigned short *e = p;
            if (language == 5) {
                if (*p)
                    e = p + 1;
            } else {
                for (;;) {
                    unsigned short c = *e;
                    if (c && c != ' ' && c != '\n') {
                        if (_fontStringSizeu(curFont, p, e - p) < maxWidth) {
                            e++;
                            continue;
                        }
                        e--;
                        c = *e;
                    }
                    if (c == ' ')
                        e++;
                    break;
                }
            }
            int w = _fontStringSizeu(curFont, p, e - p);
            int total = lineWidth + w;
            if (total >= maxWidth) {
                int n = p - lineStart;
                int room = restrictChars - done;
                int cnt = room >= n ? n : room;
                if (clipTop < y && y < clipBottom && !full) {
                    _fontPrintu(x, y, lineStart, cnt);
                    fontLastPrintedPosition = done + cnt;
                }
                done += cnt;
                lineStart = p;
                if (done >= restrictChars)
                    full = 1;
                total = w;
                y += lineHeight;
            }
            lineWidth = total;
            if (*e == '\n') {
                lineWidth += 1000000;
                e++;
            }
            p = e;
        } while (*p);
    }
    if (lineStart < p) {
        if (clipTop < y && y < clipBottom && !full) {
            int n = p - lineStart;
            int room = restrictChars - done;
            int cnt = room >= n ? n : room;
            _fontPrintu(x, y, lineStart, cnt);
            fontLastPrintedPosition = done + cnt;
        }
        y += lineHeight;
    }
    return y - startY;
}

// Draft, 99/147 aligned, 0x18 bytes long (the 16-bit text version of fontPrintWrapCentered above). Prints `text` word-wrapped to
// `maxWidth` pixels with every line centred on `cx`, lines `lineHeight` apart; only the lines between clipTop and
// clipBottom are drawn. Returns the height used.
int fontPrintWrapCenteredu(int cx, int y, unsigned short *text, int maxWidth, int clipTop, int clipBottom, int lineHeight)
{
    int startY = y;
    int lineWidth = 0;
    unsigned short *lineStart = text;
    unsigned short *p = text;
    unsigned short c = *p;
    while (c) {
        unsigned short *e;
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
        int w = _fontStringSizeu(curFont, p, e - p);
        if (lineWidth + w >= maxWidth) {
            if (clipTop < y && y < clipBottom) {
                int len = p - lineStart;
                _fontPrintu(cx - (_fontStringSizeu(curFont, lineStart, len) >> 1), y, lineStart, len);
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
            int len = p - lineStart;
            _fontPrintu(cx - (_fontStringSizeu(curFont, lineStart, len) >> 1), y, lineStart, len);
        }
        y += lineHeight;
    }
    return y - startY;
}

// Draft, 39/68 aligned, 0x10 bytes long. Ends the font drawing: puts the full-screen scissor back if one was set, patches the DMA sizes
// of the open packet (the DIRECT size, the REGLIST loop count and the tag word, closed as in modelEndPacket) and queues
// the packet with the font's texture unless the loading screen is running.
void fontEnd()
{
    if (scissored)
        fontScissor(0, engineScissory1, 0x280, engineScissory2);
    unsigned *cur = p.cur;
    unsigned *tag = p.tag;
    *vifDirectQWordCount = nmDirectQWords + nmChars * 2;
    unsigned long long word = (((((cur + 4) - tag) * 4 >> 3) - 2) >> 1) | 0x10000000;
    *(unsigned long long *)tag = word;
    *reglistLoopCount += nmChars * 2;
    if (((word >> 28) & 7) == 1) {
        *(unsigned long long *)tag = (word & 0x8FFFFFFF) | 0x60000000;
    } else {
        p.tag = 0;
        p.cur = cur + 4;
        ((unsigned long long *)cur)[1] = 0;
        ((unsigned long long *)cur)[0] = 0x60000000;
    }
    if (!coreLoadingScreenRunning) {
        unsigned *list = glistp;
        glistp = p.cur;
        drawAddToList(list, drawBucket, curFont->texture, 0, 1);
    }
}
#endif
