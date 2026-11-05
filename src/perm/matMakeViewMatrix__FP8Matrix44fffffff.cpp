// 22/28: retail stores m[15] and m[11] first, m[5] before m[0], and issues the first division before a * nearZ
void matMakeViewMatrix(Matrix44 *m, float sx, float sy, float scale, float d0, float d1, float nearZ, float farZ)
{
    float a = (d1 - d0) * farZ;
    PERM_LINESWAP(
    m->m[0] = scale * sx;
    m->m[1] = 0.0f;
    m->m[2] = 0.0f;
    m->m[3] = 0.0f;
    m->m[4] = 0.0f;
    m->m[5] = scale * sy;
    m->m[6] = 0.0f;
    m->m[7] = 0.0f;
    m->m[8] = 0.0f;
    m->m[9] = 0.0f;
    m->m[10] = d1 - a / (farZ - nearZ);
    m->m[11] = 1.0f;
    m->m[12] = 0.0f;
    m->m[13] = 0.0f;
    m->m[14] = a * nearZ / (farZ - nearZ);
    m->m[15] = 0.0f;
    )
}
