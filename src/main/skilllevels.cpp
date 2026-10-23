// Constant level requirements and energy costs of the player skills; moves into the per-skill units
// (main/SkillBlessed, main/SkillFireStorm, ...) as they are decompiled.
#include "skill.h"

float SkillShockOfFire::getEnergyCost(int level)
{
    return getBaseValue(level, 20);
}

float SkillFrostStorm::getEnergyCost(int level)
{
    return getBaseValue(level, 20);
}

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
