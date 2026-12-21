// Constant level requirements and energy costs of the player skills; moves into the per-skill units
// (main/SkillBlessed, main/SkillFireStorm, ...) as they are decompiled.
#include "skill.h"

extern const char D_004793E8[];  // "hammerofwrath_rankdesc"
extern const char D_00479C10[];  // "shieldbash_rankdesc1"
extern const char D_00479C28[];  // "shieldbash_rankdesc2"
extern const char D_00478730[];  // "bash_rankdesc1"
extern const char D_00478740[];  // "bash_rankdesc2"
extern const char D_004788A0[];  // "ancestralcall_rankdesc2"
extern const char D_004783E0[];  // "multifire_rankdesc"
extern const char D_00477B00[];  // "diseasebolt_rankdesc2"
extern const char D_00477B18[];  // "diseasebolt_rankdesc1"
extern const char D_00477BC8[];  // "diseasetrail_rankdesc1"
extern const char D_00477BE0[];  // "diseasetrail_rankdesc2"
extern const char D_004788B8[];  // "ancestralcall_rankdesc1"
extern const char D_00477970[];  // "groundpound_rankdesc1"
extern const char D_00477958[];  // "groundpound_rankdesc2"
extern const char D_00478EF8[];  // "healing_rankdesc1"
extern const char D_00478F10[];  // "healing_rankdesc2"
extern const char D_004791B0[];  // "shockoffire_rankdesc"
extern const char D_00479198[];  // "shockoffire_rankdesc2"
extern const char D_00477858[];  // "shock_rankdesc1"
extern const char D_00477848[];  // "shock_rankdesc2"
extern const char D_004794C0[];  // "coneoffire_rankdesc"
extern const char D_004786C0[];  // "riposte_rankdesc"
extern const char D_00478F90[];  // "coneoffrost_rankdesc"
extern const char D_00479230[];  // "froststorm_rankdesc"
extern const char D_00477D60[];  // "darkness_rankdesc"
extern const char D_00477FE0[];  // "harmtouch_rankdesc"
extern const char D_00479A60[];  // "clericroot_rankdesc"
extern const char D_00479AD8[];  // "entangle_rankdesc"
extern const char D_00478198[];  // "firearrow_rankdesc"
extern const char D_00478248[];  // "coldarrow_rankdesc"
extern const char D_00479040[];  // "undeadshield_rankdesc"
extern const char D_00478D38[];  // "root_rankdesc"
extern const char D_00477DF0[];  // "convertenemy_rankdesc"
extern const char D_00477EA0[];  // "convertundead_rankdesc"
extern const char D_00477F38[];  // "cyclone_rankdesc"
extern const char D_00478D98[];  // "criticalhit_rankdesc"
extern const char D_00479970[];  // "lifetap_rankdesc"
extern const char D_00478A88[];  // "summonskeleton_rankdesc"
extern const char D_00479730[];  // "repulseundead_rankdesc"
extern const char D_004787A0[];  // "blessed_rankdesc"
extern const char D_00479540[];  // "regeneration_rankdesc"

// getEnergyCost is either a base value looked up through the vtable, or a linear ramp (level - 1) * a + b.
float SkillShockOfFire::getEnergyCost(int level) { return getBaseValue(level, 20); }
float SkillFrostStorm::getEnergyCost(int level) { return getBaseValue(level, 20); }
float SkillBlessed::getEnergyCost(int level) { return getBaseValue(level, 1); }
float SkillRoot::getEnergyCost(int level) { return getBaseValue(level, 20); }
float SkillCriticalHit::getEnergyCost(int level) { return getBaseValue(level, 20); }
float SkillRangerCriticalHit::getEnergyCost(int level) { return getBaseValue(level, 20); }
float SkillHealing::getEnergyCost(int level) { return getBaseValue(level, 14); }
float SkillBash::getEnergyCost(int level) { return getBaseValue(level, 19); }
float SkillClericRoot::getEnergyCost(int level) { return getBaseValue(level, 20); }
float SkillCyclone::getEnergyCost(int level) { return getBaseValue(level, 20); }
float SkillConvertEnemy::getEnergyCost(int level) { return getBaseValue(level, 4); }
float SkillConvertUndead::getEnergyCost(int level) { return getBaseValue(level, 10); }
float SkillPoisonArrow::getEnergyCost(int level) { return getBaseValue(level, 20); }
float SkillAncestralCall::getEnergyCost(int level) { return getBaseValue(level, 20); }
float SkillGroundPound::getEnergyCost(int level) { return getBaseValue(level, 4); }
float SkillMultiFire::getEnergyCost(int level) { return getBaseValue(level, 20); }
float SkillShock::getEnergyCost(int level) { return getBaseValue(level, 10); }
float SkillHarmTouch::getEnergyCost(int level) { return getBaseValue(level, 18); }
float SkillCharge::getEnergyCost(int level) { return getBaseValue(level, 20); }
float SkillHolyShield::getEnergyCost(int level) { return getBaseValue(level, 20); }
float SkillFireArrow::getEnergyCost(int level) { return getBaseValue(level, 20); }
float SkillExplodeArrow::getEnergyCost(int level) { return getBaseValue(level, 9); }
float SkillColdArrow::getEnergyCost(int level) { return getBaseValue(level, 20); }
float SkillDarkness::getEnergyCost(int level) { return getBaseValue(level, 1); }
float SkillEntangle::getEnergyCost(int level) { return getBaseValue(level, 1); }
float SkillConeOfFrost::getEnergyCost(int level) { return getBaseValue(level, 1); }
float SkillShieldBash::getEnergyCost(int level) { return getBaseValue(level, 0); }

