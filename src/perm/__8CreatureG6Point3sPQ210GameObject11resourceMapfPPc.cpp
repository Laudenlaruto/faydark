// 211/213 aligned, same size: only the order of the stores of damageTaken (0xC0), speedScale (0xE0) and fE4 (0xE4) differs
// (retail: 0xE0, 0xE4, then 0xC0 after the flags load) while $f0 must stay the zero and $f1 the one.
Creature::Creature(Point3 p, short h, resourceMap *res, float hp, char **tags) : GameObject(p, res, tags)
{
    float zero = 0.0f;
    Point3 *ps = &steer;
    ps->x = zero;
    ps->y = zero;
    ps->z = zero;
    enemies.first = 0;
    hurtBy.first = 0;
    home = p;
    PERM_LINESWAP(
    damageTaken = zero;
    fE4 = zero;
    speedScale = 1.0f;
    flags |= 0x20;
    heading = h;
    spells.first = 0;
    )
    hitPoints = hp;
    maxHitPoints = hp;
    activeChunks = -1;
    route[0].x = -1;
    route[0].y = -1;
    routeIndex = 0;
    routeRetryFrame = 0;
    turnVel = 0;
    hurtFlags = 0;
    processing = 0;
    f100 = 0;
    routeCount = 0;
    charmTimer = 0;
    confuseTimer = 0;
    stunStart = 0;
    lastHurtFrame = 0;
    slowPct = 0;
    miniboss = 0;
    f55 = -1;
    glowType = 0;
    f3C = pos.z;
    homeRadius = 1000.0f;
    fD0 = 0;
    fD8 = 0;
    fD4 = 0;
    frameSlot = gameCreatureThinkSpinner++;
    if (!cutMode) {
        char *script = findTagString((char *)D_00460710, 0);
        if (script)
            scriptStart(script);
    }
    if (findTagInt((char *)D_004837A8, 0))
        processing = findTagInt((char *)D_004837A8, 0);
    if (findTagInt((char *)D_004837B0, 0)) {
        processing = 3;
        objectRemoveFromGrid(this);
    }
    if (findTagString((char *)D_00460720, 0)) {
        hasDialog = (int)findTagString((char *)D_00460720, 0);
        flags |= 0x100000;
    }
    if (findTagInt((char *)D_004837B8, 0))
        damageTaken = 1000.0f;
    if (findTagInt((char *)D_00460730, 0))
        homeRadius = findTagInt((char *)D_00460730, 0);
    if (findTagInt((char *)D_004837C0, 0))
        speedScale = findTagInt((char *)D_004837C0, 0) * D_0047FB54;
    if (findTagInt((char *)D_00460740, 0))
        flags64 |= 1;
    if (findTagString((char *)D_004837C8, 0) || findTagString((char *)D_004837D0, 0) ||
        findTagString((char *)D_004837D8, 0))
        flags64 |= 0x40000000;
    startHeading = heading;
}
