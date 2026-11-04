// 89/101 aligned, same size: register numbering (retail: seed temporary in a3, long in s0, texture in s1) and the order
// of the vtable/f30 stores and of the f4C/f50/fE8 stores.
Prop::Prop(Point3 at, _modelHeader *model, _texture *texture, long drawFlags, int props) : GameObject(at, 0, 0)
{
    seed = seed * 0x19660D + 0x3C6EF35F;
    float zero = 0.0f;
    PERM_LINESWAP(
    fFC.y = zero;
    fFC.x = zero;
    f30 = zero;
    )
    heading = seed >> 16;
    PERM_LINESWAP(
    fE8 = drawFlags;
    f50 = texture;
    f4C = model;
    )
    f10C = 0;
    int minX, minY, minZ, maxX, maxY, maxZ;
    modelGetBoundingBox(model, drawFlags, &minX, &minY, &minZ, &maxX, &maxY, &maxZ);
    float cx = (minX + maxX) >> 1;
    float cy = (minY + maxY) >> 1;
    float cz = (minZ + maxZ) >> 1;
    PERM_LINESWAP(
    fF0.z = cz;
    fF0.x = cx;
    fF0.y = cy;
    )
    f108 = cz - (float)minZ;
    if (props & 4) {
        pos.x += cx;
        pos.y += cy;
        pos.z += cz;
        objectUpdateInGrid(this);
    }
    init(props);
}
