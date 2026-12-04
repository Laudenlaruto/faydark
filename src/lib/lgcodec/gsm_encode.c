/* main/gsm_encode: LG codec library. */

typedef struct {
    unsigned char pad[0x8C0];
    long long a;
    long long b;
    int c;
} GsmPre;

extern long long __muldi3(long long a, long long b);

/* High-pass filters 160 input samples (offset removal), writing the 64-bit results. */
void Gsm_Preprocess(GsmPre *s, unsigned short *in, long long *out)
{
    long long prev = s->a;
    long long acc = s->b;
    long long phase = s->c;
    long long cur;
    int i;
    for (i = 0x9F; i != -1; i--) {
        long long d;
        long long r;
        cur = ((int)(*in++ << 16) >> 19) * 4;
        d = cur - prev;
        prev = cur;
        acc += d << 15;
        r = __muldi3(phase, -0x7000) >> 15;
        phase = (acc + 0x4000) >> 15;
        *out++ = phase + r;
    }
    s->a = cur;
    s->b = acc;
    s->c = (int)phase;
}
