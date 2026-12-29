// MakeBirthdayString: a day of birth as the server wants it, month/day/year.
#define BASICSTRING_CONVERT
#include "basicstring.h"

extern "C" int sprintf(char *out, const char *format, ...);

const char *GetMonthCode(const char *month);

static inline WString Widen(const String &text)
{
    WString wide;
    wide.resize(text.length());
    int i = 0;
    String::const_iterator end = text.end();
    for (String::const_iterator c = text.begin(); c != end; ++c)
        wide[i++] = *c;
    return wide;
}

static inline const char *TwoDigits(const char *number)
{
    static char buf[4];
    if (!number[1]) {
        sprintf(buf, "0%c", number[0]);
        return buf;
    }
    return number;
}

WString MakeBirthdayString(const char *day, const char *month, const char *year)
{
    const char *code = GetMonthCode(month);
    char text[128];
    day = TwoDigits(day);
    sprintf(text, "%s/%s/%s", code, day, year);
    return Widen(String(text)) + (unsigned short)0;
}
