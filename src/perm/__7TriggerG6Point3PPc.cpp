// 54/64 aligned: only the float registers/operand order of the min/max pairs and where the script store lands differ
// (retail: pos.x in $f1, pos.y in $f0, min.s/max.s with pos first, loaded x first).
Trigger::Trigger(Point3 pos, char **tags) : GameObject(pos, 0, tags)
{
    float w = findTagInt((char *)D_00484FD8, 0);
    float h = -findTagInt((char *)D_00484FE0, 0);
    flags = 3;
    script = findTagString((char *)D_00484FE8, 0);
    PERM_LINESWAP(
    float py = this->pos.y;
    float px = this->pos.x;
    )
    float x2 = px + w;
    float y2 = py + h;
    PERM_LINESWAP(
    zoneMin.x = PERM_GENERAL(px < x2 ? px : x2, x2 > px ? px : x2);
    zoneMin.y = PERM_GENERAL(py < y2 ? py : y2, y2 > py ? py : y2);
    zoneMax.x = PERM_GENERAL(px > x2 ? px : x2, x2 < px ? px : x2);
    zoneMax.y = PERM_GENERAL(py > y2 ? py : y2, y2 < py ? py : y2);
    )
    objectAddToMediumRunList(this);
    activator = -1;
}
