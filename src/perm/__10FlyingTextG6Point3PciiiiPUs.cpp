// 79/85 aligned: only the last select (frame count 180 or 30) and the order of the two final stores differ (retail: bnel with
// the 30 in the delay slot, $v0 reused).
FlyingText::FlyingText(Point3 pos, char *str, int a, int b, int c, int d, unsigned short *wstr) : GameObject(pos, 0, 0)
{
    flags |= 0x4009;
    f90 = 0;
    if (str)
        strcpy((char *)text, str);
    else
        f90 = 1;
    if (wstr)
        ustrcpy(wtext, wstr);
    f84 = a;
    f88 = b;
    f80 = c;
    f8C = d;
    f78 = eRand() % 60 - 30;
    f7C = eRand() % 60 - 30;
    c28 = -16;
    objectAddToRunList(this);
    PERM_LINESWAP(
    f96 = PERM_GENERAL(f8C == 1 ? 180 : 30, f8C != 1 ? 30 : 180, (f8C == 1) * 150 + 30);
    f94 = 128;
    )
}
