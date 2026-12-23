// Unit main/displayQuestInfo: the stats screen (character sheet, skill tree, quest log).
#include "net.h"
#include "player.h"
#include "netlobby.h"
#include "inventory.h"
#include "font.h"

#include "animationstate.h"
#include "light.h"
#include "resource.h"
#include "texture.h"

extern "C" char *strcpy(char *, const char *);
extern "C" float powf(float, float);

extern "C" int strcmp(const char *, const char *);

struct skillStruct {            // an entry of the skill tables: the name of its description text comes first
    char name[0x20];
    char pad20[8];
    long long flags;            // 0x28: which bonus the entry gives (0x20 armour, 0x40 weight, ... 0x20000 slam damage)
};

extern const char D_00484A48[];         // "fx.lmp"
extern const char D_00468EE0[];         // "menu_lvlup.anm"
extern const char D_00468EF0[];         // "LevelUpMessage"
extern int experienceTable[];           // the experience each level starts at
int soundPlaySequence(AnimationHeader *h, GameObject *at, float volume);

extern const char D_00468C80[];         // "inventry.lmp"
extern int statsDrawDelay;              // frames to wait before the stats screen is first drawn
extern _texture *marble;
extern _texture *stage;
extern AnimationState animState_007D0440[];     // the stats screen's character animation of each player
void matIdent(Matrix34 *m);
void matRot(Matrix34 *m, int axis, short angle);
void worldSetViewMatricies(Point3 *pos, Matrix34 *cam);
void inventoryDrawPlayer(int p, int a, AnimationState *anim, int b);
void textureDrawColor(_texture *tex, int x, int y, int z, unsigned int color);

// Draws the stats screen: the character in front of the stage, over three marble panels. (Loads the inventory resources
// first when they are not there.)
void statsFrame(void)
{
    if (!lumpQuery((char *)D_00468C80)) {
        inventoryLoad();
        return;
    }
    if (statsDrawDelay > 0) {
        statsDrawDelay--;
        return;
    }
    Point3 light(-0.5f, -0.5f, 0.5f);
    lightSetSceneLights(light, 0x65, 0x6B, 0x4E, 0, 0x26, 0x28, 0x30, 0, 0x80);
    int p = statsScreen[0].f34;
    if (player[p].f0F1 != -1) {
        Point3 pos(0.0f, -108.0f, 0.0f);
        Matrix34 view;
        matIdent(&view);
        matRot(&view, 0, 0x4000);
        matRot(&view, 2, 0);
        worldSetViewMatricies(&pos, &view);
        inventoryDrawPlayer(player[p].f0F1, 1, &animState_007D0440[player[p].f0F1], 0);
        for (int i = 0; i < 3; i++)
            textureDrawColor(marble, 0, i * marble->height, 0, 0x80808080);
        textureDrawColor(stage, 0x140, 0, 0, 0x80808080);
        statsScreen[0].f34 = player[p].f0F1;
    }
}

#ifdef NONMATCHING
// Draft, 70/109 aligned, 0x1b4 vs 0x1a4: retail checks the first level with a separate `lb` of the level and keeps the
// experience table's base out of a register until the bottom of the loop (ours hoists it, one more saved register), and it
// carries the level as a byte (`lbu` + `sll/sra`) from the bottom check into the next pass. A do-while inside an `if`, or a
// `signed char` local, did not give that.
// Gives player `p` experience; for every level it brings, the player gets skill points (1 up to level 5, then 2, 3, 4 and 5
// from levels 6, 16, 26 and 36) and 3 ability points, the health and energy are restored, and the level-up sound and message
// play.
void givePlayerExperience(int p, int xp)
{
    PlayerGold *g = &player[p];
    g->f05C += xp;
    while (g->f05C >= experienceTable[g->level]) {
        int level = g->level;
        if (level < 6)
            g->skillPoints += 1;
        else if (level < 16)
            g->skillPoints += 2;
        else if (level < 26)
            g->skillPoints += 3;
        else if (level < 36)
            g->skillPoints += 4;
        else
            g->skillPoints += 5;
        g->level++;
        g->abilityPoints += 3;
        playerRecomputeAbilityModifiers();
        if (g->hp > 0.0f) {
            g->hp = g->hpv.maxHp;
            g->energy.current = g->energy.max;
        }
        if (netPlayerIsLocal(p))
            soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484A48, (char *)D_00468EE0), 0, 1.0f);
        hudSetInfoMessage(textGetString((char *)D_00468EF0), 180, p, 0);
    }
}
#endif

