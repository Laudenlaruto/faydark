// 69/105 aligned, same size: only the instruction order of the col[] scaling and of the b3 stores differs.
void setDirLight(short az, short el, short r, short g, short b, float flicker, bool secondary)
{
    short col[4];
    col[0] = r;
    col[1] = g;
    col[2] = b;
    col[3] = 0;
    float f = 1.0f - flicker * ef1Noise(frameNm * 16 + 0x7EFE41);
    PERM_LINESWAP(
    col[0] = (int)(col[0] * f);
    col[2] = (int)(col[2] * f);
    col[1] = (int)(col[1] * f);
    )
    float zero = 0;
    Point3 d;
    Point3 b3;
    Point3 a;
    Point3 e;
    Point3 *pa = &a;
    float ax = icos(az);
    float ay = isin(az);
    pa->x = ax;
    a.y = ay;
    a.z = zero;
    float c = icos(el);
    Point3 *pb = &b3;
    PERM_LINESWAP(
    pb->x = pa->x * c;
    b3.y = a.y * c;
    b3.z = a.z * c;
    )
    float s = isin(el);
    Point3 *pe = &e;
    pe->x = zero;
    e.y = zero;
    e.z = s;
    d.x = pb->x + pe->x;
    d.y = b3.y;
    d.z = b3.z + e.z;
    if (secondary)
        lightSetSecondaryDirectional(d, col);
    else
        lightSetPrimaryDirectional(d, col);
}
