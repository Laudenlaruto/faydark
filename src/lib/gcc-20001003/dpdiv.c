/* main/dpdiv: soft-float double division (libgcc fp-bit). */

typedef enum { SNAN, QNAN, ZERO, NUMBER, INF } CL;
typedef struct {
    CL cls;
    int sign;
    int normal_exp;
    unsigned long long frac;
} FP;

extern FP __thenan_df;
extern void __unpack_d(double *, FP *);
extern double __pack_d(FP *);

static inline int isnan_(FP *p) { return p->cls < 2; }
static inline int isinf_(FP *p) { return p->cls == INF; }
static inline int iszero_(FP *p) { return p->cls == ZERO; }

static inline FP *fpdiv(FP *a, FP *b)
{
    unsigned long long bit, num, den, q;
    if (isnan_(a))
        return a;
    if (isnan_(b))
        return b;
    a->sign = a->sign ^ b->sign;
    if (isinf_(a) || iszero_(a)) {
        if (a->cls == b->cls)
            return &__thenan_df;
        return a;
    }
    if (isinf_(b)) {
        a->frac = 0;
        a->normal_exp = 0;
        return a;
    }
    if (iszero_(b)) {
        a->cls = INF;
        return a;
    }
    a->normal_exp = a->normal_exp - b->normal_exp;
    num = a->frac;
    den = b->frac;
    if (num < den) {
        num *= 2;
        a->normal_exp--;
    }
    bit = (unsigned long long)0x8000 << 45;
    q = 0;
    while (bit) {
        if (num >= den) {
            q |= bit;
            num -= den;
        }
        bit >>= 1;
        num *= 2;
    }
    a->frac = q;
    return a;
}

double dpdiv(double a, double b)
{
    FP x, y;
    __unpack_d(&a, &x);
    __unpack_d(&b, &y);
    return __pack_d(fpdiv(&x, &y));
}