int SkillBlessed::getSkillPointCost(int level) { return 1; }
int SkillBlindingLight::getSkillPointCost(int level) { return 1; }
int SkillDiseaseShield::getSkillPointCost(int level) { return 1; }
int SkillFireWeapons::getSkillPointCost(int level) { return 1; }
int SkillHolyStrike::getSkillPointCost(int level) { return 1; }
int SkillConeOfFire::getSkillPointCost(int level) { return 1; }
int SkillDarkness::getSkillPointCost(int level) { return level * 3; }
int SkillDismissUndead::getSkillPointCost(int level) { return 1; }
int SkillSummonSkeleton::getSkillPointCost(int level) { return 1; }
int SkillRegeneration::getSkillPointCost(int level) { return 1; }
int SkillFireFlares::getSkillPointCost(int level) { return 1; }
int SkillHammerOfWrath::getSkillPointCost(int level) { return 1; }
int SkillRepulseUndead::getSkillPointCost(int level) { return 1; }
int SkillDiseaseBolt::getSkillPointCost(int level) { return 1; }
int SkillColdWeapons::getSkillPointCost(int level) { return 1; }
int SkillUndeadShield::getSkillPointCost(int level) { return 1; }
int SkillLightningWeapons::getSkillPointCost(int level) { return 1; }
int SkillRiposte::getSkillPointCost(int level) { return 1; }
int SkillDiseaseTrail::getSkillPointCost(int level) { return 1; }
int SkillPoisonRain::getSkillPointCost(int level) { return 1; }
int SkillFireStorm::getSkillPointCost(int level) { return 1; }
int SkillWizardBeam::getSkillPointCost(int level) { return 1; }

float SkillLifeTap::getEnergyCost(int level)
{
    getRank(level, 1);
    return 0.0f;
}

void SkillBlessed::getRankDescription(unsigned short *buf, int level)
{
    int v = getRankValue(0, level);
    usprintf(buf, textGetString((char *)D_004787A0), (float)v, 0, 0, 0, 0, 0, 0, 0);
}

void SkillRegeneration::getRankDescription(unsigned short *buf, int level)
{
    int v = getRankValue(0, level);
    usprintf(buf, textGetString((char *)D_00479540), (float)v, 0, 0, 0, 0, 0, 0, 0);
}

void SkillLifeTap::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    usprintf(buf, textGetString((char *)D_00479970), (float)a, (float)b, 0, 0, 0, 0, 0, 0);
}

void SkillSummonSkeleton::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    usprintf(buf, textGetString((char *)D_00478A88), (float)a, (float)b, 0, 0, 0, 0, 0, 0);
}

extern const char D_00478E18[];
extern const char D_00478E30[];

void SkillHolyShield::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    if (b >= 2)
        usprintf(buf, textGetString((char *)D_00478E18), (float)a, (float)b, 0, 0, 0, 0, 0, 0);
    else
        usprintf(buf, textGetString((char *)D_00478E30), (float)a, (float)b, 0, 0, 0, 0, 0, 0);
}

void SkillRepulseUndead::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    usprintf(buf, textGetString((char *)D_00479730), (float)a, (float)b, 0, 0, 0, 0, 0, 0);
}

void SkillCyclone::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    usprintf(buf, textGetString((char *)D_00477F38), (float)a, (float)b, (float)c, 0, 0, 0, 0, 0);
}

void SkillCriticalHit::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    usprintf(buf, textGetString((char *)D_00478D98), (float)a, (float)c, (float)b, 0, 0, 0, 0, 0);
}

extern const char D_00479B48[];  // "rangercriticalhit_rankdesc"
extern const char D_00479B68[];  // "rangercriticalhit_rankdesc2"

void SkillRangerCriticalHit::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    if (b)
        usprintf(buf, textGetString((char *)D_00479B48), (float)a, (float)c, (float)b, 0, 0, 0, 0, 0);
    else
        usprintf(buf, textGetString((char *)D_00479B68), (float)a, (float)c, (float)b, (float)b, (float)b, (float)b, (float)b, (float)b);
}

void SkillUndeadShield::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    usprintf(buf, textGetString((char *)D_00479040), (float)a, (float)b, (float)c, 0, 0, 0, 0, 0);
}

// The word "enemy"/"enemies" is passed as a float argument too (its pointer value), as in retail.
void SkillRoot::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    unsigned short *fmt = textGetString((char *)D_00478D38);
    unsigned short *word = getEnemyWord(a);
    usprintf(buf, fmt, (float)a, (float)(int)word, (float)b, (float)c, 0, 0, 0, 0);
}

void SkillConvertEnemy::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    unsigned short *fmt = textGetString((char *)D_00477DF0);
    unsigned short *word = getEnemyWord(a);
    usprintf(buf, fmt, (float)a, (float)(int)word, (float)b, (float)c, 0, 0, 0, 0);
}

void SkillConvertUndead::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    unsigned short *fmt = textGetString((char *)D_00477EA0);
    unsigned short *word = getEnemyWord(a);
    usprintf(buf, fmt, (float)a, (float)(int)word, (float)b, (float)c, 0, 0, 0, 0);
}

void SkillClericRoot::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    unsigned short *fmt = textGetString((char *)D_00479A60);
    unsigned short *word = getEnemyWord(a);
    usprintf(buf, fmt, (float)a, (float)(int)word, (float)b, (float)c, 0, 0, 0, 0);
}

void SkillEntangle::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    unsigned short *fmt = textGetString((char *)D_00479AD8);
    unsigned short *word = getEnemyWord(a);
    usprintf(buf, fmt, (float)a, (float)(int)word, (float)b, (float)c, 0, 0, 0, 0);
}

void SkillFireArrow::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level) / 12;
    int c = getRankValue(2, level);
    usprintf(buf, textGetString((char *)D_00478198), (float)a, (float)b, (float)c, 0, 0, 0, 0, 0);
}

void SkillColdArrow::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(2, level);
    int b = getRankValue(1, level) / 12;
    int c = getRankValue(3, level);
    usprintf(buf, textGetString((char *)D_00478248), (float)a, (float)b, (float)c, 0, 0, 0, 0, 0);
}

void SkillHarmTouch::getRankDescription(unsigned short *buf, int level)
{
    int lo, hi;
    getRange(0.2f, 0, level, 0, &lo, &hi);
    int c = getRankValue(1, level);
    usprintf(buf, textGetString((char *)D_00477FE0), (float)lo, (float)hi, (float)c, 0, 0, 0, 0, 0);
}

