// 38/57: search the order of the nine products (retail has xx in f8 and yy in f7, the opposite of quatToMat)
void quaternionToMatrix(float *m, Quat *q)
{
    float x = q->x;
    float y = q->y;
    float z = q->z;
    float w = q->w;
    float n = x * x + y * y + z * z + w * w;
    m[12] = 0;
    m[15] = 1.0f;
    m[13] = 0;
    m[14] = 0;
    m[3] = 0;
    m[7] = 0;
    m[11] = 0;
    float s = 2.0f / n;
    float xs = x * s;
    float ys = y * s;
    float zs = z * s;
    PERM_LINESWAP(
    float wx = w * xs;
    float wy = w * ys;
    float wz = w * zs;
    float xx = x * xs;
    float xy = x * ys;
    float xz = x * zs;
    float yy = y * ys;
    float yz = y * zs;
    float zz = z * zs;
    )
    m[0] = 1.0f - (yy + zz);
    m[4] = xy + wz;
    m[8] = xz - wy;
    m[1] = xy - wz;
    m[5] = 1.0f - (xx + zz);
    m[9] = yz + wx;
    m[2] = xz + wy;
    m[6] = yz - wx;
    m[10] = 1.0f - (xx + yy);
}
