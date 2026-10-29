// 32/54 aligned, 0xd0 vs 0xd8: retail copies `this` to t1 up front, hoists this+4 (the route base) into a3 and
// stores out->y before out->x.
int Creature::getNextRoutePoint(Point3 *out, Point3 target, float closeRadius, float shootRadius, int mode)
{
    if (!out)
        return 0;
    int found = 0;
    PERM_LINESWAP(
    out->x = -1.0f;
    out->y = -1.0f;
    )
    int idx = routeIndex;
    if (idx < 16) {
        int x;
        if (route[idx].x == -1 || (routeIndex = idx + 1) == 16 || (x = route[idx + 1].x) == -1) {
            plotRoute(target, closeRadius, shootRadius, mode);
        } else {
            found = 1;
            PERM_LINESWAP(
            out->x = x;
            out->y = route[idx + 1].y;
            )
        }
    }
    return found;
}
