// The start-up code of the unit that begins with the table of the skills.
#define SKILL_CTORS
#include "skill.h"

extern SkillWizardBeam skillWizardBeam;
extern SkillDodge skillDodge;
extern SkillResistPoison skillResistPoison;
extern SkillDiseaseBolt skillDiseaseBolt;
extern SkillDiseaseShield skillDiseaseShield;
extern SkillDiseaseTrail skillDiseaseTrail;
extern SkillFireStorm skillFireStorm;
extern SkillFireFlares skillFireFlares;
extern SkillRiposte skillRiposte;
extern SkillBlessed skillBlessed;
extern SkillSummonSkeleton skillSummonSkeleton;
extern SkillLightningWeapons skillLightningWeapons;
extern SkillFireWeapons skillFireWeapons;
extern SkillColdWeapons skillColdWeapons;
extern SkillUndeadShield skillUndeadShield;
extern SkillHolyStrike skillHolyStrike;
extern SkillHammerOfWrath skillHammerOfWrath;
extern SkillConeOfFire skillConeOfFire;
extern SkillRegeneration skillRegeneration;
extern SkillBlindingLight skillBlindingLight;
extern SkillRepulseUndead skillRepulseUndead;
extern SkillDismissUndead skillDismissUndead;
extern SkillShockOfFrost skillShockOfFrost;
extern SkillPoisonRain skillPoisonRain;
extern SkillDiseaseWeapons skillDiseaseWeapons;
extern SkillPoisonWeapons skillPoisonWeapons;
extern SkillHateBeam skillHateBeam;
extern SkillBallOfHate skillBallOfHate;
extern SkillDiseaseEffect skillDiseaseEffect;
extern SkillHateEffect skillHateEffect;
extern SkillClericRoot skillClericRoot;
extern SkillEntangle skillEntangle;
extern SkillRangerCriticalHit skillRangerCriticalHit;
extern SkillShieldBash skillShieldBash;
extern SkillCharge skillCharge;
extern SkillDarkness skillDarkness;
extern SkillShock skillShock;
extern SkillGroundPound skillGroundPound;
extern SkillConvertEnemy skillConvertEnemy;
extern SkillConvertUndead skillConvertUndead;
extern SkillCyclone skillCyclone;
extern SkillHarmTouch skillHarmTouch;
extern SkillFireArrow skillFireArrow;
extern SkillColdArrow skillColdArrow;
extern SkillPoisonArrow skillPoisonArrow;
extern SkillMultiFire skillMultiFire;
extern SkillExplodeArrow skillExplodeArrow;
extern SkillArchery skillArchery;
extern SkillBash skillBash;
extern SkillMinorHealing skillMinorHealing;
extern SkillAncestralCall skillAncestralCall;
extern SkillRoot skillRoot;
extern SkillCriticalHit skillCriticalHit;
extern SkillHolyShield skillHolyShield;
extern SkillHealing skillHealing;
extern SkillConeOfFrost skillConeOfFrost;
extern SkillShockOfFire skillShockOfFire;
extern SkillFrostStorm skillFrostStorm;
extern SkillLifeTap skillLifeTap;
extern SkillBlunt skillBlunt;
extern SkillSlashing skillSlashing;

Skill *skills[] = {
    0,
    &skillWizardBeam,
    &skillDodge,
    &skillResistPoison,
    &skillDiseaseBolt,
    &skillDiseaseShield,
    &skillDiseaseTrail,
    &skillFireStorm,
    &skillFireFlares,
    &skillRiposte,
    &skillBlessed,
    &skillSummonSkeleton,
    &skillLightningWeapons,
    &skillFireWeapons,
    &skillColdWeapons,
    &skillUndeadShield,
    &skillHolyStrike,
    &skillHammerOfWrath,
    &skillConeOfFire,
    &skillRegeneration,
    &skillBlindingLight,
    &skillRepulseUndead,
    &skillDismissUndead,
    &skillShockOfFrost,
    &skillPoisonRain,
    &skillDiseaseWeapons,
    &skillPoisonWeapons,
    &skillHateBeam,
    &skillBallOfHate,
    &skillDiseaseEffect,
    &skillHateEffect,
    &skillClericRoot,
    &skillEntangle,
    &skillRangerCriticalHit,
    &skillShieldBash,
    &skillCharge,
    &skillDarkness,
    &skillShock,
    &skillGroundPound,
    &skillConvertEnemy,
    &skillConvertUndead,
    &skillCyclone,
    &skillHarmTouch,
    &skillFireArrow,
    &skillColdArrow,
    &skillPoisonArrow,
    &skillMultiFire,
    &skillExplodeArrow,
    &skillArchery,
    &skillBash,
    &skillMinorHealing,
    &skillAncestralCall,
    &skillRoot,
    &skillCriticalHit,
    &skillHolyShield,
    &skillHealing,
    &skillConeOfFrost,
    &skillShockOfFire,
    &skillFrostStorm,
    &skillLifeTap,
    &skillBlunt,
    &skillSlashing,
    0,
};