int playerGetSkillRank(int p, int skill);
void playerSetSkillRank(int p, int skill, int rank);

extern const char D_00484A30[];         // "%d"
extern const char D_00468F10[];         // "OLD STYLE DESC NEEDED"
extern const char D_00484A60[];         // " "
extern const char D_00484A90[];         // "+1"
extern const char D_00484A98[];         // "+%d"
extern const char D_00484AA8[];         // "+3"
extern const char D_00484AB0[];         // "+5"
extern const char D_00484AC0[];         // "%d%%"
extern const char D_00484AC8[];         // "1-%d"
extern const char D_00468F28[], D_00484AA0[], D_00468F38[], D_00484AB8[], D_00468F48[], D_00468F58[], D_00468F68[],
    D_00484AD0[], D_00468F80[];         // ArmorBonus, Pounds, HitPoints, Mana, ManaRegenRate, BindWoundStats, dualwield_rankdesc,
                                        // Dmg, slam_rankdesc
void ustrcat(unsigned short *dst, unsigned short *src);
void ustrcat(unsigned short *dst, char *src);
float playerGetSlamDamageAdd(int rank);

extern PlayerGold::SkillSlot spellTable[] asm("spellTable.1065");     // the special attacks and feats' bonuses, ended by "END"

#ifdef NONMATCHING
// Draft, 68/247 aligned, 0x33c vs 0x3e4 (ours is 0xa8 smaller): retail keeps the player's address and `p` in registers across
// the whole table walk and rebuilds the slot address inside the loop, copies the row field by field with the table rows read
// through `row + 0x20`, and ends every path through one `ld`/`or`/`sd` of the learned-feats mask. The table (retail's
// `spellTable.1065`, rows of 0x68 bytes in the player's slot layout) is declared with its asm name because it has no C++ one.
// Gives player `p` the feat `feat` (a bit of the feat flags): finds a free slot of the player's list unless `slot` names
// one, copies the feat's row of the table into it, and gives the one-off bonus of the weight (0x40), health (0x80) and energy
// (0x100) feats.
void givePlayerFeat(long long feat, int p, int slot)
{
    PlayerGold *g = &player[p];
    if (slot == -1) {
        for (int i = 0; i < 15; i++) {
            if (!(g->learnedFeats & feat) && g->skillSlots[i].skill == -1) {
                slot = i;
                break;
            }
        }
    }
    if (slot == -1)
        return;
    PlayerGold::SkillSlot *s = &player[p].skillSlots[slot];
    for (int i = 0; strcmp(spellTable[i].name, "END") != 0; i++) {
        PlayerGold::SkillSlot *row = &spellTable[i];
        if (row->feat != feat)
            continue;
        if (row->skill != 0x1D) {
            strcpy(s->name, row->name);
            s->skill = row->skill;
            s->f22 = row->f22;
            s->active = row->active;
            s->kind = row->kind;
            s->f26 = row->f26;
            s->f28 = row->f28;
            s->f2C = row->f2C;
            for (int j = 0; j < 4; j++)
                s->f30[j] = row->f30[j];
            for (int j = 0; j < 4; j++)
                s->f38[j] = row->f38[j];
            s->f40 = row->f40;
            s->feat = row->feat;
            for (int j = 0; j < 4; j++)
                s->f50[j] = row->f50[j];
            s->f60 = row->f60;
        }
        if (feat == 0x40) {
            player[p].carry.maxWeight += 15.0f;
        } else if (feat == 0x80) {
            g->hpv.maxHp += 3.0f;
            g->hp += 3.0f;
            if (g->hpv.maxHp < g->hp)
                g->hp = g->hpv.maxHp;
        } else if (feat == 0x100) {
            player[p].energy.max += 5.0f;
            player[p].energy.current += 5.0f;
            if (g->energy.max < g->energy.current)
                g->energy.current = g->energy.max;
        }
        g->learnedFeats |= feat;
        return;
    }
}
#endif

