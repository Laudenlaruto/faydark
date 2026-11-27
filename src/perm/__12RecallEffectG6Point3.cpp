// 45/47 aligned: only the order of the four stores after the cylinder differs (retail: f54 = 1, f50 = 0, f58 = 0, then the float f5C).
RecallEffect::RecallEffect(Point3 at) : GameObject(at, 0, 0)
{
    flags |= 0x4009;
    new (blockAlloc(sizeof(GlowingCylinder))) GlowingCylinder(pos, 70, 86, 126, 250);
    PERM_LINESWAP(
    f5C = D_00480B14;
    f54 = 1;
    f50 = 0;
    f58 = 0;
    )
}
