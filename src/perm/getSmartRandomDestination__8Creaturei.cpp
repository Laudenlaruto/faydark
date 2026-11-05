// 116/117 aligned, same size: retail leaves a nop in the bc1t delay slot before the load of D_0047FBC4 (we hoist the
// lwc1 into the slot).
Point3 Creature::getSmartRandomDestination(int range)
{
    float reach = range;
    if (homeRadius < reach)
        reach = (int)homeRadius;
    int span = (int)(reach * D_0047FBC0);
    Point3 *me = &pos;
    Point3 *center = &home;
    float dx = me->x - center->x;
    float dy = me->y - center->y;
    float dz = me->z - center->z;
    float distSq = dx * dx + dy * dy + dz * dz;
    Point3 dest;
    PERM_RANDOMIZE(
    if ((float)(span * span) <= distSq) {
        dest = *center;
    } else if ((flags64 & 0x400000) && distSq > D_0047FBC4) {
        dest = *center;
    } else {
        for (int tries = 0; tries < 10; tries++) {
            dest.x = home.x + (float)((int)(eRand() & (span * 2)) - span);
            dest.y = home.y + (float)((int)(eRand() & (span * 2)) - span);
            dest.z = home.z;
            float h = worldFindStandHeight(world, dest, radius);
            if (pos.z - 12.0f < h && h < pos.z + 12.0f)
                break;
        }
    }
    )
    return dest;
}