extern const char D_00468F90[];         // "NextLevel"
extern const char D_00484AD8[];         // "+15"
extern const char D_00484A70[];         // "%d-%d"
void fontPrint(int x, int y, char *text, int color);
int fontStringSize(Font *f, char *text, int arg);

// Shows what the next rank of a feat gives, in the skill-tree description box of the screen shifted by `x`: the heading, then
// the bonus of that rank (a number and the name of what it raises) from the feat's flags; `p` is the player, `feat` the feat's
// index in the player's ranks. (`next` is only read by the damage case, the "+1" text takes no number.)
int displayNextLevel(skillStruct *skill, int feat, int p, int x)
{
    char buf[0x20];
    unsigned short ubuf[0x100];
    PlayerGold *g = &player[p];
    fontPrintWrapu(x + 0x156, 0x10E, textGetString((char *)D_00468F90), 0x10A, -0x32, 0x258, 0x15);
    int rank = g->featRank[feat];
    int next = rank + 1;
    long long f = skill->flags;
    if (f & 0x20) {
        sprintf(buf, D_00484A90);
        fontPrint(x + 0x1B8, 0x10E, buf, 100000);
        fontPrintu(x + fontStringSize(smallFont, buf, 100000) + 0x1BF, 0x10E, textGetString((char *)D_00468F28), 1000000);
    } else if (f & 0x40) {
        sprintf(buf, D_00484AD8);
        fontPrint(x + 0x1B8, 0x10E, buf, 100000);
        fontPrintu(x + fontStringSize(smallFont, buf, 100000) + 0x1BF, 0x10E, textGetString((char *)D_00484AA0), 1000000);
    } else if (f & 0x80) {
        sprintf(buf, D_00484AA8);
        fontPrint(x + 0x1B8, 0x10E, buf, 100000);
        fontPrintu(x + fontStringSize(smallFont, buf, 100000) + 0x1BF, 0x10E, textGetString((char *)D_00468F38), 1000000);
    } else if (f & 0x8) {
        sprintf(buf, D_00484A70, next * 5 + 8, next * 5 + 16);
        fontPrint(x + 0x1B8, 0x10E, buf, 100000);
        fontPrintu(x + fontStringSize(smallFont, buf, 100000) + 0x1BF, 0x10E, textGetString((char *)D_00484AD0), 1000000);
    } else if (f & 0x100) {
        sprintf(buf, D_00484AB0);
        fontPrint(x + 0x1B8, 0x10E, buf, 100000);
        fontPrintu(x + fontStringSize(smallFont, buf, 100000) + 0x1BF, 0x10E, textGetString((char *)D_00484AB8), 1000000);
    } else if (f & 0x200) {
        sprintf(buf, D_00484AC0, rank * 15 + 135);
        ustrcpy(ubuf, buf);
        ustrcat(ubuf, (char *)D_00484A60);
        ustrcat(ubuf, textGetString((char *)D_00468F48));
        fontPrintu(x + 0x1B8, 0x10E, ubuf, 1000000);
    } else if (f & 0x10) {
        sprintf(buf, D_00484AC0, rank * 10 + 120);
        fontPrint(x + 0x1B8, 0x10E, buf, 100000);
    } else if (f & 0x8000) {
        sprintf(buf, D_00484AC8, (int)powf((float)(rank * 5 + 5), 1.1f) + 5);
        fontPrint(x + 0x1B8, 0x10E, buf, 100000);
        fontPrintu(x + fontStringSize(smallFont, buf, 100000) + 0x1BF, 0x10E, textGetString((char *)D_00484AD0), 1000000);
    }
    return 0;
}

