// Hints for LightEffect::LightEffect: the order of the light's stores and of the five per-frame steps.
LightEffect::LightEffect(Point3 pos, float r, float g, float b, float a, float r2, float g2, float b2, float a2, float radius,
                         float radius2, float sortKey, float seconds, GameObject *owner, int flag)
    : GameObject(pos, 0, 0)
{
    Point3 here = pos;
    short cr = (int)r;
    short cg = (int)g;
    short cb = (int)b;
    short ca = (int)a;
    float falloff = 1.0f / (radius * radius);
    Light *l = &light;
    l->castsFloorLight = 0;
    *(Point3 *)&l->x = here;
    PERM_LINESWAP(
    l->worldDirW = sortKey;
    l->worldDirZ = falloff;
    l->worldCol[0] = cr;
    l->worldCol[1] = cg;
    l->worldCol[2] = cb;
    l->worldCol[3] = ca;
    l->radius = radius;
    l->worldRadius = radius;
    l->intensity = falloff;
    l->colR = cr;
    l->colG = cg;
    l->colB = cb;
    l->f10 = ca;
    )
    l->mode = 0;
    lightAdd(l);
    ListHead *owners = &f88;
    owners->first = 0;
    flags |= 3;
    if (owner)
        listOnewayLink(owners, (ListHead *)owner, owner);
    f8C = r;
    f90 = g;
    f94 = b;
    f98 = a;
    fAC = radius;
    int frames = 1;
    int wanted = (int)(seconds * 60.0f);
    if (wanted > 0)
        frames = wanted;
    fB4 = frameNm + frames;
    float inv = 1.0f / frames;
    PERM_LINESWAP(
    fB0 = (radius2 - radius) * inv;
    f9C = (r2 - r) * inv;
    fA0 = (g2 - g) * inv;
    fA4 = (b2 - b) * inv;
    fA8 = (a2 - a) * inv;
    )
    objectAddToRunList(this);
    fB8 = flag;
}