void SkillDarkness::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int d = getRankValue(3, level);
    int lo, hi;
    getRange(0.2f, 1, level, 0, &lo, &hi);
    usprintf(buf, textGetString((char *)D_00477D60), (float)lo, (float)hi, (float)a, (float)d, 0, 0, 0, 0);
}

void SkillConeOfFrost::getRankDescription(unsigned short *buf, int level)
{
    int lo, hi;
    getRange(0.2f, 0, level, 0, &lo, &hi);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    usprintf(buf, textGetString((char *)D_00478F90), (float)lo, (float)hi, (float)c, (float)b, 0, 0, 0, 0);
}

void SkillFrostStorm::getRankDescription(unsigned short *buf, int level)
{
    int lo, hi;
    getRange(0.2f, 0, level, 0, &lo, &hi);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    usprintf(buf, textGetString((char *)D_00479230), (float)lo, (float)hi, (float)b, (float)c, 0, 0, 0, 0);
}

// round half away from zero
static inline int roundHalf(float v)
{
    return v >= 0.0f ? (int)(v + 0.5f) : (int)(v - 0.5f);
}

// a + a * k, rounded to the nearest integer
static inline int scaleRound(int a, float k)
{
    float fa = a;
    float v = fa + fa * k;
    return v >= 0.0f ? (int)(v + 0.5f) : (int)(v - 0.5f);
}

void SkillDiseaseBolt::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    if (a && b)
        usprintf(buf, textGetString((char *)D_00477B00), (float)a, (float)scaleRound(a, 0.2f), (float)b, 0, 0, 0, 0, 0);
    else
        usprintf(buf, textGetString((char *)D_00477B18), (float)a, (float)scaleRound(a, 0.2f), 0, 0, 0, 0, 0, 0);
}

void SkillDiseaseTrail::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int c = getRankValue(1, level);
    if (c == 1)
        usprintf(buf, textGetString((char *)D_00477BC8), (float)a, (float)scaleRound(a, 0.2f), (float)c, 0, 0, 0, 0, 0);
    else
        usprintf(buf, textGetString((char *)D_00477BE0), (float)a, (float)scaleRound(a, 0.2f), (float)c, 0, 0, 0, 0, 0);
}

void SkillConeOfFire::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int c = getRankValue(1, level);
    usprintf(buf, textGetString((char *)D_004794C0), (float)a, (float)scaleRound(a, 0.2f), (float)c, 0, 0, 0, 0, 0);
}

void SkillRiposte::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int c = getRankValue(1, level);
    usprintf(buf, textGetString((char *)D_004786C0), (float)a, (float)scaleRound(a, 0.2f), (float)c, 0, 0, 0, 0, 0);
}

void SkillShock::getRankDescription(unsigned short *buf, int level)
{
    int n = getRankValue(1, level) + 1;
    int lo, hi;
    getRange(0.2f, 0, level, 0, &lo, &hi);
    if (n >= 2)
        usprintf(buf, textGetString((char *)D_00477848), (float)lo, (float)hi, (float)n, 0, 0, 0, 0, 0);
    else
        usprintf(buf, textGetString((char *)D_00477858), (float)lo, (float)hi, 0, 0, 0, 0, 0, 0);
}

void SkillShockOfFire::getRankDescription(unsigned short *buf, int level)
{
    int a[4];
    getRange(0.2f, 0, level, 0, &a[0], &a[1]);
    getRange(0.2f, 1, level, 0, &a[2], &a[3]);
    int n = getRankValue(2, level);
    if (n)
        usprintf(buf, textGetString((char *)D_00479198), (float)a[0], (float)a[1], (float)a[2], (float)a[3], (float)n,
                 0, 0, 0);
    else
        usprintf(buf, textGetString((char *)D_004791B0), (float)a[0], (float)a[1], 0, 0, 0, 0, 0, 0);
}

void SkillHealing::getRankDescription(unsigned short *buf, int level)
{
    if (level < 5)
        usprintf(buf, textGetString((char *)D_00478EF8), getRankValue(0, level), 0, 0, 0, 0, 0, 0, 0);
    else
        usprintf(buf, textGetString((char *)D_00478F10), getRankValue(0, level), getRankValue(1, level),
                 getRankValue(2, level), 0, 0, 0, 0, 0);
}

void SkillGroundPound::getRankDescription(unsigned short *buf, int level)
{
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    int d = getRankValue(3, level);
    int lo, hi;
    getRange(0.2f, 0, level, 0, &lo, &hi);
    if (c)
        usprintf(buf, textGetString((char *)D_00477958), (float)lo, (float)hi, (float)b, (float)c, (float)d, 0, 0, 0);
    else
        usprintf(buf, textGetString((char *)D_00477970), (float)lo, (float)hi, (float)b, 0, 0, 0, 0, 0);
}

void SkillBash::getRankDescription(unsigned short *buf, int level)
{
    int lo, hi;
    getRange(0.2f, 0, level, 0, &lo, &hi);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    int d = getRankValue(3, level);
    if (d == 1)
        usprintf(buf, textGetString((char *)D_00478730), (float)lo, (float)hi, (float)b, (float)c, 0, 0, 0, 0);
    else
        usprintf(buf, textGetString((char *)D_00478740), (float)lo, (float)hi, (float)d, (float)b, (float)c, 0, 0, 0);
}

void SkillShieldBash::getRankDescription(unsigned short *buf, int level)
{
    int lo, hi;
    getRange(0.2f, 0, level, 0, &lo, &hi);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    int d = getRankValue(3, level);
    if (d == 1)
        usprintf(buf, textGetString((char *)D_00479C10), (float)lo, (float)hi, (float)b, (float)c, 0, 0, 0, 0);
    else
        usprintf(buf, textGetString((char *)D_00479C28), (float)lo, (float)hi, (float)d, (float)b, (float)c, 0, 0, 0);
}

void SkillAncestralCall::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    int d = getRankValue(3, level);
    if (d)
        usprintf(buf, textGetString((char *)D_004788A0), (float)a, (float)b, (float)c, (float)d, 0, 0, 0, 0);
    else    // d is 0 here; retail reuses (float)d for every unused argument
        usprintf(buf, textGetString((char *)D_004788B8), (float)a, (float)b, (float)c, (float)d, (float)d, (float)d,
                 (float)d, (float)d);
}

