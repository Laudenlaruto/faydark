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
