// Unit main/addpmlist.
extern "C" int strcasecmp(const char *a, const char *b);

extern const char D_00475BE0[];     // "scorpion"
extern const char D_00475AC8[];     // "firebeetle"
extern const char D_00485DB8[];     // "bbeetle"
extern const char D_00485DC0[];     // "ant"
extern const char D_00485D78[];     // "lbeetle"

// Whether a monster of this name spawns with a variable radius: the scorpion, the beetles and the ant.
int getVariableradius(const char *name)
{
    int variable = 0;
    if (!strcasecmp(name, D_00475BE0) || !strcasecmp(name, D_00475AC8) || !strcasecmp(name, D_00485DB8)
        || !strcasecmp(name, D_00485DC0) || !strcasecmp(name, D_00485D78))
        variable = 1;
    return variable;
}
