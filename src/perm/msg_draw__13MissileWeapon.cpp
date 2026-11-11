// 304/307 aligned: only the set-up of the sparkle loop differs (retail takes &at into s3 before zeroing the counter and
// stores at.x through s3, with the f1AC loads before the D_0047FD28 load); pointer-for-x gives 298/307 with other loads.
void MissileWeapon::msg_draw()
{
    Matrix34 mat;
    matMakeTransYawScale(&mat, pos, heading, 1.0f);
    modelClippingOn = 1;
    if (fFA)
        matRot(&mat, fFE, fFC);
    modelSetHalo(0, 0);
    AmbientOffset amb = D_00483B78[0];
    if (levelFlags & 0x100) {
        amb.v[0] = 0x28;
        amb.v[1] = 0x28;
        amb.v[2] = 0x28;
        amb.v[3] = 0x3C;
    }
    lightSetAmbientOffset(amb.v);
    if (f124.first) {
        Creature *c = (Creature *)f124.first->object;
        _modelHeader *model = c->getModel();
        if (model) {
            Point3 origin;
            Matrix33 rot;
            modelGetShadowPos(model, &c->animation, c->pos, c->heading, fF4, &origin, 0, &rot, c->speedScale);
            matMul(&rot, &rot, (Matrix33 *)&f100);
            matMakeTransYaw(&mat, origin, 0);
            matMul(&mat, &rot, &mat);
            matTrans(&mat, 0.0f, -24.0f, 0.0f);
            matScale(&mat, 3.0f, 1.0f, 3.0f);
        }
    }
    if (!f124.first) {
        item::description *d = (item::description *)f128;
        if (d && *(int *)d) {
            if (fF8) {
                fF8 = 0;
                fxRunWeapon(d, (_modelHeader *)f1BC, (fxWeaponState *)&f12C, pos, heading, 0, 0, 0.0f, 0, 0, 1.0f, &mat);
            } else {
                fxRunWeapon(d, (_modelHeader *)f1BC, (fxWeaponState *)&f12C, pos, heading, 0, 0, 1.0f, 1, 0, 1.0f, &mat);
            }
        }
    }
    modelDraw((_modelHeader *)f1BC, (_texture *)f1C0, 1, pos, &mat, 0, -1, 0, 0);
    lightResetOptionalParams();
    modelResetOptionalParams();
    if (!f124.first) {
        int kind = fD0;
        if (kind == 2 || kind == 5 || kind == 6) {
            SparkColor color = D_00462180[0];
            if (kind != 2) {
                color.r = 50;
                color.g = 100;
                color.b = 255;
                color.a = 128;
            }
            if (kind == 0 || kind == 3)
                color.a = 0;
            int i;
            Point3 at;
            PERM_RANDOMIZE(
            at.x = pos.x + f1AC.x * D_0047FD28;
            at.y = pos.y + f1AC.y * D_0047FD28;
            at.z = pos.z + f1AC.z * D_0047FD28;
            )
            for (i = 0; i < 10; i++) {
                float t = D_0047FD30 - i * D_0047FD2C;
                at.x = pos.x + f1AC.x * t;
                at.y = pos.y + f1AC.y * t;
                at.z = pos.z + f1AC.z * t;
                int a = color.a;
                if (a > 128)
                    a = 128;
                P_FaceSprite(at, 5.0f, (float)(5000 - i * 200) + isin(frameNm << 10) * 250.0f, color.r, color.g,
                             color.b, a, haloTexture1, (short)(frameNm << 9), 3);
            }
        }
    }
}
