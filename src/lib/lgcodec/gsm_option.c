/* main/gsm_option: LG codec library. */

typedef struct {
    char pad[0x9A0];
    long long f9A0;
} GsmOptState;

int gsm_option(GsmOptState *s, int opt, int *val)
{
    int v = -1;
    if (opt == 3) {
        v = s->f9A0;
        if (val)
            s->f9A0 = *val;
    }
    return v;
}
