/* main/lgCodecInit: LG codec library. */

extern void __wrap_free(void *p);
extern void gsm_destroy(int p);

typedef struct {
    unsigned char b[20];
} Codec;
extern Codec g_codecs[];

int lgCodecInit(void) { return 0; }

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
