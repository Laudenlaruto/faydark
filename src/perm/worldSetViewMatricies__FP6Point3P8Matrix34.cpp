// Steers the farm over where the float constants are loaded (retail loads 1.0 early and 1800.0 only after the first call).
void worldSetViewMatricies(Point3 *pos, Matrix34 *cam)
{
    PERM_LINESWAP(
    float a = D_00480074;
    worldCameraPos = *pos;
    float b = D_00480078;
    Matrix34 m = *cam;
    float d = D_0048007C;
    )
    matTrans((Matrix34 *)&m, -pos->x, -pos->y, -pos->z);
    float screenZ = worldScrz;
    worldCameraMatrix = m;
    PERM_LINESWAP(
    float nearZ = 18.0f;
    float farZ = 1800.0f;
    )
    Matrix44 v;
    matMakeViewMatrix(&v, a, b, screenZ, 1.0f, d, nearZ, farZ);
    matMul(&worldViewMatrix, &m, &v);
    matMakeCharViewMatrix(&v, a, b, screenZ, 1.0f, d, nearZ, farZ);
    matMul((Matrix44 *)worldCharViewMatrix, &m, &v);
    matMakeWorldViewMatrix(&v, a, b, screenZ, 1.0f, d, nearZ, farZ);
    matScale(&m, 4.0f);
    matMul(&worldWorldViewMatrix, &m, &v);
    worldTransformFrustum(&worldCameraMatrix);
}
