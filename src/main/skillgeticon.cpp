// The Skill getIcon overrides (main/GameObject_3): each looks up its texture in icons.lmp. Local stand-in classes keep the headers
// untouched; the lump and texture names are the retail rodata strings.
void *lumpFindResource(char *lump, char *tex);

extern char D_00463310[];
extern char D_00463320[];

#define ICON(C, A, B) \
    extern char D_##A[]; \
    extern char D_##B[]; \
    class C { public: void *getIcon(); }; \
    void *C::getIcon() { return lumpFindResource(D_##A, D_##B); }

class Skill {
public:
    void *getIcon();
};

void *Skill::getIcon()
{
    return lumpFindResource(D_00463310, D_00463320);
}

ICON(SkillShock, 004778A8, 004778B8)
ICON(SkillGroundPound, 004779C0, 004779D0)
ICON(SkillCharge, 00477A80, 00477A90)
ICON(SkillDiseaseBolt, 00477B58, 00477B68)
ICON(SkillDiseaseTrail, 00477C38, 00477C48)
ICON(SkillDiseaseShield, 00477D08, 00477D18)
ICON(SkillDarkness, 00477DB8, 00477DC8)
ICON(SkillConvertEnemy, 00477E50, 00477E60)
ICON(SkillConvertUndead, 00477F00, 00477F10)
ICON(SkillCyclone, 00477FA8, 00477FB8)
ICON(SkillHarmTouch, 00478040, 00478050)
ICON(SkillFireStorm, 00478150, 00478160)
ICON(SkillFireArrow, 00478218, 00478228)
ICON(SkillColdArrow, 004782C8, 004782D8)
ICON(SkillPoisonArrow, 00478390, 004783A0)
ICON(SkillMultiFire, 00478458, 00478468)
ICON(SkillExplodeArrow, 00478540, 00478550)
ICON(SkillFireFlares, 00478698, 004786A8)
ICON(SkillBash, 00478780, 00478790)
ICON(SkillBlessed, 004787D8, 004787E8)
