// 597/679 aligned: float register numbers around height * 0.5, the loop counter and flag registers of the light loop,
// the 12-byte hole in the frame before the spill slots.
_drawRecord *Creature::draw(_modelHeader *model, _texture *texture, _modelHeader *extra)
{
    static short flashColor[4] = {-1, 0xFF, 0, 0xFF};
    static char *lname[2] = {(char *)D_004837C8, (char *)D_004837D0};
    Matrix34 mat;
    Point3 at = pos;
    at.z = f3C;
    int idx = 0;
    if (fE4 != 0.0f) {
        at.x += icos(heading) * fE4;
        at.y += isin(heading) * fE4;
    }
    matMakeTransYawScale(&mat, at, heading + 0x4000, speedScale);
    Point3 drawAt;
    float halfHeight = height * 0.5f;
    drawAt.x = at.x;
    drawAt.y = at.y;
    drawAt.z = at.z + halfHeight;
    if (flags & 0x100)
        lightSetAmbientColor(flashColor);
    if (flags & 0x2000000)
        lightSetColorScale(D_0047FB6C, D_0047FB6C, D_0047FB6C);
    runStandardGlow();
    Point3 sp;
    float sf;
    if ((*(long long *)((char *)this + 0x88) & -0x100000000LL) || (unsigned long long)*(unsigned *)&glowB) {
        int n = modelGetNmShadowPoints(model);
        for (int i = 0; i < n; i++) {
            modelGetShadowPos(model, (AnimationState *)animation, pos, heading, i, &sp, &sf, 0, speedScale);
            P_FaceSprite(sp, D_0047FB70, sf + isin(frameNm << 10) * 250.0f, glowR, glowG, glowB, glowA,
                         haloTexture2, (short)(frameNm << 6), 3);
        }
    }
    if ((*(long long *)((char *)this + 0x90) & -0x100000000LL) || *(unsigned *)&glowB2)
        lightSetAmbientOffset(&glowR2);
    if (flashRed > 0.0f) {
        float f = flashRed;
        if (f > 1.0f)
            f = 1.0f;
        int v = (int)(f * 100.0f);
        short fl[4] = {-v, -v, v, v >> 1};
        lightSetAmbientOffset(fl);
    }
    if (flashBlue > 0.0f) {
        float f = flashBlue;
        if (f > 1.0f)
            f = 1.0f;
        int v = (int)(f * 100.0f);
        short fl[4] = {-v, v >> 1, -v, v >> 1};
        lightSetAmbientOffset(fl);
    }
    if (flashGlow > 0.0f) {
        float f = flashGlow;
        if (f > 1.0f)
            f = 1.0f;
        int n = (int)(f * 3.0f);
        for (int i = n; i > 0; i--) {
            Point3 p = pos;
            p.z += height;
            P_FaceSprite(p, 10.0f, isin(frameNm << 10) * 250.0f + D_0047FB74, 0, 0xC8, 0, 0x46,
                         haloTexture1, 0, 0);
        }
    }
    short c0[4] = {0, 0, 0x80, 0x40};
    short c1[4] = {0};
    float scale = 1.0f;
    int offset = 0;
    for (int k = 13; k >= 0; k--) {
        if (timers[7]) {
            c0[0] = 0; c0[1] = 0x80; c0[2] = 0; c0[3] = 0x40;
            c1[0] = 0x35; c1[1] = 0x9A; c1[2] = 0x35; c1[3] = 0x16;
            offset = -0x898;
            idx = 7;
        } else {
            if (timers[1]) {
                c0[0] = 0; c0[1] = 0; c0[2] = 0x80; c0[3] = 0x40;
                c1[0] = 0x56; c1[1] = 0x7E; c1[2] = 0xFA; c1[3] = 0x23;
                idx = 1;
            }
            if (timers[2]) {
                c0[0] = 0x80; c0[1] = 0; c0[2] = 0x80; c0[3] = 0x40;
                c1[0] = 0xFA; c1[1] = 0x7E; c1[2] = 0x56; c1[3] = 0x23;
                idx = 2;
            }
            if (timers[5]) {
                c0[0] = 0; c0[1] = 0; c0[2] = 0x4F; c0[3] = 0x28;
                c1[0] = 0x35; c1[1] = 0x4E; c1[2] = 0x9A; c1[3] = 0x16;
                idx = 5;
            }
            if (timers[6]) {
                scale = D_0047FB78;
                c0[0] = 0x7D; c0[1] = 0x64; c0[2] = 0x32; c0[3] = 0x40;
                c1[0] = 0xBB; c1[1] = 0x96; c1[2] = 0x4B; c1[3] = 0x16;
                idx = 6;
            }
            if (timers[8]) {
                scale = D_0047FB7C;
                c0[0] = 0x7D; c0[1] = 0x32; c0[2] = 0x32; c0[3] = 0x40;
                c1[0] = 0xFA; c1[1] = 0x4B; c1[2] = 0x4B; c1[3] = 0x16;
                idx = 8;
            }
            if (timers[9]) {
                scale = D_0047FB80;
                c0[0] = 0x32; c0[1] = 0x7D; c0[2] = 0x32; c0[3] = 0x40;
                c1[0] = 0x4B; c1[1] = 0xFA; c1[2] = 0x4B; c1[3] = 0x16;
                idx = 9;
            }
            if (timers[10]) {
                scale = D_0047FB84;
                c0[0] = 0x32; c0[1] = 0x32; c0[2] = 0x7D; c0[3] = 0x40;
                c1[0] = 0x4B; c1[1] = 0x4B; c1[2] = 0xFA; c1[3] = 0x16;
                idx = 10;
            }
            if (timers[11]) {
                scale = D_0047FB88;
                c0[0] = 0x7D; c0[1] = 0x32; c0[2] = 0x7D; c0[3] = 0x40;
                c1[0] = 0xFA; c1[1] = 0x4B; c1[2] = 0xFA; c1[3] = 0x16;
                idx = 11;
            }
            if (timers[13]) {
                scale = D_0047FB8C;
                c0[0] = 0x53; c0[1] = 0x21; c0[2] = 0x53; c0[3] = 0x30;
                c1[0] = 0xBB; c1[1] = 0x38; c1[2] = 0xBB; c1[3] = 0x16;
                idx = 13;
            }
        }
    }
    if (idx) {
        int lim = (int)(scale * 60.0f);
        if (lim >= frameNm - f0FC) {
            fxRunCreatureGlow(this, model, (AnimationState *)animation, pos, heading, (FxCreatureState *)fxState, 0.0f, 1.0f, 0.0f,
                              c0, c1, 0, scale, offset);
        } else if (lim >= timers[idx]) {
            fxRunCreatureGlow(this, model, (AnimationState *)animation, pos, heading, (FxCreatureState *)fxState, 0.0f, 1.0f, 0.0f,
                              c0, c1, 2, scale, offset);
        } else {
            fxRunCreatureGlow(this, model, (AnimationState *)animation, pos, heading, (FxCreatureState *)fxState, 0.0f, 1.0f, 0.0f,
                              c0, c1, 1, scale, offset);
        }
    }
    for (int i = 0; i < 16; i++) {
        if (timers[i]) {
            if (!gameIsPaused() && i != 12)
                timers[i]--;
            short a[4];
            for (int j = 0; j < 4; j++)
                a[j] = (int)ambientOffset[j];
            lightSetAmbientOffset(a);
            break;
        }
    }
    for (ListSafeIterator it(&spells, 0); it.back; it.next())
        ((Spell *)it.back->object)->draw();
    _drawRecord *rec = 0;
    if (!(flags64 & 0x200000)) {
        if (extra)
            rec = modelDrawShadow(extra, 1, &mat, (AnimationState *)animation, 0);
        else
            rec = modelDrawShadow(model, 1, &mat, (AnimationState *)animation, 0);
    }
    if (flags64 & 0x40000000) {
        PERM_RANDOMIZE(
        char **name = lname;
        int i = 1;
        int secondary = 1;
        )
        for (; i >= 0; i--) {
            char *tag = findTagString(*name++, 0);
            if (tag) {
                int v[5];
                v[0] = 0;
                v[1] = 0;
                v[2] = 0;
                v[3] = 0;
                v[4] = 0;
                sf = 0.0f;
                sscanf(tag, (char *)D_00460780, &v[0], &v[1], &v[2], &v[3], &v[4], &sf);
                setDirLight(startHeading + (v[0] << 8), v[1] << 8, v[2], v[3], v[4], sf, secondary);
            }
            secondary = 0;
        }
    }
    rec = modelDraw(model, texture, 1, drawAt, &mat, (AnimationState *)animation, activeChunks, rec, 0);
    lightResetOptionalParams();
    flags &= ~0x100;
    return rec;
}