#ifdef NONMATCHING
// Draft, 178/221 aligned, 0x358 vs 0x374: the branches and their texts agree. Retail loads the key into a0 in each branch and
// jumps to one shared `textGetString` + `ustrcat` block placed before the slam branch, sets a1 of `ustrcat(out, " ")` before a0
// (ours the other way round), and ends the dual-wield branch with a jump to the common epilogue.
// Writes into `out` what rank `rank` of a skill-tree entry gives, from the bonus its flags name (a number, then the
// name of what it raises; the dual-wield and slam entries are texts with the number in them).
void describeLevel(unsigned short *out, skillStruct *skill, int rank, int unused)
{
    char buf[0x200];
    char *key;
    ustrcpy(out, (char *)D_00468F10);
    long long f = skill->flags;
    if (f & 0x20) {
        sprintf(buf, D_00484A90);
        ustrcpy(out, buf);
        ustrcat(out, (char *)D_00484A60);
        key = (char *)D_00468F28;
    } else if (f & 0x40) {
        sprintf(buf, D_00484A98, rank * 15);
        ustrcpy(out, buf);
        ustrcat(out, (char *)D_00484A60);
        key = (char *)D_00484AA0;
    } else if (f & 0x80) {
        sprintf(buf, D_00484AA8);
        ustrcpy(out, buf);
        ustrcat(out, (char *)D_00484A60);
        key = (char *)D_00468F38;
    } else if (f & 0x100) {
        sprintf(buf, D_00484AB0);
        ustrcpy(out, buf);
        ustrcat(out, (char *)D_00484A60);
        key = (char *)D_00484AB8;
    } else if (f & 0x200) {
        sprintf(buf, D_00484AC0, rank * 15 + 120);
        ustrcpy(out, buf);
        ustrcat(out, (char *)D_00484A60);
        key = (char *)D_00468F48;
    } else if (f & 0x10) {
        sprintf(buf, D_00484AC0, rank * 10 + 110);
        ustrcpy(out, buf);
        key = (char *)D_00468F58;
    } else if (f & 0x40000) {
        usprintf(out, textGetString((char *)D_00468F68), (float)(rank * 2 + 60), 0, 0, 0, 0, 0, 0, 0);
        return;
    } else if (f & 0x8000) {
        sprintf(buf, D_00484AC8, (int)powf((float)(rank * 5), 1.1f) + 5);
        ustrcpy(out, buf);
        ustrcat(out, (char *)D_00484A60);
        key = (char *)D_00484AD0;
    } else if (f & 0x20000) {
        unsigned short *text = textGetString((char *)D_00468F80);
        int pct = playerGetSlamDamageAdd(rank) * 100.0f >= 0 ? (int)(playerGetSlamDamageAdd(rank) * 100.0f + 0.5f)
                                                              : (int)(playerGetSlamDamageAdd(rank) * 100.0f - 0.5f);
        usprintf(out, text, (float)pct, 0, 0, 0, 0, 0, 0, 0);
        return;
    } else {
        return;
    }
    ustrcat(out, textGetString(key));
}
#endif
extern const char D_00468FA0[], D_00468FB0[], D_00468FC0[], D_00468FD0[], D_00468FE8[], D_00469000[];
                                        // the heading and the five resistance names of the stats screen
extern "C" int sprintf(char *dst, const char *fmt, ...);