void SkillMultiFire::getRankDescription(unsigned short *buf, int level)
{
    int rank = getRank(level, 20);
    int a = getRankValue(0, rank);
    int b = getRankValue(2, rank);
    usprintf(buf, textGetString((char *)D_004783E0), (float)b, (float)a, 0, 0, 0, 0, 0, 0);
}

#ifdef NONMATCHING
// 93/96 aligned (95/96 with the rounding of the second pair): same operations and size; only `mtc1 zero,$f0` and the `mtc1 v0,$f13`
// of the second rounding are in the opposite order (a scheduling difference; the local-variable spellings of the roundings
// are worse, 51/98).
void SkillHammerOfWrath::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    usprintf(buf, textGetString((char *)D_004793E8), (float)a, (float)roundHalf(a + a * 0.2f), (float)b,
             (float)roundHalf(b + b * 0.2f), (float)c, 0, 0, 0);
}
#endif

float SkillLifeTap::getChance(int level)
{
    int rank = getRank(level, 1);
    return getRankValue(0, rank) * 0.01f;
}

int SkillLifeTap::getAmount(int level)
{
    int rank = getRank(level, 1);
    return getRankValue(1, rank);
}

int SkillRegeneration::getRegenAmount(int level) { return getRankValue(0, level); }

float SkillSummonSkeleton::getEnergyCost(int level) { return (level - 1) * 5.0f + 81.0f; }
float SkillHammerOfWrath::getEnergyCost(int level) { return (level - 1) * 4.0f + 48.0f; }
float SkillUndeadShield::getEnergyCost(int level) { return (level - 1) * 4.000025f + 41.0f; }
float SkillColdWeapons::getEnergyCost(int level) { return (level - 1) * 9.0f + 137.0f; }
float SkillDismissUndead::getEnergyCost(int level) { return (level - 1) * 5.000007f + 107.0f; }
float SkillPoisonRain::getEnergyCost(int level) { return (level - 1) * 12.0f + 222.0f; }
float SkillDiseaseBolt::getEnergyCost(int level) { return (level - 1) * 2.000013f + 9.0f; }
float SkillConeOfFire::getEnergyCost(int level) { return (level - 1) * 2.000002f + 42.0f; }
float SkillLightningWeapons::getEnergyCost(int level) { return (level - 1) * 9.0f + 102.0f; }
float SkillShockOfFrost::getEnergyCost(int level) { return (level - 1) * 3.000033f + 7.0f; }
float SkillDiseaseShield::getEnergyCost(int level) { return (level - 1) * 4.000017f + 43.0f; }
float SkillHolyStrike::getEnergyCost(int level) { return (level - 1) * 3.0f + 7.0f; }
float SkillRepulseUndead::getEnergyCost(int level) { return (level - 1) * 4.0f + 59.0f; }
float SkillBlindingLight::getEnergyCost(int level) { return (level - 1) * 2.999998f + 45.0f; }
float SkillDiseaseTrail::getEnergyCost(int level) { return (level - 1) * 2.999997f + 28.0f; }
float SkillFireFlares::getEnergyCost(int level) { return (level - 1) * 6.0f + 122.0f; }
float SkillFireStorm::getEnergyCost(int level) { return (level - 1) * 6.000005f + 120.0f; }
float SkillWizardBeam::getEnergyCost(int level) { return (level - 1) * 2.000008f + 22.0f; }
float SkillFireWeapons::getEnergyCost(int level) { return (level - 1) * 10.0f + 195.0f; }

int SkillShockOfFire::getLevelRequirement(int level) { return 15; }
int SkillBlessed::getLevelRequirement(int level) { return 8; }
int SkillLightningWeapons::getLevelRequirement(int level) { return 12; }
int SkillPoisonRain::getLevelRequirement(int level) { return 20; }
int SkillSummonSkeleton::getLevelRequirement(int level) { return 15; }
int SkillBash::getLevelRequirement(int level) { return 10; }
int SkillFireStorm::getLevelRequirement(int level) { return 20; }
int SkillConeOfFire::getLevelRequirement(int level) { return 28; }
int SkillRoot::getLevelRequirement(int level) { return 25; }
int SkillCriticalHit::getLevelRequirement(int level) { return 8; }
int SkillRangerCriticalHit::getLevelRequirement(int level) { return 10; }
int SkillRepulseUndead::getLevelRequirement(int level) { return 15; }
int SkillDismissUndead::getLevelRequirement(int level) { return 25; }
int SkillColdWeapons::getLevelRequirement(int level) { return 15; }
int SkillCyclone::getLevelRequirement(int level) { return 18; }
int SkillShockOfFrost::getLevelRequirement(int level) { return 1; }
int SkillFireFlares::getLevelRequirement(int level) { return 20; }
int SkillHealing::getLevelRequirement(int level) { return 8; }
int SkillShieldBash::getLevelRequirement(int level) { return 5; }
int SkillDiseaseTrail::getLevelRequirement(int level) { return 8; }
int SkillHammerOfWrath::getLevelRequirement(int level) { return 10; }
int SkillDiseaseBolt::getLevelRequirement(int level) { return 3; }
int SkillWizardBeam::getLevelRequirement(int level) { return 10; }
int SkillRiposte::getLevelRequirement(int level) { return 12; }
int SkillHolyStrike::getLevelRequirement(int level) { return 1; }
int SkillRegeneration::getLevelRequirement(int level) { return 5; }
int SkillBlindingLight::getLevelRequirement(int level) { return 15; }
int SkillDiseaseShield::getLevelRequirement(int level) { return 10; }
int SkillDarkness::getLevelRequirement(int level) { return level * 4; }
int SkillUndeadShield::getLevelRequirement(int level) { return 10; }
int SkillEntangle::getLevelRequirement(int level) { return 25; }
int SkillFireWeapons::getLevelRequirement(int level) { return 20; }
int SkillClericRoot::getLevelRequirement(int level) { return 20; }
int SkillShockOfFrost::getSkillPointCost(int level) { return 1; }

