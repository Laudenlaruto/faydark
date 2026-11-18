// Steers the farm over where the float constants are loaded (retail numbers 1.0 first, then D_0048007C, then 18.0).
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
    Matrix44 v;
    matMakeViewMatrix(&v, a, b, screenZ, 1.0f, d, 18.0f, 1800.0f);
    matMul(&worldViewMatrix, &m, &v);
    matMakeCharViewMatrix(&v, a, b, screenZ, 1.0f, d, 18.0f, 1800.0f);
    matMul((Matrix44 *)worldCharViewMatrix, &m, &v);
    matMakeWorldViewMatrix(&v, a, b, screenZ, 1.0f, d, 18.0f, 1800.0f);
    matScale(&m, 4.0f);
    matMul(&worldWorldViewMatrix, &m, &v);
    worldTransformFrustum(&worldCameraMatrix);
}