#ifdef NONMATCHING
// Draft, 90/150 aligned, same size: the loop is retail's instruction for instruction; only the set-up differs (retail loads the
// font and starts the multiply for player[] first, copies the two tables with other temporaries and forms the player's
// address after them). Moving the player's address, or naming the player's number, made it worse.
// Draws the resistances box of the stats screen of player `p`: the heading, then the five resistances of the player's
// creature as percentages.
void displayResistances(int p)
{
    char *names[6] = {(char *)D_00468FA0, (char *)D_00468FB0, (char *)D_00468FC0,
                      (char *)D_00468FD0, (char *)D_00468FE8, (char *)D_00469000};
    int pos[6][2] = {{0x111, 0x9C}, {0x27, 7}, {0x27, 0x38}, {0x27, 0x6B}, {0x27, 0x9E}, {0x27, 0xCC}};
    InventoryState *s = &statsScreen[p];
    PlayerGold *g = &player[s->f34];
    fontStart(smallFont, 6, 0x80323C3C, -1);
    fontColor(0x80323C3C, -1, 0);
    for (int i = 0; i < 6; i++) {
        int x = s->f00 + pos[i][0] + 0xED;
        int y = s->f04 + pos[i][1] + 0xBC;
        if (i != 0) {
            char buf[0x40];
            sprintf(buf, D_00484AC0, (int)(g->creature->f58[i - 1] * 100.0f + 0.5f));
            fontPrintCentered(x, y, buf, 10000);
        } else {
            fontPrintCenteredu(pos[i][0] + p * 320, pos[i][1], textGetString(names[i]), 1000000);
        }
    }
    fontEnd();
}
#endif

#ifdef NONMATCHING
// Draft, 121/144 aligned, 0x220 vs 0x240: retail has a separate `language == 3` case that zeroes the two offsets (already zero:
// written out, ours turns the whole thing into conditional moves), builds the heading's y with a branch where ours uses a
// movn, and keeps the usprintf calls in the same order.
// Prints a line of the character sheet: the label `text`, right-aligned at a column of the screen of player `which`, and
// the number `value` beside it (right-aligned, or centred when `centered` is set); `row` picks the place (-6/-5 the headings
// at the top, 1-4 the four ability rows, -2 the points line, any other the main block) and `shift` moves the label up.
void printStat(int which, unsigned short *text, int value, int row, int centered, int shift)
{
    unsigned short buf[256];
    int base = which * 320 + 0x80;
    int dx = 0;
    int dy = 0;
    if (language == 4 || language == 1) {
        dx = 0x16;
        dy = 0xB;
    }
    int labelX, valueX, y;
    if (row < -5) {
        labelX = base + dx - 10;
        valueX = base - 0x4B;
        if (row == -6)
            y = 0xB3;
        else
            y = 0x9E;
    } else if ((unsigned)(row - 1) < 4) {
        valueX = base + 0x33;
        labelX = base + 4;
        y = row * 20 + 0x13D;
    } else if (row == -2) {
        valueX = base - 0x2F;
        labelX = base - 0x2B;
        y = 0x11E;
    } else {
        valueX = base - 0x59;
        labelX = base + dy - 0x30;
        y = 0x101;
    }
    usprintf(buf, text, 0, 0, 0, 0, 0, 0, 0, 0);
    if (shift)
        y -= 0x38;
    fontPrintu(labelX - fontStringSizeu(smallFont, buf, 1000000), y, buf, 1000000);
    usprintf(buf, (char *)D_00484A30, (float)value, 0, 0, 0, 0, 0, 0, 0);
    if (!centered) {
        fontPrintu(valueX - fontStringSizeu(smallFont, buf, 1000000), y, buf, 1000000);
    } else if (which) {
        fontPrintCenteredu(labelX + valueX - 0x140, y, buf, 1000000);
    } else {
        fontPrintCenteredu(labelX + valueX, y, buf, 1000000);
    }
}
#endif

