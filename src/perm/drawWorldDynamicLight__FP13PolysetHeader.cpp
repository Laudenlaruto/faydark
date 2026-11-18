// Only the order of the light's field stores and of the four colour locals differs from retail (202/219 aligned).
void drawWorldDynamicLight(PolysetHeader *ps)
{
    Point3 at(ps->x4 * 0.25f, ps->y4 * 0.25f, ps->z4 * 0.25f);
    DynamicLightData *d = (DynamicLightData *)ps->emitter;
    unsigned slot = getDynamicLightNumber(ps);
    if (slot >= 16)
        return;
    Light *l = (Light *)DynamicLightArray[slot].light;
    int radius = (int)l->radius;
    switch (d->type) {
    case 0:
        radius = d->minRadius;
        break;
    case 1:
        if (frameNm > (int)ps->flags) {
            ps->flags = frameNm + d->period;
            eRandState = eRandState * 0x19660D + 0x3C6EF35F;
            radius = d->minRadius + (int)((d->maxRadius - d->minRadius) * ((int)(eRandState >> 16) * (1.0f / 65536.0f)));
        }
        break;
    case 2:
        if (frameNm > (int)ps->flags) {
            ps->flags = frameNm + d->period;
            if ((int)ps->dynLight < 0) {
                ps->dynLight &= 0x7FFFFFFF;
                radius = d->minRadius;
            } else {
                ps->dynLight |= 0x80000000;
                radius = d->maxRadius;
            }
        }
        if (d->period) {
            int dir = 1;
            if (ps->dynLight & 0x80000000)
                dir = -1;
            radius += dir * (d->maxRadius - d->minRadius) / d->period;
        }
        break;
    case 3:
        if (frameNm > (int)ps->flags) {
            ps->flags = frameNm + d->period;
            if (radius == d->minRadius)
                radius = d->maxRadius;
            else
                radius = d->minRadius;
        }
        break;
    case 4:
        break;
    }
    if (d->type != 4) {
        if (radius > 299)
            radius = 299;
        if (radius < 0)
            radius = 0;
        float r = radius;
        float inv = 1.0f / (r * r);
        Point3 pos = at;
        PERM_LINESWAP(
        short c3 = d->color[3];
        short c2 = d->color[2];
        short c1 = d->color[1];
        short c0 = d->color[0];
        )
        *(Point3 *)&l->x = pos;
        PERM_LINESWAP(
        l->worldCol[0] = c0;
        l->worldCol[1] = c1;
        l->worldCol[2] = c2;
        l->worldCol[3] = c3;
        l->radius = r;
        l->worldRadius = r;
        l->worldDirW = 0.0f;
        l->colR = c0;
        l->colG = c1;
        l->colB = c2;
        l->worldDirZ = inv;
        l->intensity = inv;
        l->f10 = c3;
        )
        l->mode = 0;
        lightAdd(l);
    }
    if (d->halo && lightHaloTexture) {
        float n = ef1Noise((int)l * 0x19660D + frameNm * 16 + 0x7EFE41);
        P_FaceSprite(at, d->haloSize, d->haloSpin + ((int)(n * 22.0f) << d->haloSpinShift), d->haloR, d->haloG, d->haloB,
                     d->haloA, lightHaloTexture, 0, 2);
    }
}
