// Unit main/lgKbdOpen: the Logitech USB keyboard/mouse driver (C names, no mangling).
extern "C" {

int lgIsBitSet(unsigned char *a, int b)
{
    int i = b / 8;
    int m = 1 << (b - i * 8);
    return (a[i] & m) != 0;
}

int lgIsKeyPressed(unsigned char *a, int b)
{
    unsigned char bit = b;
    int m = 1 << (bit & 7);
    return (a[bit >> 3] & m) != 0;
}

extern char GLibData[];

int lgKbdEnumHint(int *p)
{
    if (!p)
        return 0x80000004;
    char *g = GLibData;
    *p = *(int *)(g + 0x64);
    *(int *)(g + 0x64) = 0;
    return 0;
}

int lgMouseEnumHint(int *p)
{
    if (!p)
        return 0x80000004;
    char *g = GLibData;
    *p = *(int *)(g + 0x68);
    *(int *)(g + 0x68) = 0;
    return 0;
}

}

extern "C" {

extern char KbdMapTable[];
int qsort_translate_table(void *table, int lo, int hi);

int lgKbdSetupTranslationTable(void *table, int count)
{
    if (!table || !count)
        return 0x80000004;
    char *g = GLibData;
    *(void **)(g + 0x7C) = table;
    *(int *)(g + 0x84) = count;
    qsort_translate_table(table, 0, count - 1);
    return 0;
}

int lgKbdResetTranslationTable(void)
{
    char *p = KbdMapTable;
    int n = 0x4B;
    if (p) {
        char *g = GLibData;
        *(int *)(g + 0x84) = n;
        *(void **)(g + 0x7C) = p;
        qsort_translate_table(p, 0, n - 1);
    }
    return 0;
}

}
