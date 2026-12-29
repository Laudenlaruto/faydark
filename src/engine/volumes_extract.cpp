// extract: a number between two separators of a line of text.

static inline const char *find(const char *text, unsigned int size, char wanted)
{
    for (unsigned int i = 0; i < size; i++) {
        if (text[i] == wanted)
            return text + i;
        if (!text[i])
            return 0;
    }
    return 0;
}

static inline int parse(const char *text, unsigned int size)
{
    int value = 0;
    for (unsigned int i = 0; i < size; i++) {
        if (text[i] >= '0' && text[i] <= '9')
            value = value * 10 + (text[i] - '0');
        else
            return -1;
    }
    return value;
}

#ifdef NONMATCHING
// 49/71: the loop that makes the number.
// -1 if there is none.
int extract(const char *text, int size, char separator)
{
    const char *from = find(text, size, separator);
    if (!from || from - text + 2 >= size)
        return -1;
    from++;
    const char *to = find(from, size - (from - text), separator);
    if (!to)
        return -1;
    return parse(from, to - from);
}
#endif
