/* main/gsm_norm: LG codec library (GSM 06.10 `gsm_norm`). */

extern unsigned char bitoff[256];

int gsm_norm(long a)
{
    if (a < 0) {
        if (a <= -1073741824)
            return 0;
        a = ~a;
    }
    return a & 0xffff0000 ? (a & 0xff000000 ? -1 + bitoff[0xFF & (a >> 24)] : 7 + bitoff[0xFF & (a >> 16)])
                          : (a & 0xff00 ? 15 + bitoff[0xFF & (a >> 8)] : 23 + bitoff[0xFF & a]);
}