extern const char D_00468EC8[];         // "game_lvl_complet.anm"
extern const char D_00484A80[];         // "stats"
extern int gamePause;
extern int gameNoDraw;
extern char floorDrawEnable;
extern char objectDrawEnable;
void hudClearInfoMessage(void);
void P_Push(void);
void resetMenu(screenStruct *s);
void animGlobalSync(AnimationState *a);
void inventorySetAnim(int p, AnimationState *a, int flag);

// Draft, 103/139 aligned, 0x224 vs 0x22c: the structure is retail's; the pause/draw flag stores come in another order (retail
// stores gamePause and gameNoDraw first, whichever order they are written in), the reset loop walks a pointer up where ours
// walks it down with a different counter register, and retail's `xor`/`movz` for the 5 is a `xori`/`movn` here.
// Opens the stats screen of player `p` (`mode` 1 = after a level up: the level-up sound plays and the menu is reset):
// the game is paused, both stats screens are reset, the character is lit and given its idle animation, and the screen's task
// is added.
void statsInit(int mode, int p)
{
    hudClearInfoMessage();
    gamePause = 1;
    gameNoDraw = 1;
    player[p].f0F1 = p;
    objectDrawEnable = player[p].f0F2 = floorDrawEnable = 0;
    P_Push();
    if (mode == 1) {
        soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484A48, (char *)D_00468EC8), 0, 1.0f);
        resetMenu((screenStruct *)statsScreen);
        player[p].f058++;
    }
    for (int i = 0; i < 2; i++) {
        statsScreen[i].f10 = mode;
        if (mode != 1)
            statsScreen[i].f50 = 0;
        else
            statsScreen[i].f50 = 5;
        statsScreen[i].f08 = 0x140;
        statsScreen[i].f0C = 0x1C0;
        statsScreen[i].f24 = 0;
        statsScreen[i].f18 = 0;
        statsScreen[i].f3C = 0;
        statsScreen[i].f4C = 0;
        statsScreen[i].f34 = -1;
        statsScreen[i].f00 = 0;
        statsScreen[i].f04 = 0;
    }
    if (player[p].f0F1 != -1 || nmPlayers == 1) {
        Point3 dir(41.0f, 151.0f, 46.0f);
        lightPushSceneLights(dir, 0, 0, 0, 0, 0, 0, 0, 0, 0x80);
        AnimationState *a = &animState_007D0440[p];
        animInitState(a);
        inventorySetAnim(p, a, 1);
        animGlobalSync(a);
        statsScreen[0].f00 = 0;
    }
    statsDrawDelay = 2;
    engineAddTask(statsFrame, 0x32, (char *)D_00484A80, 1);
}

#ifdef NONMATCHING
// Draft, 72/103 aligned, 0x18c vs 0x19c: the scans and the slot address agree with retail (the slots are a member array so the
// 0x55F8 folds into the loads). Retail keeps a constant 1 in s1 across the calls (`slt v1,v0,s1`, `move a2,s1`) and the
// skill * 4 in a fifth saved register; ours uses `slti` and four.
// Puts the skill on the player's list of "newstyle" special attacks, in the first free slot, unless a skill of the kind that
// starts at rank 1 or a slot of that skill is already there; the skill's rank is raised to at least 1.
void givePlayerSkill(int skill, int p)
{
    PlayerGold *g = &player[p];
    if (skills[skill]->f08 == 3)
        return;
    int free = -1;
    for (int i = 0; i < 15; i++) {
        if (g->skillSlots[i].skill == -1) {
            free = i;
            break;
        }
    }
    for (int i = 0; i < 15; i++) {
        if (g->skillSlots[i].skill == skill)
            free = -1;
    }
    if (free == -1)
        return;
    PlayerGold::SkillSlot *s = &player[p].skillSlots[free];
    memset(s, 0, sizeof(PlayerGold::SkillSlot));
    strcpy(s->name, "newstyle");
    s->skill = skill;
    s->active = 1;
    s->kind = skills[skill]->f08;
    int rank = playerGetSkillRank(p, skill);
    playerSetSkillRank(p, skill, rank < 1 ? 1 : rank);
}
#endif