int SkillBlunt::getSkillPointCost(int level) { return level; }
int SkillBlunt::getLevelRequirement(int level) { return level * 4; }
int SkillSlashing::getSkillPointCost(int level) { return level; }
int SkillSlashing::getLevelRequirement(int level) { return level * 4; }
int SkillResistPoison::getSkillPointCost(int level) { return level; }
int SkillResistPoison::getLevelRequirement(int level) { return level * 4; }

int SkillDiseaseBolt::canCast(Creature *c) { return 1; }
int SkillHolyStrike::canCast(Creature *c) { return 1; }
int SkillConeOfFire::canCast(Creature *c) { return 1; }
int SkillBlindingLight::canCast(Creature *c) { return 1; }
int SkillShockOfFrost::canCast(Creature *c) { return 1; }
int SkillPoisonRain::canCast(Creature *c) { return 1; }

// Constructors: the base Skill(maxRank, v) sets the rank limit and field 8; the derived class names itself.
// (Placed at the end of the file: constructors defined earlier changed the code of later functions in the build.)
extern const char D_00478188[];  // "firearrow"
extern const char D_00478238[];  // "coldarrow"
extern const char D_004782E8[];  // "poisonarrow"
extern const char D_004783B8[];  // "multifire"
extern const char D_00478478[];  // "explodearrow"
extern const char D_004862E0[];  // "riposte"
extern const char D_00479530[];  // "regeneration"
extern const char D_00486530[];  // "lifetap"

SkillFireArrow::SkillFireArrow() : Skill(30, 8)
{
    name = D_00478188;
    f04 = 0;
}

SkillColdArrow::SkillColdArrow() : Skill(30, 8)
{
    name = D_00478238;
    f04 = 0;
}

SkillPoisonArrow::SkillPoisonArrow() : Skill(30, 8)
{
    name = D_004782E8;
    f04 = 0;
}

SkillMultiFire::SkillMultiFire() : Skill(30, 8)
{
    name = D_004783B8;
    f04 = 0;
}

SkillExplodeArrow::SkillExplodeArrow() : Skill(30, 8)
{
    name = D_00478478;
    f04 = 0;
}

SkillRiposte::SkillRiposte() : Skill(30, 3)
{
    name = D_004862E0;
    f04 = 0;
}

SkillRegeneration::SkillRegeneration() : Skill(30, 3)
{
    name = D_00479530;
    f04 = 0;
}

SkillLifeTap::SkillLifeTap() : Skill(30, 3)
{
    name = D_00486530;
    f04 = 0;
}

extern const char D_00486100[];  // "shock"

SkillShock::SkillShock() : Skill(30)
{
    name = D_00486100;
    f04 = 0;
    f08 = 0;
}

extern const char D_00478F80[];  // "coneoffrost"
extern const char D_004794B0[];  // "coneoffire"
extern const char D_004795C0[];  // "wizardbeam"

SkillConeOfFrost::SkillConeOfFrost() : Skill(30, 1)
{
    name = D_00478F80;
    f04 = 0;
}

SkillConeOfFire::SkillConeOfFire() : Skill(30, 1)
{
    name = D_004794B0;
    f04 = 0;
}

SkillWizardBeam::SkillWizardBeam() : Skill(30, 1)
{
    name = D_004795C0;
    f04 = 0;
}

// Skills with no extra fields set: both of the first two fields are zero.
extern const char D_00477908[];  // "groundpound"
extern const char D_00486150[];  // "charge"
extern const char D_00477AF0[];  // "diseasebolt"
extern const char D_00477BB8[];  // "diseasetrail"
extern const char D_00477C98[];  // "diseaseshield"
extern const char D_00477D50[];  // "darkness"
extern const char D_004780D0[];  // "firestorm"
extern const char D_00478600[];  // "fireflares"
extern const char D_004862F0[];  // "bash"
extern const char D_00486310[];  // "blessed"
extern const char D_004787F8[];  // "minorhealing"
extern const char D_004863B8[];  // "root"
extern const char D_00479100[];  // "holystrike"
extern const char D_00478B10[];  // "lightningweapons"
extern const char D_00486410[];  // "healing"
extern const char D_00479030[];  // "undeadshield"
extern const char D_00479188[];  // "shockoffire"
extern const char D_00478D88[];  // "criticalhit"
extern const char D_00478E08[];  // "holyshield"
extern const char D_00478BD8[];  // "fireweapons"
extern const char D_00478C88[];  // "coldweapons"
extern const char D_00479208[];  // "froststorm"
extern const char D_004793D8[];  // "hammerofwrath"
extern const char D_004799B8[];  // "poisonrain"
extern const char D_00478A60[];  // "summonskeleton"
extern const char D_00479B30[];  // "rangercriticalhit"
extern const char D_00479658[];  // "blindinglight"
extern const char D_00479708[];  // "repulseundead"
extern const char D_00479AC8[];  // "entangle"
extern const char D_00479BF0[];  // "shieldbash"
extern const char D_00479800[];  // "dismissundead"
extern const char D_00479A50[];  // "clericroot"
extern const char D_004798D0[];  // "shockoffrost"

SkillGroundPound::SkillGroundPound() : Skill(30)
{
    name = D_00477908;
    f04 = 0;
    f08 = 0;
}

#ifdef NONMATCHING
// 16/28 aligned, same size: the stores are retail's; the float registers come out rotated (retail loads a, b into
// $f2, $f3 and 0.25 into $f4; ours a, b into $f3, $f4 and 0.25 into $f2) and the li's of 1 and 10 swap registers.
// Tried: `short one = 1, ten = 10` locals as the upstream C has (14/28).





// 20/22 aligned, same size: same quirk as SkillShock::initRamps (skillshockcast.cpp): ours hoists the last `= 1` store
// (f3A) to the front, retail keeps source order.
// Disease bolt's per-rank tables.
void SkillDiseaseBolt::initRamps()
{
    float d = 4.0f;
    float a = 0.333f;
    float b = 2.000004f;
    float c = 0.1f;
    f18 = 0x17;
    f50 = c;
    f24 = d;
    f10 = 5;
    f28 = a;
    f42 = 2;
    f4C = b;
    f44 = 1;
    f0E = 1;
    f1A = 1;
    f38 = 1;
    f3A = 1;
}
#endif

