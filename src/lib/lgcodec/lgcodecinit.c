/* main/lgCodecInit: LG codec library. */

extern void __wrap_free(void *p);
extern void gsm_destroy(int p);

typedef struct {
    unsigned char b[20];
} Codec;
extern Codec g_codecs[];

extern int min(int a, int b);
extern void *memcpy(void *dst, const void *src, unsigned int n);
extern int lgCodecGSMEncode(int, int, int, int, int);
extern int lgCodecGSMDecode(int, int, int, int, int);

int lgCodecInit(void) { return 0; }

int lgCodecEncode(int *c, int a1, int a2, int a3, int *a4)
{
    int t;
    if (c == 0)
        return 0x80000004;
    t = *c;
    if (t != 0xA) {
        if (t != 0x12C)
            return 0x80000000;
        return lgCodecGSMEncode((int)c, a1, a2, a3, (int)a4);
    }
    if (a3 == 0 || a1 == 0)
        return 0x80000004;
    {
        int n = min(a2, *a4);
        memcpy((void *)a3, (void *)a1, n);
        *a4 = n;
        return 0;
    }
}

int lgCodecDecode(int *c, int a1, int a2, int a3, int *a4)
{
    int t;
    if (c == 0)
        return 0x80000004;
    t = *c;
    if (t != 0xA) {
        if (t != 0x12C)
            return 0x80000000;
        return lgCodecGSMDecode((int)c, a1, a2, a3, (int)a4);
    }
    if (a3 == 0 || a1 == 0)
        return 0x80000004;
    {
        int n = min(a2, *a4);
        memcpy((void *)a3, (void *)a1, n);
        *a4 = n;
        return 0;
    }
}

int lgCodecClose(void *c)
{
    if (*(int *)c == 0x12C) {
        gsm_destroy(*(int *)((char *)c + 0x14));
        gsm_destroy(*(int *)((char *)c + 0x18));
        __wrap_free(c);
    }
    return 0;
}

Codec *lgCodecEnumerate(int x)
{
    Codec *p;
    if (x >= 0) {
        int max = 1;
        p = &g_codecs[x];
        if (x <= max)
            return p;
    }
    return 0;
}
