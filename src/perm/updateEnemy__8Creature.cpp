// Only the float register numbering of the first distance block differs (280/303 aligned).
void Creature::updateEnemy()
{
    if (processing)
        return;
    GameObject *target = 0;
    if (confuseTimer || (flags64 & 0x4000000)) {
        listDestroy(&enemies);
        enemies.first = 0;
    } else {
        if (enemies.first) {
            if (isEnemy(firstEnemy())) {
                target = firstEnemy();
                PERM_LINESWAP(
                float meDist = distSq(&target->pos, &pos);
                float homeDist = distSq(&home, &target->pos);
                )
                if (frameNm - 0x1E0 >= lastHurtFrame) {
                    if (homeRadius * homeRadius < homeDist) {
                        if (distSq(&pos, &home) < homeDist && target->radius + radius + 50.0f < meDist)
                            target = 0;
                    }
                }
            }
        }
        if (!target) {
            if (hurtBy.first) {
                if (isEnemy((GameObject *)hurtBy.first->object)) {
                    GameObject *h = (GameObject *)hurtBy.first->object;
                    float homeDist = distSq(&home, &h->pos);
                    float r2 = homeRadius * homeRadius;
                    if (r2 * D_0047FBB8 < homeDist) {
                        target = h;
                        float meDist = distSq(&h->pos, &pos);
                        if (frameNm - 0x1E0 >= lastHurtFrame && r2 < homeDist) {
                            if (distSq(&pos, &home) < homeDist && target->radius + radius + 50.0f < meDist)
                                target = 0;
                        }
                    }
                }
            }
        }
        if (!target || !((frameNm ^ frameSlot) & 0x1F)) {
            GameObject *list[128];
            Point3 lo, hi;
            float reach = homeRadius * D_0047FBBC;
            Point3 *plo = &lo, *phi = &hi;
            plo->x = home.x - reach;
            lo.y = home.y - reach;
            lo.z = home.z - reach;
            phi->x = home.x + reach;
            hi.y = home.y + reach;
            hi.z = home.z + reach;
            int bestScore = 0;
            objectFindInBox(lo, hi, list, 128);
            float bestDist = homeRadius * homeRadius;
            int i;
            for (i = 0; list[i]; i++) {
                int score = isEnemy(list[i]);
                if (score) {
                    GameObject *o = list[i];
                    float dist = distSq(&pos, &o->pos);
                    if (dist < bestDist)
                        score++;
                    if (hurtBy.first && o == (GameObject *)hurtBy.first->object)
                        score++;
                    if (enemies.first && o == (GameObject *)enemies.first->object)
                        score++;
                    int better = 0;
                    if (bestScore < score || (score == bestScore && dist < bestDist))
                        better = 1;
                    if (better) {
                        target = list[i];
                        bestDist = dist;
                        bestScore = score;
                    }
                }
            }
        }
        if (!target || (enemies.first && enemies.first->object != target)) {
            listDestroy(&enemies);
            enemies.first = 0;
        }
        if (target && !enemies.first)
            listOnewayLink(&enemies, &target->list00, target);
    }
}