// Sets the per-rank ramps, ramp by ramp.
void SkillConvertUndead::initRamps()
{
    rampLevel[0] = 1;
    rampBase[0] = 1;
    rampRate[0] = 0.200001f;
    rampLevel[1] = 1;
    rampBase[1] = 0xF;
    rampRate[1] = 1.000996f;
    rampLevel[2] = 1;
    rampBase[2] = 0x28;
    rampRate[2] = 2.0f;
    rampLevel[4] = 1;
    rampBase[4] = 0x68;
    rampRate[4] = 4.999841f;
}

// Sets the per-rank ramps, ramp by ramp.
void SkillGroundPound::initRamps()
{
    rampLevel[0] = 1;
    rampBase[0] = 0x46;
    rampRate[0] = 9.999862f;
    rampLevel[1] = 1;
    rampBase[1] = 6;
    rampRate[1] = 0.999981f;
    rampLevel[2] = 10;
    rampBase[2] = 10;
    rampRate[2] = 2.999982f;
    rampLevel[3] = 10;
    rampBase[3] = 2;
    rampRate[3] = 0.25f;
    rampLevel[4] = 1;
    rampBase[4] = 0x1C;
    rampRate[4] = 2.999965f;
}

extern const char D_004779E8[];
extern const char D_00477A00[];
extern const char D_00477A18[];
// Charge's rank text: the first value (and its +20% rounded), then the further ranked values the skill has, picking the
// longest of three texts.
void SkillCharge::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    int d = getRankValue(3, level);
    float t;
    if (d != 0 && c != 0 && b != 0) {
        unsigned short *s = textGetString((char *)D_004779E8);
        float fa = (float)a;
        float r1;
        float fb;
        float r2;
        t = fa + fa * 0.2f;
        r1 = (float)(int)(t >= 0.0f ? t + 0.5f : t - 0.5f);
        fb = (float)b;
        t = fb + fb * 0.2f;
        r2 = (float)(int)(t >= 0.0f ? t + 0.5f : t - 0.5f);
        usprintf(buf, s, fa, r1, fb, r2, (float)c, (float)d, 0, 0);
    } else if (c != 0 && b != 0) {
        unsigned short *s = textGetString((char *)D_00477A00);
        float fa = (float)a;
        float r1;
        float fb;
        float r2;
        t = fa + fa * 0.2f;
        r1 = (float)(int)(t >= 0.0f ? t + 0.5f : t - 0.5f);
        fb = (float)b;
        t = fb + fb * 0.2f;
        r2 = (float)(int)(t >= 0.0f ? t + 0.5f : t - 0.5f);
        usprintf(buf, s, fa, r1, fb, r2, (float)c, 0, 0, 0);
    } else {
        unsigned short *s = textGetString((char *)D_00477A18);
        float fa = (float)a;
        float r1;
        t = fa + fa * 0.2f;
        r1 = (float)(int)(t >= 0.0f ? t + 0.5f : t - 0.5f);
        usprintf(buf, s, fa, r1, 0, 0, 0, 0, 0, 0);
    }
}

SkillCharge::SkillCharge() : Skill(30)
{
    name = D_00486150;
    f04 = 0;
    f08 = 0;
}

#ifdef NONMATCHING
// 25/28 aligned, same size: ours hoists the f10 store to the front of the integer stores (same scheduling quirk as
// SkillShock::initRamps); the float stores are retail's.
// Charge's per-rank tables.
void SkillCharge::initRamps()
{
    float a = 9.99975872f;
    float b = 2.999979973f;
    float c = 1.330980897f;
    float d = 0.3329949975f;
    float e = 2.999949932f;
    f34 = e;
    f18 = 0x78;
    f24 = a;
    f1A = 0x37;
    f28 = b;
    f12 = 10;
    f1C = 3;
    f2C = c;
    f14 = 8;
    f30 = d;
    f16 = 1;
    f20 = 0x23;
    f1E = 1;
    f0E = 1;
    f10 = 10;
}
#endif

SkillDiseaseBolt::SkillDiseaseBolt() : Skill(30)
{
    name = D_00477AF0;
    f04 = 0;
    f08 = 0;
}

SkillDiseaseTrail::SkillDiseaseTrail() : Skill(30)
{
    name = D_00477BB8;
    f04 = 0;
    f08 = 0;
}

SkillDiseaseShield::SkillDiseaseShield() : Skill(30)
{
    name = D_00477C98;
    f04 = 0;
    f08 = 0;
}

SkillDarkness::SkillDarkness() : Skill(30)
{
    name = D_00477D50;
    f04 = 0;
    f08 = 0;
}

SkillFireStorm::SkillFireStorm() : Skill(30)
{
    name = D_004780D0;
    f04 = 0;
    f08 = 0;
}

extern const char D_00478890[];  // "ancestralcall"

SkillAncestralCall::SkillAncestralCall() : Skill(30, (char)1)
{
    name = D_00478890;
    f08 = 0;
}

SkillFireFlares::SkillFireFlares() : Skill(30)
{
    name = D_00478600;
    f04 = 0;
    f08 = 0;
}

SkillBash::SkillBash() : Skill(30)
{
    name = D_004862F0;
    f04 = 0;
    f08 = 0;
}

SkillBlessed::SkillBlessed() : Skill(30)
{
    name = D_00486310;
    f04 = 0;
    f08 = 0;
}

SkillMinorHealing::SkillMinorHealing() : Skill(30)
{
    name = D_004787F8;
    f04 = 0;
    f08 = 0;
}

SkillRoot::SkillRoot() : Skill(30)
{
    name = D_004863B8;
    f04 = 0;
    f08 = 0;
}

SkillHolyStrike::SkillHolyStrike() : Skill(30)
{
    name = D_00479100;
    f04 = 0;
    f08 = 0;
}

SkillLightningWeapons::SkillLightningWeapons() : Skill(30)
{
    name = D_00478B10;
    f04 = 0;
    f08 = 0;
}

SkillHealing::SkillHealing() : Skill(30)
{
    name = D_00486410;
    f04 = 0;
    f08 = 0;
}

