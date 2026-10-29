// Only the hitscan setup differs (178/188): retail keeps start.y in $f2 and start.z in $f1 and stores dest.y
// before it computes delta.y.
void RandomTeleportSpell(GameObject *obj, Point3 *lookAt, float dist)
{
    int step = 0x800;
    if (syncRand() & 1)
        step = -0x800;
    Point3 start = obj->pos;
    start.z += 12.0f;
    short bestAng = obj->heading;
    short ang = bestAng;
    float bestHit = 0.0f;
    float zero = bestHit;
    Point3 dest;
    Point3 delta;
    Point3 *pdelta = &delta;
    Point3 *pdest = &dest;
    for (int tries = 0; tries < 32; tries++) {
        dest.x = start.x + icos(ang) * dist;
        dest.y = start.y + isin(ang) * dist;
        PERM_LINESWAP(
        delta.y = dest.y - start.y;
        dest.z = start.z;
        pdelta->x = pdest->x - start.x;
        delta.z = zero;
        )
        float hit = worldHitscan(world, start, delta, 1200.0f, 0);
        if (hit < zero || hit > 1.0f)
            hit = 1.0f;
        if (hit > bestHit) {
            dest.x = start.x + icos(ang) * dist * hit;
            dest.y = start.y + isin(ang) * dist * hit;
            dest.z = start.z;
            float h = worldFindHeight(world, dest, obj->radius);
            if (obj->pos.z - 12.0f < h && h < obj->pos.z + 12.0f) {
                bestHit = hit;
                bestAng = ang;
            }
        }
        if (bestHit == 1.0f)
            break;
        ang = ang + step;
    }
    dest.x = obj->pos.x + icos(bestAng) * dist * bestHit;
    dest.y = obj->pos.y + isin(bestAng) * dist * bestHit;
    dest.z = obj->pos.z;
    obj->pos = dest;
    objectUpdateInGrid(obj);
    if (lookAt)
        obj->heading = iatan2(lookAt->y - obj->pos.y, lookAt->x - obj->pos.x);
}
