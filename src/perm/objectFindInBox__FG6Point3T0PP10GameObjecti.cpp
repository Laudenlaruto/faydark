// 72/137 aligned, same size: the loops and float tests are retail's; retail numbers the count/row/column registers one
// higher (t4/t5 where we use t3/t4), so the order of the clamps and of the four cell-bound computations is what is left.
void objectFindInBox(Point3 lo, Point3 hi, GameObject **out, int max)
{
    int n = 0;
    PERM_LINESWAP(
    int row0 = ((int)lo.y + 0x3BA0) >> 8;
    int row1 = ((int)hi.y + 0x3C60) >> 8;
    int col0 = ((int)lo.x + 0x3BA0) >> 8;
    int col1 = ((int)hi.x + 0x3C60) >> 8;
    )
    PERM_LINESWAP(
    if (row0 < 0)
        row0 = 0;
    if (row1 >= 120)
        row1 = 119;
    if (col0 < 0)
        col0 = 0;
    if (col1 >= 120)
        col1 = 119;
    )
    for (int row = row0; row <= row1; row++) {
        for (int col = col0; col <= col1; col++) {
            for (ListNode *node = objectGrid[row][col].first; node; node = node->next) {
                GameObject *o = (GameObject *)node->object;
                if (!o || (o->flags & objectIgnoreFlags))
                    continue;
                if (o->pos.x + o->radius < lo.x || hi.x < o->pos.x - o->radius)
                    continue;
                if (o->pos.y + o->radius < lo.y || hi.y < o->pos.y - o->radius)
                    continue;
                if (hi.z < o->pos.z || o->pos.z + o->height < lo.z)
                    continue;
                if (n >= max - 1)
                    goto done;
                out[n++] = o;
            }
        }
    }
done:
    out[n] = 0;
}
