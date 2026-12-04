/* main/lgCodecGSMEncode: LG codec library. */

extern void gsm_decode(int state, void *src, int dst);
extern void gsm_encode(int state, void *src, int dst);

typedef struct {
    unsigned char pad00[0x14];
    int enc;
    int dec;
} GsmCodec;

extern int lgFrameEncode(int, int, int, int, int, int, int, int, int, void *, int);
extern int lgFrameDecode(int, int, int, int, int, int, int, int, int, void *, int);
extern void gsm_frame_encode(int src, void *dst, GsmCodec *c);
extern void gsm_frame_decode(int src, void *dst, GsmCodec *c);

void lgCodecGSMEncode(int c, int a1, int a2, int a3, int a4)
{
    lgFrameEncode(a1, a2, a3, a4, c + 0x1C, 0x140, c + 0x15C, 0xA0, 0x21, (void *)gsm_frame_encode, c);
}

void lgCodecGSMDecode(int c, int a1, int a2, int a3, int a4)
{
    lgFrameDecode(a1, a2, a3, a4, c + 0x160, 0x21, c + 0x184, 0xA0, 0x21, (void *)gsm_frame_decode, c);
}

void gsm_frame_decode(int src, void *dst, GsmCodec *c) { gsm_decode(c->dec, (void *)src, (int)dst); }

void gsm_frame_encode(int src, void *dst, GsmCodec *c) { gsm_encode(c->enc, (void *)src, (int)dst); }
