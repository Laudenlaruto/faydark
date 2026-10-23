// Centered font printing and interrupt teardown.
struct Font;

extern Font *curFont;
extern int vif0HID;
extern int vif1HID;
extern int gifHID;
extern int gsHID;

int _fontStringSize(Font *f, char *text, int arg);
int _fontStringSizeu(Font *f, unsigned short *text, int arg);
void _fontPrintu(int x, int y, unsigned short *text, int color);
void ustrcpy(unsigned short *dst, char *src);

extern "C" int RemoveDmacHandler(int ch, int id);
extern "C" int DisableDmac(int ch);
extern "C" int RemoveIntcHandler(int cause, int id);
extern "C" int DisableIntc(int cause);

struct Matrix34 {
    float m[12];
};

struct Matrix44 {
    float m[16];
};

struct Point3 {
    float x, y, z;
};

struct Box {
    Point3 min;
    Point3 max;
};

extern const float D_0047FF20;
extern const float D_0047FF24;

void boxSetEmpty(Box *b)
{
    float lo = D_0047FF20;
    float hi = D_0047FF24;
    b->min.x = lo;
    b->min.y = lo;
    b->max.x = hi;
    b->max.y = hi;
    b->min.z = lo;
    b->max.z = hi;
}

void boxAdd(Box *a, Box *b)
{
    if (b->min.x < a->min.x)
        a->min.x = b->min.x;
    if (b->min.y < a->min.y)
        a->min.y = b->min.y;
    if (b->min.z < a->min.z)
        a->min.z = b->min.z;
    if (b->max.x > a->max.x)
        a->max.x = b->max.x;
    if (b->max.y > a->max.y)
        a->max.y = b->max.y;
    if (b->max.z > a->max.z)
        a->max.z = b->max.z;
}

void boxAdd(Box *a, Point3 *p)
{
    if (p->x < a->min.x)
        a->min.x = p->x;
    if (p->y < a->min.y)
        a->min.y = p->y;
    if (p->z < a->min.z)
        a->min.z = p->z;
    if (p->x > a->max.x)
        a->max.x = p->x;
    if (p->y > a->max.y)
        a->max.y = p->y;
    if (p->z > a->max.z)
        a->max.z = p->z;
}

struct Quat {
    float x, y, z, w;
};

inline float sqrtf(float v) { return __builtin_sqrtf(v); }

#ifdef NONMATCHING
// 11/23: same operations and store order, but the FPU registers of z and the 1.0f constant are swapped (f1/f2)
void quatNormalize(Quat *q)
{
    float n = q->w * q->w + q->x * q->x + q->y * q->y + q->z * q->z;
    float inv = 1.0f / sqrtf(n);
    q->x *= inv;
    q->y *= inv;
    q->z *= inv;
    q->w *= inv;
}
#endif

int boxIntersects(Box *b, Point3 *p)
{
    if (b->min.x <= p->x && p->x <= b->max.x && b->min.y <= p->y && p->y <= b->max.y && b->min.z <= p->z &&
        p->z <= b->max.z)
        return 1;
    return 0;
}

void matIdent(Matrix34 *a)
{
    a->m[0] = 1.0f;
    a->m[1] = 0.0f;
    a->m[2] = 0.0f;
    a->m[3] = 0.0f;
    a->m[4] = 1.0f;
    a->m[5] = 0.0f;
    a->m[6] = 0.0f;
    a->m[7] = 0.0f;
    a->m[8] = 1.0f;
    a->m[9] = 0.0f;
    a->m[10] = 0.0f;
    a->m[11] = 0.0f;
}

void matIdent(Matrix44 *a)
{
    a->m[0] = 1.0f;
    a->m[1] = 0.0f;
    a->m[2] = 0.0f;
    a->m[3] = 0.0f;
    a->m[4] = 0.0f;
    a->m[5] = 1.0f;
    a->m[6] = 0.0f;
    a->m[7] = 0.0f;
    a->m[8] = 0.0f;
    a->m[9] = 0.0f;
    a->m[10] = 1.0f;
    a->m[11] = 0.0f;
    a->m[12] = 0.0f;
    a->m[13] = 0.0f;
    a->m[14] = 0.0f;
    a->m[15] = 1.0f;
}

void matScale(Matrix34 *a, float s)
{
    a->m[0] *= s;
    a->m[1] *= s;
    a->m[2] *= s;
    a->m[3] *= s;
    a->m[4] *= s;
    a->m[5] *= s;
    a->m[6] *= s;
    a->m[7] *= s;
    a->m[8] *= s;
}

void matScale(Matrix44 *a, float s)
{
    a->m[0] *= s;
    a->m[1] *= s;
    a->m[2] *= s;
    a->m[4] *= s;
    a->m[5] *= s;
    a->m[6] *= s;
    a->m[8] *= s;
    a->m[9] *= s;
    a->m[10] *= s;
}

void matScale(Matrix34 *a, float x, float y, float z)
{
    a->m[0] *= x;
    a->m[1] *= x;
    a->m[2] *= x;
    a->m[3] *= y;
    a->m[4] *= y;
    a->m[5] *= y;
    a->m[6] *= z;
    a->m[7] *= z;
    a->m[8] *= z;
}

void fontPrintCentered(int x, int y, char *text, int color)
{
    unsigned short buf[0x400];
    x -= _fontStringSize(curFont, text, color) >> 1;
    ustrcpy(buf, text);
    _fontPrintu(x, y, buf, color);
}

void _fontPrintCenteredu(int x, int y, unsigned short *text, int color)
{
    _fontPrintu(x - (_fontStringSizeu(curFont, text, color) >> 1), y, text, color);
}

void fontPrintCenteredu(int x, int y, unsigned short *text, int color)
{
    _fontPrintu(x - (_fontStringSizeu(curFont, text, color) >> 1), y, text, color);
}

void drawRemoveInterrupts()
{
    RemoveDmacHandler(0, vif0HID);
    DisableDmac(0);
    RemoveDmacHandler(1, vif1HID);
    DisableDmac(1);
    RemoveDmacHandler(2, gifHID);
    DisableDmac(2);
    RemoveIntcHandler(0, gsHID);
    DisableIntc(0);
}
