// 43/50: retail issues y*zs before w*xs and x*ys; search the order of the products and of the stores
void quatToMat(Matrix33 *m, Quat *q)
{
    float x = q->x;
    float y = q->y;
    float z = q->z;
    float w = q->w;
    float s = 2.0f / (x * x + y * y + z * z + w * w);
    float xs = x * s;
    float ys = y * s;
    float zs = z * s;
    PERM_LINESWAP(
    float xx = x * xs;
    float yy = y * ys;
    float zz = z * zs;
    )
    PERM_LINESWAP(
    float xy = x * ys;
    float xz = x * zs;
    float yz = y * zs;
    float wx = w * xs;
    float wy = w * ys;
    float wz = w * zs;
    )
    PERM_LINESWAP(
    m->m[0] = 1.0f - (yy + zz);
    m->m[1] = xy + wz;
    m->m[2] = xz - wy;
    m->m[3] = xy - wz;
    m->m[4] = 1.0f - (xx + zz);
    m->m[5] = yz + wx;
    m->m[6] = xz + wy;
    m->m[7] = yz - wx;
    m->m[8] = 1.0f - (xx + yy);
    )
}
