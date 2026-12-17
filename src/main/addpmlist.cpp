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

#ifdef NONMATCHING
// 41/60 aligned, size 0xe4 vs 0xf0: retail reloads *p for the compare and resets j in a bnel delay slot (no movn); found sits in a3.
extern char pmlistchars[];
extern int pmlistcharsused;
extern "C" char *strcpy(char *d, const char *s);
extern "C" unsigned strlen(const char *s);

// Returns s in the pool of monster-list strings, appending it when it is not there yet.
char *addpmlist(char *s)
{
    int found = 0;
    int i = 0;
    int j = 0;
    while (i < pmlistcharsused) {
        char c = s[j];
        if (c == 0 && pmlistchars[i] == 0) {
            i -= strlen(s);
            found = 1;
            break;
        }
        j++;
        if (c != pmlistchars[i])
            j = 0;
        i++;
    }
    if (found)
        return pmlistchars + i;
    strcpy(pmlistchars + pmlistcharsused, s);
    int at = pmlistcharsused;
    pmlistcharsused = pmlistcharsused + strlen(s) + 1;
    return pmlistchars + at;
}
#endif
