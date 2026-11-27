// Hint: register allocation only (enemy/kind swap s3/s4); declaration order and the kind bit forms.
void Player::playerAttackEnemy(GameObject *enemy, int unused, float weight, int extraFlags)
{
    Player *self = this;
    PlayerGold *g = &player[self->slot];
    int range[2];
    if (self->flags & 0x20000)
        return;
    if (weight == 0) {
        bool blocked = false;
        if (worldHitscan(world, self->pos + Point3(0, 0, 36.0f), enemy->pos - self->pos, 1.0f, 0) >= 0)
            blocked = PERM_GENERAL(typeid(*enemy) != typeid(AutoProp), !(typeid(*enemy) == typeid(AutoProp)));
        if (blocked)
            return;
    }
    PERM_LINESWAP(
    int bonus = 0;
    int weaponFlags = 0;
    int kind = 1;
    int hand = 0;
    )
    item::description *weapon;
    if (g->equipped[0] && g->equipped[1] && featRankOf(self->slot, 0x40000) > 0 && (self->f450 & 1)) {
        weapon = g->weaponSets[2];
        hand = 1;
    } else
        weapon = g->weaponSets[g->weaponSet];
    self->playerRecomputeDamage(weapon, 0);
    if (weapon) {
        PERM_LINESWAP(
        kind = weapon->entry->flags;
        bonus = item::getAttackBonus(weapon);
        weaponFlags = (int)weapon->flags;
        )
    }
    if (g->animSet == 1) {
        if ((float)(frameNm - self->f440) >= 60.0f)
            kind |= 0x1000;
    }
    int bit;
    if (weight != 0)
        bit = 0x80000;
    else if (g->animSet != 3)
        bit = 0x40000;
    else if ((float)(frameNm - self->f440) >= 60.0f)
        bit = 0x80000;
    else
        bit = 0x40000;
    kind |= bit;
    if (weapon) {
        if (g->animSet == 4 || weapon->entry->weaponKind == 6) {
            self->playerRecomputeDamage(0, 0);
            kind |= 0x200000;
        }
    }
    if (self->f444 == 2) {
        kind |= 0x200000;
        float add = playerGetSlamDamageAdd(featRankOf(self->slot, 0x20000));
        g->damageMin += roundHalf(g->damageMin * add);
        g->damageMax += roundHalf(g->damageMax * add);
        if (enemy->flags & 0x20)
            self->doSlamEffect((Creature *)enemy);
    }
    if (weight != 0) {
        g->damageMin = roundHalf(g->damageMin * weight);
        g->damageMax = roundHalf(g->damageMax * weight);
    }
    range[0] = g->damageMin;
    range[1] = g->damageMax;
    SpellHarmTouch *touch = (SpellHarmTouch *)self->checkIfSpellIsRunning(typeid(SpellHarmTouch));
    if (touch) {
        touch->attack(enemy, &range[0], &range[1]);
        kind |= 0x200000;
    }
    if (gameAttackResolver(enemy, self, (float)range[0], (float)range[1], g->attack, bonus, weaponFlags, kind | extraFlags,
                           weapon, 0)) {
        if (enemy->flags & 0x20) {
            long long state = ((Creature *)enemy)->flags64;
            if (state & 0x2000)
                player[self->slot].weaponEffect[hand].hitKind = 3;
            else if (state & 0x1000)
                player[self->slot].weaponEffect[hand].hitKind = 2;
            else if (state & 0x40000)
                player[self->slot].weaponEffect[hand].hitKind = 1;
            else
                player[self->slot].weaponEffect[hand].hitKind = 0;
            player[self->slot].weaponEffect[hand].phase = 5;
        }
    }
}
