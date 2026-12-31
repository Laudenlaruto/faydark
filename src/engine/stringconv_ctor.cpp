// StringConv: a number as text.
#include "stringconv.h"

extern "C" {
double log10(double x);
int snprintf(char *to, __SIZE_TYPE__ size, const char *format, ...);
}

StringConv::StringConv(int number)
{
    int size = 2;
    int sign = 1;
    if (number < 0) {
        size = 3;
        number = -number;
        sign = -1;
    }
    if (number > 0)
        size = (int)(size + log10(number) + 1.0);
    char *buffer = new char[size];
    snprintf(buffer, size, "%d", number * sign);
    text.assign(buffer);
    delete[] buffer;
}
