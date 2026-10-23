// initMiniboss / getMinibossName of the monsters that have a numbered miniboss variant.
#include "monsters.h"

extern "C" int sprintf(char *, const char *, ...);

extern const char D_0046F758[];  // "MBCyclops%d"
extern const char D_0046F8C0[];  // "MBWraith%d"
extern const char D_004776F8[];  // "MBMaleDarkElf%d"
extern const char D_00485790[];  // "MBOrc%d"
extern const char D_00472018[];  // "MBGoblin%d"
extern const char D_00472DF8[];  // "MBMummy%d"

extern char cyclopsName[] asm("buffer.1056_007D70B0");
extern char wraithName[] asm("buffer.1059");
extern char maleDarkElfName[] asm("buffer.1090");
extern char orcName[] asm("buffer.1093");
extern char goblinName[] asm("buffer.1100");
extern char mummyName[] asm("buffer.1071");

#ifdef NONMATCHING
// Blocked by the missing -mno-check-zero-division in tools/eecc.py (see docs/decompiling.md): the
// logic is right, ours adds `beqzl/break 7` after the divu.
void SeaMonster::initMiniboss() { miniboss = eRand() % 18 + 1; }
void Cyclops::initMiniboss() { miniboss = eRand() % 9 + 1; }
void Wraith::initMiniboss() { miniboss = eRand() % 20 + 1; }
void Orc::initMiniboss() { miniboss = eRand() % 18 + 1; }
void Goblin::initMiniboss() { miniboss = eRand() % 15 + 1; }
void Mummy::initMiniboss() { miniboss = eRand() % 18 + 1; }
#endif

const char *Cyclops::getMinibossName()
{
    sprintf(cyclopsName, D_0046F758, miniboss);
    return cyclopsName;
}

const char *Wraith::getMinibossName()
{
    sprintf(wraithName, D_0046F8C0, miniboss);
    return wraithName;
}

const char *MaleDarkElf::getMinibossName()
{
    sprintf(maleDarkElfName, D_004776F8, miniboss);
    return maleDarkElfName;
}

const char *Orc::getMinibossName()
{
    sprintf(orcName, D_00485790, miniboss);
    return orcName;
}

const char *Goblin::getMinibossName()
{
    sprintf(goblinName, D_00472018, miniboss);
    return goblinName;
}

const char *Mummy::getMinibossName()
{
    sprintf(mummyName, D_00472DF8, miniboss);
    return mummyName;
}