inline SkillResistPoison::SkillResistPoison() : Skill(30, 3)
{
    name = "resistpoison";
    flags = 0;
}

inline SkillDiseaseWeapons::SkillDiseaseWeapons() : Skill(30)
{
    name = "diseaseweapons";
    flags = 0;
    kind = 0;
}

inline SkillPoisonWeapons::SkillPoisonWeapons() : Skill(30)
{
    name = "poisonweapons";
    flags = 0;
    kind = 0;
}

inline SkillHateBeam::SkillHateBeam() : Skill(30)
{
    name = "hatebeam";
    flags = 0;
    kind = 1;
}

inline SkillBallOfHate::SkillBallOfHate() : Skill(30)
{
    name = "hatebeam";
    flags = 0;
    kind = 1;
}

inline SkillDiseaseEffect::SkillDiseaseEffect() : Skill(30)
{
    name = "diseaseeffect";
    flags = 0;
    kind = 1;
}

inline SkillHateEffect::SkillHateEffect() : Skill(30)
{
    name = "hateeffect";
    flags = 0;
    kind = 1;
}

inline SkillBlunt::SkillBlunt() : Skill(30, 3)
{
    name = "Blunt";
    flags = 0;
}

inline SkillSlashing::SkillSlashing() : Skill(30, 3)
{
    name = "Slashing";
    flags = 0;
}

SkillWizardBeam skillWizardBeam;
SkillDodge skillDodge;
SkillResistPoison skillResistPoison;
SkillDiseaseBolt skillDiseaseBolt;
SkillDiseaseShield skillDiseaseShield;
SkillDiseaseTrail skillDiseaseTrail;
SkillFireStorm skillFireStorm;
SkillFireFlares skillFireFlares;
SkillRiposte skillRiposte;
SkillBlessed skillBlessed;
SkillSummonSkeleton skillSummonSkeleton;
SkillLightningWeapons skillLightningWeapons;
SkillFireWeapons skillFireWeapons;
SkillColdWeapons skillColdWeapons;
SkillUndeadShield skillUndeadShield;
SkillHolyStrike skillHolyStrike;
SkillHammerOfWrath skillHammerOfWrath;
SkillConeOfFire skillConeOfFire;
SkillRegeneration skillRegeneration;
SkillBlindingLight skillBlindingLight;
SkillRepulseUndead skillRepulseUndead;
SkillDismissUndead skillDismissUndead;
SkillShockOfFrost skillShockOfFrost;
SkillPoisonRain skillPoisonRain;
SkillDiseaseWeapons skillDiseaseWeapons;
SkillPoisonWeapons skillPoisonWeapons;
SkillHateBeam skillHateBeam;
SkillBallOfHate skillBallOfHate;
SkillDiseaseEffect skillDiseaseEffect;
SkillHateEffect skillHateEffect;
SkillClericRoot skillClericRoot;
SkillEntangle skillEntangle;
SkillRangerCriticalHit skillRangerCriticalHit;
SkillShieldBash skillShieldBash;
SkillCharge skillCharge;
SkillDarkness skillDarkness;
SkillShock skillShock;
SkillGroundPound skillGroundPound;
SkillConvertEnemy skillConvertEnemy;
SkillConvertUndead skillConvertUndead;
SkillCyclone skillCyclone;
SkillHarmTouch skillHarmTouch;
SkillFireArrow skillFireArrow;
SkillColdArrow skillColdArrow;
SkillPoisonArrow skillPoisonArrow;
SkillMultiFire skillMultiFire;
SkillExplodeArrow skillExplodeArrow;
SkillArchery skillArchery;
SkillBash skillBash;
SkillMinorHealing skillMinorHealing;
SkillAncestralCall skillAncestralCall;
SkillRoot skillRoot;
SkillCriticalHit skillCriticalHit;
SkillHolyShield skillHolyShield;
SkillHealing skillHealing;
SkillConeOfFrost skillConeOfFrost;
SkillShockOfFire skillShockOfFire;
SkillFrostStorm skillFrostStorm;
SkillLifeTap skillLifeTap;
SkillBlunt skillBlunt;
SkillSlashing skillSlashing;
