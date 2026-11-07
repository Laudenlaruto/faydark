// Steers the farm over the order of the plane stores (retail writes them in an order the scheduler reproduces only from
// the right source order).
void worldSetFrustum(float fov, float aspectX, float clipFov, float aspectY)
{
    float k = D_00480040;
    worldScrz = D_00480044 / tanf(fov * k * 0.5f);
    float t = tanf((fov + 1.0f) * k * 0.5f);
    float ty = t * aspectY;
    float tx = t * aspectX;
    PERM_LINESWAP(
    viewFrustum[4].z = -1.0f;
    viewFrustum[2].x = 0.0f;
    viewFrustum[3].z = ty;
    viewFrustum[1].z = tx;
    viewFrustum[2].y = 1.0f;
    viewFrustum[2].z = ty;
    viewFrustum[3].x = 0.0f;
    viewFrustum[3].y = -1.0f;
    viewFrustum[0].x = 1.0f;
    viewFrustum[0].y = 0.0f;
    viewFrustum[0].z = tx;
    viewFrustum[1].x = -1.0f;
    viewFrustum[1].y = 0.0f;
    viewFrustum[4].x = 0.0f;
    viewFrustum[4].y = 0.0f;
    viewFrustum[5].x = 0.0f;
    viewFrustum[5].y = 0.0f;
    viewFrustum[5].z = 1.0f;
    )
    Point3 *p = viewFrustum;
    for (int n = 5; n >= 0; n--) {
        float inv = 1.0f / sqrtf(p->x * p->x + p->y * p->y + p->z * p->z);
        p->x *= inv;
        p->y *= inv;
        p->z *= inv;
        p++;
    }
    float t2 = tanf(clipFov * D_00480048 * 0.5f);
    float tx2 = t2 * aspectX;
    PERM_LINESWAP(
    clipViewFrustum[2].x = 0.0f;
    clipViewFrustum[4].z = -1.0f;
    clipViewFrustum[1].z = tx2;
    clipViewFrustum[2].y = 1.0f;
    clipViewFrustum[2].z = t2;
    clipViewFrustum[3].x = 0.0f;
    clipViewFrustum[3].y = -1.0f;
    clipViewFrustum[3].z = t2;
    clipViewFrustum[0].x = 1.0f;
    clipViewFrustum[0].y = 0.0f;
    clipViewFrustum[0].z = tx2;
    clipViewFrustum[1].x = -1.0f;
    clipViewFrustum[1].y = 0.0f;
    clipViewFrustum[4].x = 0.0f;
    clipViewFrustum[4].y = 0.0f;
    clipViewFrustum[5].x = 0.0f;
    clipViewFrustum[5].y = 0.0f;
    clipViewFrustum[5].z = 1.0f;
    )
    p = clipViewFrustum;
    for (int n = 5; n >= 0; n--) {
        float inv = 1.0f / sqrtf(p->x * p->x + p->y * p->y + p->z * p->z);
        p->x *= inv;
        p->y *= inv;
        p->z *= inv;
        p++;
    }
}
