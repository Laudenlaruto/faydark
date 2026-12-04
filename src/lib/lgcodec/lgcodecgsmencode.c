/* main/lgCodecGSMEncode: LG codec library. */

extern void gsm_decode(int state, void *src, int dst);
extern void gsm_encode(int state, void *src, int dst);

typedef struct {
    unsigned char pad00[0x14];
    int enc;
    int dec;
} GsmCodec;

void gsm_frame_decode(int src, void *dst, GsmCodec *c) { gsm_decode(c->dec, (void *)src, (int)dst); }

void gsm_frame_encode(int src, void *dst, GsmCodec *c) { gsm_encode(c->enc, (void *)src, (int)dst); }
