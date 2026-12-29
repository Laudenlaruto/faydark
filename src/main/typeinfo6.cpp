// type_info functions of the three skills that stand right behind Skill in retail (stand-in declarations only). They expand their base's as those of
// typeinfo4.cpp do, but were compiled without the second common subexpression pass (config/cflags.txt): the address of Skill's type_info
// is not kept in a register.
class type_info {
public:
    const char *name;
    virtual ~type_info();
};
class Skill {
public:
    virtual void key();
};
class SkillBlunt : public Skill {
public:
    virtual void key();
};
class SkillSlashing : public Skill {
public:
    virtual void key();
};
class SkillResistPoison : public Skill {
public:
    virtual void key();
};
void Skill::key() {}
void SkillBlunt::key() {}
void SkillSlashing::key() {}
void SkillResistPoison::key() {}