// Shows a quest (its name, then its text below) in the stats screen of player `p`.
void displayQuestInfo(questStruct *quest, int p)
{
    InventoryState *s = &statsScreen[p];
    fontStart(smallFont, 6, 0x80323C3C, -1);
    fontColor(0x80323C3C, -1, 0);
    fontPrintu(s->f00 + 0x18, 0x5B, textGetString(quest->name), 1000000);
    fontColor(0x802D2D2D, -1, 0);
    fontPrintWrapu(s->f00 + 0x18, 0x71, textGetString(quest->text), 0x12C, -500, 600, 0x15);
    fontEnd();
}

// Shows the description of a skill in the stats screen of player `p`, in a frame at the bottom of the screen.
void displaySkillInfo(skillStruct *skill, int p)
{
    InventoryState *s = &statsScreen[p];
    fontStart(smallFont, 6, 0x80323C3C, -1);
    fontColor(0x80323C3C, -1, 0);
    fontPrintWrapu(s->f00 + 0xC, 0xA, textGetString(skill->name), 0x10A, -500, 500, 0x15);
    fontEnd();
    rectangleDraw(s->f00 + 5, 6, s->f00 + s->f08 - 5, 0xBC, 3, 0x3C000000);
}

// Adds a quest (its name and its text) to the log of every player; stops at the first player whose log is full or already has
// a quest of that name.
void addQuestToLog(char *name, char *text)
{
    for (int p = 0; p < nmPlayers; p++) {
        PlayerGold *g = &player[p];
        if (g->f5568 >= 64)
            return;
        for (int i = 0; i < g->f5568; i++) {
            if (!strcmp(g->quests[i].name, name))
                return;
        }
        questStruct *q = &g->quests[g->f5568];
        strcpy(q->name, name);
        strcpy(q->text, text);
        g->f5568++;
    }
}

// Takes the quest called `name` out of the log of every player: its entry is blanked, then the entries after it move up.
void removeQuestFromLog(char *name)
{
    for (int p = 0; p < nmPlayers; p++) {
        PlayerGold *g = &player[p];
        int found = -1;
        for (int i = 0; i < g->f5568; i++) {
            if (!strcmp(name, g->quests[i].name)) {
                strcpy(g->quests[i].name, "NoQuests");
                strcpy(g->quests[i].text, "NoQuests");
                found = i;
            }
        }
        if (found != -1) {
            for (int i = found; i < g->f5568 - 1; i++) {
                strcpy(g->quests[i].name, g->quests[i + 1].name);
                strcpy(g->quests[i].text, g->quests[i + 1].text);
            }
            g->f5568--;
        }
    }
}

// Empties the quest log of every player.
void removeAllQuestsFromLog(void)
{
    for (int p = 0; p < nmPlayers; p++) {
        PlayerGold *g = &player[p];
        for (int i = 0; i < g->f5568; i++) {
            strcpy(g->quests[i].name, "NoQuests");
            strcpy(g->quests[i].text, "NoQuests");
        }
        g->f5568 = 0;
    }
}

#ifdef NONMATCHING
// Draft, 32/42 aligned, 0x9c vs 0xa8: retail keeps the address of the node's props as a computed pointer (`node * 0x38 + 0x20`
// added to the class's table, the loads at 8(e) and 2(e)); ours folds the 0x20 into the load offsets and the table's address.
// What learning the next rank of feat `node` of the player's class costs: rank * level + level points, and above level 5
// the level plus rank ^ 1.6.
int getFeatCost(int p, int node)
{
    SkillTree::Node::Props *e = &gSkillTree[player[p].charClass].nodes[node].props;
    int level = e->f22;
    int rank = playerGetFeatRank(p, e->featId);
    if (level < 5)
        return rank * level + level;
    return level + (int)powf((float)rank, 1.6f);
}
#endif