SkillUndeadShield::SkillUndeadShield() : Skill(30)
{
    name = D_00479030;
    f04 = 0;
    f08 = 0;
}

SkillShockOfFire::SkillShockOfFire() : Skill(30)
{
    name = D_00479188;
    f04 = 0;
    f08 = 0;
}

SkillCriticalHit::SkillCriticalHit() : Skill(30)
{
    name = D_00478D88;
    f04 = 0;
    f08 = 0;
}

SkillHolyShield::SkillHolyShield() : Skill(30)
{
    name = D_00478E08;
    f04 = 0;
    f08 = 0;
}

SkillFireWeapons::SkillFireWeapons() : Skill(30)
{
    name = D_00478BD8;
    f04 = 0;
    f08 = 0;
}

SkillColdWeapons::SkillColdWeapons() : Skill(30)
{
    name = D_00478C88;
    f04 = 0;
    f08 = 0;
}

SkillFrostStorm::SkillFrostStorm() : Skill(30)
{
    name = D_00479208;
    f04 = 0;
    f08 = 0;
}

SkillHammerOfWrath::SkillHammerOfWrath() : Skill(30)
{
    name = D_004793D8;
    f04 = 0;
    f08 = 0;
}

SkillPoisonRain::SkillPoisonRain() : Skill(30)
{
    name = D_004799B8;
    f04 = 0;
    f08 = 0;
}

SkillSummonSkeleton::SkillSummonSkeleton() : Skill(30)
{
    name = D_00478A60;
    f04 = 0;
    f08 = 0;
}

SkillRangerCriticalHit::SkillRangerCriticalHit() : Skill(30)
{
    name = D_00479B30;
    f04 = 0;
    f08 = 0;
}

SkillBlindingLight::SkillBlindingLight() : Skill(180)
{
    name = D_00479658;
    f08 = 0;
    f04 = 0;
}

extern const char D_00477DE0[];  // "convertenemy"
extern const char D_00477E78[];  // "convertundead"

SkillConvertEnemy::SkillConvertEnemy() : Skill(600)
{
    name = D_00477DE0;
    f08 = 0;
    f04 = 0;
}

SkillConvertUndead::SkillConvertUndead() : Skill(600)
{
    name = D_00477E78;
    f08 = 0;
    f04 = 0;
}

SkillRepulseUndead::SkillRepulseUndead() : Skill(30)
{
    name = D_00479708;
    f04 = 0;
    f08 = 0;
}

SkillEntangle::SkillEntangle() : Skill(30)
{
    name = D_00479AC8;
    f04 = 0;
    f08 = 0;
}

SkillShieldBash::SkillShieldBash() : Skill(30)
{
    name = D_00479BF0;
    f04 = 0;
    f08 = 0;
}

SkillDismissUndead::SkillDismissUndead() : Skill(30)
{
    name = D_00479800;
    f04 = 0;
    f08 = 0;
}

SkillClericRoot::SkillClericRoot() : Skill(30)
{
    name = D_00479A50;
    f04 = 0;
    f08 = 0;
}

SkillShockOfFrost::SkillShockOfFrost() : Skill(30)
{
    name = D_004798D0;
    f04 = 0;
    f08 = 0;
}

struct RampObject { char pad[0xC]; unsigned int flags; };
struct RampNode { char pad[0xC]; RampObject *object; };

// The value of a ramp for a player-flagged object, otherwise the creature's.
int Skill::evaluateRampAtRank(int index, int rank, GameObject *who)
{
    if (who && (((RampObject *)who)->flags & 0x40))
        return getRankValue(index, rank);
    return vfn11(index, rank);
}

// The same, judged by the first object of a list.
int Skill::evaluateRampAtRank(int index, int rank, ListHead *who)
{
    RampNode *n = *(RampNode **)who;
    if (n && (n->object->flags & 0x40))
        return getRankValue(index, rank);
    return vfn11(index, rank);
}

extern const char D_00463368[];
extern const char D_00463378[];

void SkillBlunt::getRankDescription(unsigned short *buf, int level)
{
    int v = 0;
    if (level > 0)
        v = level * 5 + 10;
    usprintf(buf, textGetString((char *)D_00463368), (float)v, 0, 0, 0, 0, 0, 0, 0);
}

void SkillSlashing::getRankDescription(unsigned short *buf, int level)
{
    int v = 0;
    if (level > 0)
        v = level * 5 + 10;
    usprintf(buf, textGetString((char *)D_00463378), (float)v, 0, 0, 0, 0, 0, 0, 0);
}

extern const char D_00463388[];

void SkillResistPoison::getRankDescription(unsigned short *buf, int level)
{
    usprintf(buf, textGetString((char *)D_00463388), (float)(level * 5), 0, 0, 0, 0, 0, 0, 0);
}

extern const char D_00478BE8[];
extern const char D_00478C00[];

void SkillFireWeapons::getRankDescription(unsigned short *buf, int level)
{
    int r0 = getRankValue(0, level);
    int r1 = getRankValue(1, level);
    int r2 = getRankValue(2, level);
    int r3 = getRankValue(3, level);
    float t;
    float y;
    if (!r2) {
        unsigned short *s = textGetString((char *)D_00478BE8);
        float x = (float)r0;
        t = x + x * 0.2f;
        if (t >= 0.0f)
            y = (float)(int)(t + 0.5f);
        else
            y = (float)(int)(t - 0.5f);
        usprintf(buf, s, x, y, (float)r1, 0, 0, 0, 0, 0);
        return;
    }
    {
        unsigned short *s = textGetString((char *)D_00478C00);
        float x = (float)r0;
        float w;
        float h;
        t = x + x * 0.2f;
        if (t >= 0.0f)
            y = (float)(int)(t + 0.5f);
        else
            y = (float)(int)(t - 0.5f);
        w = (float)r3;
        t = w + w * 0.2f;
        if (t >= 0.0f)
            h = (float)(int)(t + 0.5f);
        else
            h = (float)(int)(t - 0.5f);
        usprintf(buf, s, x, y, (float)r1, (float)r2, w, h, 0, 0);
    }
}

extern const char D_00478C98[];
extern const char D_00478CB0[];

