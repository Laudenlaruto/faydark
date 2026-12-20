/* main/RPE_grid_selection: LG codec library (GSM 06.10 RPE coding, 64-bit words). */

extern long long gsm_FAC[];
extern long long __muldi3(long long a, long long b);

#ifdef NONMATCHING
/* NONMATCHING 23/147 aligned (size 0x244 vs 0x25c): control flow follows retail (switch fallthrough grid placement,
   saturating clamps), but retail's frame is 16 bytes larger (exp and mant live in stack slots at 0x70/0x78, stored and
   never reloaded, as if passed by address to an inlined helper) and the register allocation differs throughout. */
/* Inverse APCM quantization of the 13 pulses (inlined), then their placement on the grid selected by Mc. */
void Gsm_RPE_Decoding(long long xmaxc, long long Mc, long long *xMc, long long *out)
{
    long long xMp[13];
    long long exp, mant, temp, temp1, temp2, temp3;
    long long *p;
    int i;

    exp = 0;
    if (xmaxc > 15)
        exp = (xmaxc >> 3) - 1;
    mant = xmaxc - (exp << 3);
    if (mant == 0) {
        exp = -4;
        mant = 7;
    } else {
        while (mant <= 7) {
            mant = mant << 1 | 1;
            exp--;
        }
        mant -= 8;
    }
    temp1 = gsm_FAC[(int)mant];
    temp2 = 6 - exp;
    if (temp2 > 0x7FFF)
        temp2 = 0x7FFF;
    else if (temp2 < -0x8000)
        temp2 = -0x8000;
    temp = temp2 - 1;
    if (temp < 0x7FFF) {
        if (temp < -0x8000)
            temp = -0x8000;
        temp3 = 1 << (int)temp;
    } else {
        temp3 = 0x80000000;
    }
    for (i = 0; i < 13; i++) {
        temp = (*xMc++ << 13) - 0x7000;
        temp = __muldi3(temp1, temp) >> 15;
        temp += temp3;
        if (temp > 0x7FFF)
            temp = 0x7FFF;
        else if (temp < -0x8000)
            temp = -0x8000;
        xMp[i] = temp >> (int)temp2;
    }
    p = xMp;
    i = 13;
    switch ((int)Mc) {
    case 3:
        *out++ = 0;
    case 2:
        do {
            *out++ = 0;
        case 1:
            *out++ = 0;
        case 0:
            *out++ = *p++;
        } while (--i);
    }
    while (++Mc < 4)
        *out++ = 0;
}
#endif
