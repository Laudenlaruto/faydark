// only difference: retail's add.s (dx+dy) comes before the mul.s (min * 0.5)
void objectRadialDamage(GameObject *source, Point3 pos, int maxDamage, float inner, float outer, int kind, int minDamage,
                        int ignoreFlags)
{
    GameObject *found[128];
    Point3 lo;
    Point3 hi;
    float lx = pos.x - outer;
    float ly = pos.y - outer;
    float lz = pos.z - outer;
    Point3 *plo = &lo;
    plo->x = lx;
    lo.y = ly;
    float hx = pos.x + outer;
    float hy = pos.y + outer;
    float hz = pos.z + outer;
    lo.z = lz;
    Point3 *phi = &hi;
    phi->x = hx;
    hi.y = hy;
    hi.z = hz;
    objectFindInBox(lo, hi, found, 128);
    float maxF = (float)maxDamage;
    float scale = outer - inner > 1.0f ? maxF / (outer - inner) : 100.0f;
    for (int i = 0; found[i]; i++) {
        GameObject *o = found[i];
        if (o == source)
            continue;
        if (o->flags & ignoreFlags)
            continue;
        Point3 *op = &o->pos;
        float dx = fabsf(op->x - pos.x);
        float dy = fabsf(op->y - pos.y);
        PERM_RANDOMIZE(float d = dx + dy - (dy < dx ? dy : dx) * D_0047FCCC - o->radius;)
        if (outer <= d)
            continue;
        float dmg = (outer - d) * scale;
        if (dmg < (float)minDamage)
            dmg = (float)minDamage;
        dmg = maxF < dmg ? maxF : dmg;
        o->msg_hurt((float)(int)dmg, source, kind);
    }
}
