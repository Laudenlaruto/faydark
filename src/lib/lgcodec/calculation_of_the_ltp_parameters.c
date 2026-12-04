/* main/Calculation_of_the_LTP_parameters: LG codec library. */

typedef struct {
    long long v[120];
} Hist;

typedef struct {
    unsigned char pad[0x9A8];
    long long lag;
} LtpState;

extern long long gsm_QLB[];
extern long long __muldi3(long long a, long long b);
extern void Calculation_of_the_LTP_parameters(int a, int b, long long *c, long long *d);
extern void Cut_Calculation_of_the_LTP_parameters(int a, int b, long long *c, long long *d);

/* Subtracts the long-term prediction (gain picked by `mode`) from the input, keeping the prediction. */
void Long_term_analysis_filtering(long long mode, long long offset, long long *base, long long *in, long long *out,
                                  long long *res)
{
    long long *src = base - (int)offset;
    int i;
    switch (mode) {
    case 0:
        for (i = 39; i != -1; i--) {
            long long y = (*src++ * 0xCCD) >> 15;
            *out++ = y;
            *res++ = *in++ - y;
        }
        break;
    case 1:
        for (i = 39; i != -1; i--) {
            long long y = (*src++ * 0x2CCD) >> 15;
            *out++ = y;
            *res++ = *in++ - y;
        }
        break;
    case 2:
        for (i = 39; i != -1; i--) {
            long long y = (*src++ * 0x5333) >> 15;
            *out++ = y;
            *res++ = *in++ - y;
        }
        break;
    case 3:
        for (i = 39; i != -1; i--) {
            long long y = (*src++ * 0x7FFF) >> 15;
            *out++ = y;
            *res++ = *in++ - y;
        }
        break;
    }
}

void Gsm_Long_Term_Predictor(void *st, int a1, int a2, int a3, int a4, long long *a5, long long *a6)
{
    if (*(long long *)((char *)st + 0x9A0) != 0)
        Cut_Calculation_of_the_LTP_parameters(a1, a2, a6, a5);
    else
        Calculation_of_the_LTP_parameters(a1, a2, a6, a5);
    Long_term_analysis_filtering(*a6, *a5, (long long *)a2, (long long *)a1, (long long *)a4, (long long *)a3);
}

void Gsm_Long_Term_Synthesis_Filtering(LtpState *st, long long lag, long long idx, long long *in, long long *out)
{
    long long coef;
    long long *p;
    int i;
    if (lag < 40 || lag > 120)
        lag = st->lag;
    st->lag = lag;
    coef = gsm_QLB[(int)idx];
    p = out;
    i = 40;
    while (i--) {
        *p = *in++ + (__muldi3(coef, p[-(int)lag]) >> 15);
        p++;
    }
    *(Hist *)(out - 120) = *(Hist *)(out - 80);
}
