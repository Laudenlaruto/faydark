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
// 45/60 aligned, size 0xec vs 0xf0: retail increments j before the compare, reloads s[j] there and resets j in a bnel delay slot
// (this makes a movn of it); found sits in a3.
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
        if (s[j] == 0 && pmlistchars[i] == 0) {
            i -= strlen(s);
            found = 1;
            break;
        }
        if (s[j] == pmlistchars[i])
            j++;
        else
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

#ifdef NONMATCHING
extern int *pmlistptrs[];
extern int pmlistptrsused;

// 28/91 aligned, size 0x154 vs 0x18c: retail keeps separate walking pointers and unrolls the scan-back differently.
// Closes the list just written to the pool of pointers, and reuses an identical earlier one when there is.
int *addpmlistptrscap()
{
    int *pool = (int *)pmlistptrs;
    pool[pmlistptrsused++] = 0;
    int used = pmlistptrsused;
    int *start = pool + used - 2;
    while (start >= pool && *start != 0)
        start--;
    start++;
    int found = 0;
    int j = 0;
    int i = 0;
    if (used > 0) {
        int *pb = pool;
        int off = 0;
        do {
            int *a = start + j;
            j++;
            int *b = (int *)((char *)pool + off);
            if (*a == 0 && *b == 0 && a != b) {
                int *p = b - 1;
                found = 1;
                while (p >= pool && *p != 0)
                    p--;
                start = p + 1;
                break;
            }
            if (*a != *pb)
                j = 0;
            i++;
            pb++;
            off += 4;
        } while (i < used);
    }
    if (found) {
        int *q = start;
        if (*q != 0) {
            do {
                used--;
                q++;
                pmlistptrsused = used;
            } while (*q != 0);
        }
        pmlistptrsused = used - 1;
    }
    return start;
}
#endif
