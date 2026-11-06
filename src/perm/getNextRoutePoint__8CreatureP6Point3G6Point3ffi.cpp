// 52/54 aligned, same size: only retail's first branch has an unfilled delay slot (nop) and the later nop is gone.
int Creature::getNextRoutePoint(Point3 *out, Point3 target, float closeRadius, float shootRadius, int mode)
{
    if (!out)
        return 0;
    int found = 0;
    out->x = -1.0f;
    out->y = -1.0f;
    int idx = routeIndex;
    if (idx < 16) {
        PERM_RANDOMIZE(
        if (route[idx].x == -1) {
            plotRoute(target, closeRadius, shootRadius, mode);
        } else {
            int next = idx + 1;
            routeIndex = next;
            if (routeIndex == 16) {
                plotRoute(target, closeRadius, shootRadius, mode);
            } else if (route[next].x == -1) {
                plotRoute(target, closeRadius, shootRadius, mode);
            } else {
                found = 1;
                out->x = route[next].x;
                out->y = route[next].y;
            }
        }
        )
    }
    return found;
}
