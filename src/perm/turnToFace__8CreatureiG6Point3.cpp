// 42/93 aligned, same size: float/int register numbers and the order of the first loads differ.
int Creature::turnToFace(int what, Point3 target)
{
    PERM_LINESWAP(
    int maxTurn = (int)(D_0047FB90 * turnSpeed);
    float dy = target.y - pos.y;
    float dx = target.x - pos.x;
    )
    int ang = iatan2(dy, dx);
    if (what == 1)
        ang += 0x8000;
    int h = (unsigned short)heading;
    short diff = ang - h;
    int t = (unsigned short)turnVel + (int)(diff * D_0047FB94);
    t -= (int)(sqrtf(D_0047FB98) * (short)t);
    turnVel = t;
    if ((short)t > maxTurn)
        turnVel = maxTurn;
    else if ((short)t < -maxTurn)
        turnVel = -maxTurn;
    if ((unsigned char)(slowPct - 1) < 60)
        heading = h + (int)(turnVel * PERM_GENERAL((60 - slowPct) * D_0047FB9C, D_0047FB9C * (60 - slowPct)));
    else
        heading = h + (unsigned short)turnVel;
}
