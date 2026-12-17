/* main/dpmul: soft-float double multiplication (libgcc fp-bit). */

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

static inline FP *fpmul(FP *a, FP *b, FP *tmp)
{
    unsigned long long low, high;
    if (isnan_(a)) {
        a->sign = a->sign != b->sign;
        return a;
    }
    if (isnan_(b)) {
        b->sign = a->sign != b->sign;
        return b;
    }
    if (isinf_(a)) {
        if (iszero_(b))
            return &__thenan_df;
        a->sign = a->sign != b->sign;
        return a;
    }
    if (isinf_(b)) {
        if (iszero_(a))
            return &__thenan_df;
        b->sign = a->sign != b->sign;
        return b;
    }
    if (iszero_(a)) {
        a->sign = a->sign != b->sign;
        return a;
    }
    if (iszero_(b)) {
        b->sign = a->sign != b->sign;
        return b;
    }
    {
        unsigned long long nl = a->frac & 0xFFFFFFFFULL;
        unsigned long long nh = a->frac >> 32;
        unsigned long long ml = b->frac & 0xFFFFFFFFULL;
        unsigned long long mh = b->frac >> 32;
        unsigned long long pp_ll = ml * nl;
        unsigned long long pp_hl = mh * nl;
        unsigned long long pp_lh = ml * nh;
        unsigned long long pp_hh = mh * nh;
        unsigned long long res2 = 0;
        unsigned long long res0;
        unsigned long long ps_hh = pp_hl + pp_lh;
        if (ps_hh < pp_hl)
            res2 += (unsigned long long)1 << 32;
        pp_hl = ps_hh << 32;
        res0 = pp_ll + pp_hl;
        if (res0 < pp_ll)
            res2++;
        res2 += ((ps_hh >> 32) & 0xFFFFFFFFULL) + pp_hh;
        high = res2;
        low = res0;
    }
    tmp->normal_exp = a->normal_exp + b->normal_exp + 4;
    tmp->sign = a->sign != b->sign;
    while (high >= ((unsigned long long)1 << 61)) {
        tmp->normal_exp++;
        if (high & 1) {
            low >>= 1;
            low |= (unsigned long long)1 << 63;
        }
        high >>= 1;
    }
    while (high < ((unsigned long long)1 << 60)) {
        tmp->normal_exp--;
        high <<= 1;
        if (low & ((unsigned long long)1 << 63))
            high |= 1;
        low <<= 1;
    }
    tmp->frac = high;
    tmp->cls = NUMBER;
    return tmp;
}

double dpmul(double a, double b)
{
    FP x, y, z;
    __unpack_d(&a, &x);
    __unpack_d(&b, &y);
    return __pack_d(fpmul(&x, &y, &z));
}
