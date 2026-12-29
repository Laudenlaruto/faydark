/* main/lgCodecInit: LG codec library. */

extern void __wrap_free(void *p);
extern void gsm_destroy(void *p);

typedef struct {
    int w[5];
} Codec;
extern Codec g_codecs[];

extern int min(int a, int b);
extern void *memcpy(void *dst, const void *src, unsigned int n);
extern int lgCodecGSMEncode(int, int, int, int, int);
extern int lgCodecGSMDecode(int, int, int, int, int);

extern void *__wrap_malloc(unsigned int size);
extern void *memset(void *p, int c, unsigned int n);
extern void *gsm_create(void);
extern int gsm_option(void *s, int opt, int *val);

typedef struct {
    Codec info;
    void *enc;
    void *dec;
    unsigned char rest[0x188 - 0x1C];
} CodecInst;

int lgCodecInit(void) { return 0; }

#ifdef NONMATCHING
/* NONMATCHING 75/77 (same size): retail keeps the c->dec store in the delay slot of the gsm_option call, ours stores
   it before the call. `int *out` gets the *out store after the struct copy. */
/* Finds the codec table entry for `id`; GSM (0x12C) gets an encoder/decoder state pair. */
int lgCodecOpen(int id, int *out)
{
    int idx = -1;
    int i;
    CodecInst *c;
    int opt;

    for (i = 0; i < 2; i++) {
        if (*(int *)&g_codecs[i] == id) {
            idx = i;
            break;
        }
    }
    if (idx == -1)
        return 0x80000004;
    if (id == 0x12C) {
        c = __wrap_malloc(0x188);
        opt = 1;
        memset(c, 0, 0x188);
        c->enc = gsm_create();
        c->dec = gsm_create();
        gsm_option(c->enc, 3, &opt);
        c->info = g_codecs[idx];
        *out = (int)c;
    }
    return 0;
}
#endif

#ifdef NONMATCHING
/* NONMATCHING 101/116 aligned (112 instructions): retail gives the results of the three tests for "nothing to do" to two copies of the same block
   (0x2EB518 goes to the second), ours merges others; and the registers of `step` and `left` are changed over ($s2, $s3).
   lgFrameEncode (the mirror image, with the "bytes provided" printf check) follows below. */
/* Feeds `inlen` bytes of PCM into the frame buffer `buf`, calling `cb` for every completed frame of `frame` samples. */
int lgFrameDecode(char *in, int inlen, char *out, int *outlen, char *buf, int bufsize, int *fill, int ch,
                  int frame, int (*cb)(char *, char *, int), int cbarg)
{
    int n = 0;
    int left, frames, step, c, samples;

    if (in == 0 || out == 0 || (*outlen & 1)) {
        *outlen = 0;
        return 0x80000004;
    }
    if (inlen == 0) {
        *outlen = 0;
    } else if (*outlen == 0) {
        *outlen = 0;
    } else {
        samples = inlen;
        left = *outlen;
        frames = samples / frame;
        if (frames <= 0) {
            *outlen = 0;
        } else {
            step = ch * 2;
            samples = min(min(left / step, frames) * ch * 2, samples);
            memset(out, 0, *outlen);
            *outlen = 0;
            for (;;) {
                c = min(frame - *fill, samples);
                memcpy(buf + *fill, in, c);
                in += c;
                *fill += c;
                if (*fill == frame && (unsigned)left >= step) {
                    n += ch;
                    cb(buf, out, cbarg);
                    samples -= frame;
                    *fill = 0;
                    left -= n * 2;
                    out += step;
                } else {
                    break;
                }
            }
            *outlen = n * 2;
        }
    }
    return 0;
}
#endif

#ifdef NONMATCHING
extern int printf(const char *fmt, ...);

/* NONMATCHING 106/121 aligned, same size: retail sends the first test for "nothing to do" to the block of the second one (0x2EB338), and the registers of
   `out` and `left` are changed over ($s2, $s3). With both tests in one condition the first is right, but the registers of `outlen` and `buf` change as well. */
/* Splits `inlen` bytes of PCM into frames of `frame` samples, calling `cb` for every completed frame. */
int lgFrameEncode(char *in, int inlen, char *out, int *outlen, char *buf, int bufsize, int *fill, int frame,
                  int ch, int (*cb)(char *, char *, int), int cbarg)
{
    int n = 0;
    int cap, samples, frames, left, c;

    if (in == 0 || out == 0 || (inlen & 1)) {
        *outlen = 0;
        return 0x80000004;
    }
    if (inlen == 0) {
        *outlen = 0;
        return 0;
    }
    if (*outlen == 0) {
        *outlen = 0;
        return 0;
    }
    cap = *outlen;
    samples = inlen / 2;
    frames = samples / frame;
    if (*fill != 0 && cap % ch != 0)
        frames++;
    if (cap < frames * ch) {
        printf("ERROR: bytes provided = %d. Need=%d\n", cap, frames * ch);
        *outlen = 0;
        return 0x80000004;
    }
    memset(out, 0, cap);
    left = samples;
    *outlen = 0;
    for (;;) {
        c = min(frame - *fill, left);
        memcpy(buf + *fill * 2, in, c * 2);
        in += c * 2;
        left -= c;
        *fill += c;
        if (*fill == frame) {
            n += cb(buf, out, cbarg);
            out += ch;
            *fill = 0;
            memset(buf, 0, bufsize);
        } else {
            break;
        }
    }
    *outlen = n;
    return 0;
}
#endif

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

int lgCodecClose(CodecInst *c)
{
    if (c->info.w[0] == 0x12C) {
        gsm_destroy(c->enc);
        gsm_destroy(c->dec);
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