void SkillColdWeapons::getRankDescription(unsigned short *buf, int level)
{
    int r0 = getRankValue(0, level);
    int r1 = getRankValue(1, level);
    int r2 = getRankValue(2, level);
    int r3 = getRankValue(3, level);
    float t;
    float y;
    if (!r2) {
        unsigned short *s = textGetString((char *)D_00478C98);
        float x = (float)r0;
        t = x + x * 0.2f;
        if (t >= 0.0f)
            y = (float)(int)(t + 0.5f);
        else
            y = (float)(int)(t - 0.5f);
        usprintf(buf, s, x, y, (float)r1, 0, 0, 0, 0, 0);
        return;
    }
    {
        unsigned short *s = textGetString((char *)D_00478CB0);
        float x = (float)r0;
        float w;
        float h;
        t = x + x * 0.2f;
        if (t >= 0.0f)
            y = (float)(int)(t + 0.5f);
        else
            y = (float)(int)(t - 0.5f);
        w = (float)r3;
        t = w + w * 0.2f;
        if (t >= 0.0f)
            h = (float)(int)(t + 0.5f);
        else
            h = (float)(int)(t - 0.5f);
        usprintf(buf, s, x, y, (float)r1, (float)r2, w, h, 0, 0);
    }
}

extern const char D_00478B28[];
extern const char D_00478B48[];

void SkillLightningWeapons::getRankDescription(unsigned short *buf, int level)
{
    int r0 = getRankValue(0, level);
    int r1 = getRankValue(1, level);
    int r2 = getRankValue(2, level);
    int r3 = getRankValue(3, level);
    float t;
    float y;
    if (!r2) {
        unsigned short *s = textGetString((char *)D_00478B28);
        float x = (float)r0;
        t = x + x * 0.2f;
        if (t >= 0.0f)
            y = (float)(int)(t + 0.5f);
        else
            y = (float)(int)(t - 0.5f);
        usprintf(buf, s, x, y, (float)r1, 0, 0, 0, 0, 0);
        return;
    }
    {
        unsigned short *s = textGetString((char *)D_00478B48);
        float x = (float)r0;
        float w;
        float h;
        t = x + x * 0.2f;
        if (t >= 0.0f)
            y = (float)(int)(t + 0.5f);
        else
            y = (float)(int)(t - 0.5f);
        w = (float)r3;
        t = w + w * 0.2f;
        if (t >= 0.0f)
            h = (float)(int)(t + 0.5f);
        else
            h = (float)(int)(t - 0.5f);
        usprintf(buf, s, x, y, (float)r1, (float)r2, w, h, 0, 0);
    }
}

extern char D_00483EE0[];
void ustrcpy(unsigned short *dst, unsigned short *src);

// The base skill has no rank text of its own: it copies a fixed string.
void Skill::getRankDescription(unsigned short *buf, int level)
{
    ustrcpy(buf, textGetString(D_00483EE0));
}

extern const char D_00477CA8[];
extern const char D_00477CC0[];

// The shield's damage, its +20% variant rounded, and the third value that chooses between the two texts.
void SkillDiseaseShield::getRankDescription(unsigned short *buf, int level)
{
    int x = getRankValue(0, level);
    int y = getRankValue(1, level);
    int z = getRankValue(2, level);
    float t;
    if (z == 1) {
        unsigned short *s = textGetString((char *)D_00477CA8);
        float fx = (float)x;
        float r1;
        t = fx + fx * 0.2f;
        r1 = (float)(int)(t >= 0.0f ? t + 0.5f : t - 0.5f);
        usprintf(buf, s, fx, r1, (float)y, (float)z, 0, 0, 0, 0);
    } else {
        unsigned short *s = textGetString((char *)D_00477CC0);
        float fx = (float)x;
        float r1;
        t = fx + fx * 0.2f;
        r1 = (float)(int)(t >= 0.0f ? t + 0.5f : t - 0.5f);
        usprintf(buf, s, fx, r1, (float)y, (float)z, 0, 0, 0, 0);
    }
}

extern const char D_00486208[];  // "cyclone"

SkillCyclone::SkillCyclone() : Skill(30, 0)
{
    name = D_00486208;
    f04 = 1;
}

extern const char D_004780E0[];
extern const char D_004780F8[];

void SkillFireStorm::getRankDescription(unsigned short *buf, int level)
{
    int x = getRankValue(0, level);
    int y = getRankValue(1, level);
    int z = getRankValue(2, level);
    float t;
    if (z == 1) {
        unsigned short *s = textGetString((char *)D_004780E0);
        float fx = (float)x;
        float r1;
        t = fx + fx * 0.2f;
        r1 = (float)(int)(t >= 0.0f ? t + 0.5f : t - 0.5f);
        usprintf(buf, s, fx, r1, (float)y, (float)z, 0, 0, 0, 0);
    } else {
        unsigned short *s = textGetString((char *)D_004780F8);
        float fx = (float)x;
        float r1;
        t = fx + fx * 0.2f;
        r1 = (float)(int)(t >= 0.0f ? t + 0.5f : t - 0.5f);
        usprintf(buf, s, fx, r1, (float)y, (float)z, 0, 0, 0, 0);
    }
}

extern const char D_004782F8[];
extern const char D_00478310[];

void SkillPoisonArrow::getRankDescription(unsigned short *buf, int level)
{
    int x = getRankValue(0, level);
    int y = getRankValue(2, level);
    int z = getRankValue(3, level);
    if (y == 1)
        usprintf(buf, textGetString((char *)D_004782F8), (float)x, (float)y, (float)z, 0, 0, 0, 0, 0);
    else
        usprintf(buf, textGetString((char *)D_00478310), (float)x, (float)y, (float)z, 0, 0, 0, 0, 0);
}

extern const char D_00478488[];

void SkillExplodeArrow::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(2, level) / 12;
    int b = getRankValue(1, level) / 12;
    int lo;
    int hi;
    getRange(0.2f, 0, level, 0, &lo, &hi);
    usprintf(buf, textGetString((char *)D_00478488), (float)lo, (float)hi, (float)a, (float)b, 0, 0, 0, 0);
}
