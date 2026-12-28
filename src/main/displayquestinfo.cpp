// Unit main/displayQuestInfo: the stats screen (character sheet, skill tree, quest log).
#include "net.h"
#include "player.h"
#include "pad.h"
#include "inventory.h"
#include "font.h"

#include "animationstate.h"
#include "light.h"
#include "resource.h"
#include "texture.h"

extern struct pad pad[4];
extern int drawFrameNm;
void fontStart(Font *font, int a, unsigned int color, int b);
void fontPrintCentered(int x, int y, char *text, int color);
void fontEnd();
extern Font *smallFont;
unsigned short *textGetString(char *name);
void usprintf(unsigned short *dst, unsigned short *fmt, float a, float b, float c, float d, float e, float f, float g,
              float h);
void usprintf(unsigned short *dst, char *fmt, float a, float b, float c, float d, float e, float f, float g, float h);
int fontPrintWrapu(int x, int y, unsigned short *text, int w, int a, int b, int c);
void rectangleDraw(int x1, int y1, int x2, int y2, int color, unsigned int flags);
void fontPrintCenteredu(int x, int y, unsigned short *text, int color);
void fontColor(unsigned int color, int a, int b);
void textureDrawBorder(int x, int y, int w, int h, int color, unsigned int flags, char *unused, int a, int b);
void *lumpFindResource(char *lump, char *name);
extern "C" char *strcat(char *dst, const char *src);

extern "C" char *strcpy(char *, const char *);
extern "C" float powf(float, float);

extern "C" int strcmp(const char *, const char *);

struct skillStruct {            // an entry of the skill tables: the name of its description text comes first
    char name[0x20];
    char pad20[8];
    long long flags;            // 0x28: which bonus the entry gives (0x20 armour, 0x40 weight, ... 0x20000 slam damage)
    int f30;                    // 0x30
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

extern const char D_00468F90[];         // "NextLevel"
extern const char D_00484AD8[];         // "+15"
extern const char D_00484A70[];         // "%d-%d"
void fontPrint(int x, int y, char *text, int color);
int fontStringSize(Font *f, char *text, int arg);

extern const char D_00468FA0[], D_00468FB0[], D_00468FC0[], D_00468FD0[], D_00468FE8[], D_00469000[];
                                        // the heading and the five resistance names of the stats screen
extern "C" int sprintf(char *dst, const char *fmt, ...);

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

// The functions of this unit, in the original's order below.
void statsFrame(void);
void givePlayerExperience(int p, int xp);
void givePlayerFeat(long long feat, int p, int slot);
int displayNextLevel(skillStruct *skill, int feat, int p, int x);
void describeLevel(unsigned short *out, skillStruct *skill, int rank, int unused);
void displayResistances(int p);
void printStat(int which, unsigned short *text, int value, int row, int centered, int shift);
void statsInit(int mode, int p);
void displayQuestInfo(questStruct *quest, int p);
void displaySkillInfo(skillStruct *skill, int p);
void addQuestToLog(char *name, char *text);
void removeQuestFromLog(char *name);
void removeAllQuestsFromLog(void);
int getFeatCost(int p, int node);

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

// What learning the next rank of feat `node` of the player's class costs: rank * level + level points, and above level 5 the
// level plus rank ^ 1.6.
int getFeatCost(int p, int node)
{
    SkillTree *t = &gSkillTree[player[p].charClass];
    int level = t->nodes[node].props.f22;
    int rank = playerGetFeatRank(p, t->nodes[node].props.featId);
    if (level < 5)
        return rank * level + level;
    return level + (int)powf((float)rank, 1.6f);
}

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

extern int GLISTSIZE;
extern long long *glistp, *gstart;
extern _texture *lcursor, *rcursor;
extern int padAcceptButton, padBackButton;
extern int shopDisableMouse[2];
extern "C" double sin(double x);
extern "C" unsigned int strlen(const char *s);
void ustrcpy(unsigned short *dst, char *src);
int fontStringSizeu(Font *f, unsigned short *text, int arg);
void fontPrintu(int x, int y, unsigned short *text, int color);
void updateCursor(int p, int rows, int cols, int cellH, int cellW, screenStruct *s, int sound);
void msgInventoryAdjustAbility(int p, int which);
void statsRunSkillTree(int p);
void engineRemoveTask(void (*func)(void));
#ifdef NONMATCHING
// Exact, but only with an array of 200 bytes at the start of the frame that nothing uses: the owner decides.
// Runs a page of the stats screen of player `p`: 0 the character sheet, 1 the quest log, 2 and 3 the level-up screens (the
// ability points first, then the skill tree); 3 is the skill tree as a page of its own.
void runStats(int p, int mode)
{
    unsigned short unusedText[100];
    char num[0x50];
    unsigned short buf[0x50];
    char val[0x10];
    unsigned short str[0x40];
    char name[0x40];
    char other[0x40];
    screenStruct *s = (screenStruct *)&statsScreen[p];
    PlayerGold *g = &player[statsScreen[p].f34];
    if (p == 1)
        statsScreen[1].f00 = 0x140;
    else
        s->f00 = 0;
    if (mode == 2 && statsScreen[p].f4C == 2) {
        engineRemoveTask(statsFrame);
        g->f0F1 = -1;
        givePlayerExperience(statsScreen[p].f34, 0);
    } else if (mode == 2 || mode == 3) {
        if (GLISTSIZE - (glistp - gstart) < 3000)
            return;
        if (g->f0F2 == 0 && mode == 2) {
            int right;
            fontStart(smallFont, 5, 0x801E6464, -1);
            fontPrintCenteredu(s->f00 + 0xA0, 0x20, textGetString("LevelUp"), 1000000);
            fontEnd();
            fontStart(smallFont, 5, 0x801E6464, -1);
            sprintf(num, "%d   ", g->abilityPoints);
            ustrcpy(buf, num);
            if (g->skillPoints == 1)
                ustrcat(buf, textGetString("PointRemaining"));
            else
                ustrcat(buf, textGetString("PointsRemaining"));
            fontPrintCenteredu(s->f00 + 0xA0, 0xCC, buf, 1000000);
            fontEnd();
            textureDrawBorder(s->f00 + 0x12, 0x19, 0x124, 0x197, 4, 0x80616369, 0, 0, 0);
            fontStart(smallFont, 6, 0x801E6464, -1);
            fontColor(0x80323C3C, -1, 0);
            fontPrintWrapu(s->f00 + 0x1E, 0x37, textGetString("abilityAdjust"), 0x10A, -50, 0xFA, 0x11);
            right = p * 0x140 + 0x96;
            int x0 = right - fontStringSizeu(smallFont, textGetString("StatStrength"), 1000000);
            fontPrintu(x0, 239, textGetString("StatStrength"), 1000000);
            sprintf(val, "%d", g->attr[0]);
            fontPrint(p * 0x140 + 0xA0, 239, val, 100000);
            int x1 = right - fontStringSizeu(smallFont, textGetString("StatIntelligence"), 1000000);
            fontPrintu(x1, 259, textGetString("StatIntelligence"), 1000000);
            sprintf(val, "%d", g->attr[1]);
            fontPrint(p * 0x140 + 0xA0, 259, val, 100000);
            int x2 = right - fontStringSizeu(smallFont, textGetString("StatDexterity"), 1000000);
            fontPrintu(x2, 279, textGetString("StatDexterity"), 1000000);
            sprintf(val, "%d", g->attr[2]);
            fontPrint(p * 0x140 + 0xA0, 279, val, 100000);
            int x3 = right - fontStringSizeu(smallFont, textGetString("StatStamina"), 1000000);
            fontPrintu(x3, 299, textGetString("StatStamina"), 1000000);
            sprintf(val, "%d", g->attr[3]);
            fontPrint(p * 0x140 + 0xA0, 299, val, 100000);
            fontEnd();
            fontStart(smallFont, 5, 0x801E6464, -1);
            unsigned short *text;
            if (s->f18 == 0)
                text = textGetString("selectStatStrengthDesc");
            else if (s->f18 == 1)
                text = textGetString("selectStatIntelDesc");
            else if (s->f18 == 2)
                text = textGetString("selectStatDexterityDesc");
            else
                text = textGetString("selectStatStaminaDesc");
            fontPrintWrapu(s->f00 + 0x1E, 0x14B, text, 0x10A, -50, 0x258, 0x11);
            fontEnd();
            updateCursor(statsScreen[p].f34, 0, 4, 0, 0x14, s, 1);
            _texture *lc = lcursor;
            textureDrawColor(lc, s->f00 - rcursor->width - (int)(sin((double)p * 1.5 + (double)((float)drawFrameNm * 0.1f)) * 10.0) + 0xE6, s->f24 - (rcursor->height >> 1) + 0xFD, 6, 0x80808080);
            rectangleDraw(s->f00 + 0x12, s->f24 + 0xF3, s->f00 + 0x135, s->f24 + 0x109, 5, 0x40366876);
            if (pad[statsScreen[p].f34].repeat & padAcceptButton) {
                if (statsScreen[p].f14 == 0) {
                    soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "game_lvl_select.anm"), 0, 1.0f);
                    int who = statsScreen[p].f34;
                    if (s->f18 == 0)
                        msgInventoryAdjustAbility(who, 0);
                    else if (s->f18 == 1)
                        msgInventoryAdjustAbility(who, 1);
                    else if (s->f18 == 2)
                        msgInventoryAdjustAbility(who, 2);
                    else if (s->f18 == 3)
                        msgInventoryAdjustAbility(who, 3);
                }
            }
        } else {
            statsRunSkillTree(p);
            if (mode == 2 && !shopDisableMouse[p] && (pad[statsScreen[p].f34].pressed & padBackButton)) {
                s->f4C = 2;
                g->f0F2 = 0;
            }
            return;
        }
    } else if (mode == 1) {
        int extra = 0;
        int who = statsScreen[p].f34;
        screenStruct *q = (screenStruct *)&statsScreen[who];
        updateCursor(who, 0, player[0].f5568, 0, 0x28, q, 1);
        textureDrawColor((_texture *)lumpFindResource("inventry.lmp", "parchment.tex"), p * 0x140 - 4, 0x68, 5, 0x80808080);
        for (int i = 0; i < player[0].f5568; i++) {
            questStruct *quest = &player[0].quests[i];
            fontStart(smallFont, 6, 0x80323C3C, -1);
            fontColor(0x80323C3C, -1, 0);
            int y = q->f24;
            y = 0x6A - y;
            y += extra;
            y += i * 0x16;
            fontPrintWrapu(p * 0x140 + 0x18, y, textGetString(quest->name), 0x127, 0x52, 0x1A2, 0x15);
            fontColor(0x802D2D2D, -1, 0);
            y = q->f24;
            y = 0x80 - y;
            y += extra;
            y += i * 0x16;
            extra += fontPrintWrapu(p * 0x140 + 0x18, y, textGetString(quest->text), 0x127, 0x52, 0x1A2, 0x15);
            fontEnd();
        }
        if (player[0].f5568 == 0) {
            fontStart(smallFont, 6, 0x80323C3C, -1);
            fontPrintCenteredu(p * 0x140 + 0xA0, 0xE0, textGetString("NoQuests"), 1000000);
            fontEnd();
        }
    }
    if (mode == 0) {
        fontStart(smallFont, 5, 0x80323C3C, -1);
        sprintf(name, "%s", g->name);
        while (fontStringSize(smallFont, name, 100000) >= 0xDD && strlen(name) >= 11)
            name[strlen(name) - 1] = 0;
        if (strlen(name) != strlen(g->name))
            strcpy(name + strlen(name), "...");
        fontPrintCentered(p * 0x140 + 0xA0, 0x6B, name, 10000);
        if (g->charClass == 2)
            usprintf(str, textGetString("StatShortDescription"), (float)g->f058, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        else
            usprintf(str, textGetString("StatLevelDescription"), (float)g->f058, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        ustrcat(str, " ");
        if ((unsigned)g->texIndex < 2) {
            ustrcat(str, textGetString("BarbarianWarrior"));
        } else if (g->charClass == 2) {
            ustrcat(str, textGetString("DarkElfShadowKnight"));
        } else if (g->charClass == 1) {
            ustrcat(str, textGetString("HighElfCleric"));
        } else if (g->charClass == 3) {
            ustrcat(str, textGetString("WoodElfBard"));
        } else if (g->charClass == 4) {
            ustrcat(str, textGetString("EruditeWizard"));
        } else {
            ustrcat(str, textGetString("WoodElfBard"));
        }
        fontPrintCenteredu(p * 0x140 + 0xA0, 0x81, str, 1000000);
        printStat(p, textGetString("StatExperience"), g->f05C, -7, 1, 0);
        printStat(p, textGetString("StatNextLevel"), experienceTable[(int)g->f058], -6, 1, 0);
        int indent = 0;
        if (language == 4)
            indent = 0x28;
        else if (language == 1)
            indent = 0x22;
        else if (language == 3)
            indent = 0;
        usprintf(str, textGetString("StatHealth"), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        fontPrintu(p * 0x140 + indent - fontStringSizeu(smallFont, str, 1000000) + 0x51, 0xD0, str, 1000000);
        usprintf(str, "%d/%d", (float)(int)g->hp, (float)(int)g->hpv.maxHp, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        fontPrintCenteredu(p * 0x140 + indent + 0x93, 0xD0, str, 1000000);
        usprintf(str, textGetString("StatEnergy"), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        fontPrintu(p * 0x140 + indent - fontStringSizeu(smallFont, str, 1000000) + 0x51, 0xE5, str, 1000000);
        usprintf(str, "%d/%d", (float)(int)g->energy.current, (float)(int)g->energy.max, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        fontPrintCenteredu(p * 0x140 + indent + 0x93, 0xE5, str, 1000000);
        printStat(p, textGetString("StatArmor"), g->creature->statE, -3, 1, 0);
        ((Player *)g->creature)->playerRecomputeDamage(g->weaponSets[(int)g->weaponSet], 1);
        printStat(p, textGetString("StatBaseAttack"), g->attack, -2, 1, 0);
        usprintf(str, textGetString("StatDamage"), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        fontPrintu(p * 0x140 - fontStringSizeu(smallFont, str, 1000000) + 0x55, 0x132, str, 1000000);
        sprintf(name, "%d-%d", g->damageMin, g->damageMax);
        if (!g->weaponSets[2] || g->weaponSet == 1)
            fontPrintCentered(p * 0x140 + 0xA3, 0x132, name, 10000);
        if (g->weaponSets[2] && g->weaponSet == 0) {
            ((Player *)g->creature)->playerRecomputeDamage(g->weaponSets[2], 1);
            sprintf(other, "/%d-%d", g->damageMin, g->damageMax);
            strcat(name, other);
            fontPrintCentered(p * 0x140 + 0xA3, 0x132, name, 10000);
        }
        int levelUp = 0;
        if (mode == 2)
            levelUp = 1;
        printStat(p, textGetString("StatStrength"), g->attr[0], 1, 0, levelUp);
        printStat(p, textGetString("StatIntelligence"), g->attr[1], 2, 0, levelUp);
        printStat(p, textGetString("StatDexterity"), g->attr[2], 3, 0, levelUp);
        printStat(p, textGetString("StatStamina"), g->attr[3], 4, 0, levelUp);
        fontEnd();
        if (!levelUp)
            displayResistances(p);
        if (language == 4 || language == 1)
            textureDrawColor((_texture *)lumpFindResource("inventry.lmp", "statsfull_german.tex"), p * 0x140 + 4, 0x63, 4, 0x80808080);
        else
            textureDrawColor((_texture *)lumpFindResource("inventry.lmp", "statsfull.tex"), p * 0x140 + 4, 0x63, 4, 0x80808080);
    }
    playerRecomputeAbilityModifiers();
}
#endif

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

// Gives player `p` the feat `feat` (a bit of the feat flags): finds a free slot of the player's list unless `slot` names one,
// copies the feat's row of the table into it, and gives the one-off bonus of the weight (0x40), health (0x80) and energy
// (0x100) feats.
void givePlayerFeat(long long feat, int p, int slot)
{
    PlayerGold *g = &player[p];
    int free = -1;
    if (slot == -1) {
        for (int i = 0; i < 15; i++) {
            if (!(g->learnedFeats & feat) && g->skillSlots[i].skill == -1) {
                free = i;
                break;
            }
        }
    } else {
        free = slot;
    }
    if (free == -1)
        return;
    PlayerGold::SkillSlot *s = &player[p].skillSlots[free];
    for (int i = 0; strcmp(spellTable[i].name, "END"); i++) {
        if (feat == spellTable[i].feat) {
            if (spellTable[i].skill != 0x1D) {
                strcpy(s->name, spellTable[i].name);
                s->skill = spellTable[i].skill;
                s->f22 = spellTable[i].f22;
                s->active = spellTable[i].active;
                s->kind = spellTable[i].kind;
                s->f26 = spellTable[i].f26;
                s->f28 = spellTable[i].f28;
                s->f2C = spellTable[i].f2C;
                for (int j = 0; j < 4; j++)
                    s->f30[j] = spellTable[i].f30[j];
                for (int j = 0; j < 4; j++)
                    s->f38[j] = spellTable[i].f38[j];
                s->f40 = spellTable[i].f40;
                s->feat = spellTable[i].feat;
                for (int j = 0; j < 4; j++)
                    s->f50[j] = spellTable[i].f50[j];
                s->f60 = spellTable[i].f60;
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
                if (g->energy.current > g->energy.max)
                    g->energy.current = g->energy.max;
            }
            g->learnedFeats |= feat;
            return;
        }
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

// Writes into `out` what rank `rank` of a skill-tree entry gives, from the bonus its flags name (a number, then the name of
// what it raises; the dual-wield and slam entries are texts with the number in them).
void describeLevel(unsigned short *out, skillStruct *skill, int rank, int unused)
{
    char buf[0x200];
    ustrcpy(out, (char *)D_00468F10);
    long long f = skill->flags;
    if (f & 0x20) {
        sprintf(buf, D_00484A90);
        ustrcpy(out, buf);
        ustrcat(out, (char *)D_00484A60);
        ustrcat(out, textGetString((char *)D_00468F28));
    } else if (f & 0x40) {
        sprintf(buf, D_00484A98, rank * 15);
        ustrcpy(out, buf);
        ustrcat(out, (char *)D_00484A60);
        ustrcat(out, textGetString((char *)D_00484AA0));
    } else if (f & 0x80) {
        sprintf(buf, D_00484AA8);
        ustrcpy(out, buf);
        ustrcat(out, (char *)D_00484A60);
        ustrcat(out, textGetString((char *)D_00468F38));
    } else if (f & 0x100) {
        sprintf(buf, D_00484AB0);
        ustrcpy(out, buf);
        ustrcat(out, (char *)D_00484A60);
        ustrcat(out, textGetString((char *)D_00484AB8));
    } else if (f & 0x200) {
        sprintf(buf, D_00484AC0, rank * 15 + 120);
        ustrcpy(out, buf);
        ustrcat(out, (char *)D_00484A60);
        ustrcat(out, textGetString((char *)D_00468F48));
    } else if (f & 0x10) {
        sprintf(buf, D_00484AC0, rank * 10 + 110);
        ustrcpy(out, buf);
        ustrcat(out, textGetString((char *)D_00468F58));
    } else if (f & 0x40000) {
        usprintf(out, textGetString((char *)D_00468F68), (float)(rank * 2 + 60), 0, 0, 0, 0, 0, 0, 0);
    } else if (f & 0x8000) {
        sprintf(buf, D_00484AC8, (int)powf((float)(rank * 5), 1.1f) + 5);
        ustrcpy(out, buf);
        ustrcat(out, (char *)D_00484A60);
        ustrcat(out, textGetString((char *)D_00484AD0));
    } else if (f & 0x20000) {
        unsigned short *text = textGetString((char *)D_00468F80);
        usprintf(out, text, (float)(playerGetSlamDamageAdd(rank) * 100.0f >= 0 ? (int)(playerGetSlamDamageAdd(rank) * 100.0f + 0.5f) : (int)(playerGetSlamDamageAdd(rank) * 100.0f - 0.5f)), 0, 0, 0, 0, 0, 0, 0);
    }
}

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

// Draws the resistances box of the stats screen of player `p`: the heading, then the five resistances of the player's
// creature as percentages.
void displayResistances(int p)
{
    char *names[6] = {(char *)D_00468FA0, (char *)D_00468FB0, (char *)D_00468FC0,
                      (char *)D_00468FD0, (char *)D_00468FE8, (char *)D_00469000};
    int pos[6][2] = {{0x111, 0x9C}, {0x27, 7}, {0x27, 0x38}, {0x27, 0x6B}, {0x27, 0x9E}, {0x27, 0xCC}};
    InventoryState *s = &statsScreen[p];
    PlayerGold *g = &player[statsScreen[p].f34];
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

extern "C" int sprintf(char *, const char *, ...);
void textureDrawSuperColor(_texture *t, int x, int y, int a, unsigned int color, int x1, int y1, int x2, int y2, char flipU,
                           char flipV);
#ifdef NONMATCHING
struct SkillPlace {             // a skill or feat on the page of its class's tree
    char isSkill;               // 0x00: a skill (1) or a feat (0)
    char level;                 // 0x01: the level it asks for at rank 0
    long long id;               // 0x08: the skill's number or the feat's bit
    int needKind;               // 0x10: whether the entry it needs is a skill
    long long needId;           // 0x18: the entry it needs; -1 none, 0 a weapon skill
    int x, y;                   // 0x20: its place; x -1 ends the table
};
class DescribedSkill {          // Skill, with the names of its virtuals up to the fourth
public:
    const char *name;
    char pad04[0x60 - 4];
    virtual void vfn0();        // the vptr is at 0x60
    virtual void vfn1();
    virtual void vfn2();
    virtual void getRankDescription(unsigned short *buf, int rank);
};
struct Places18 {
    SkillPlace e[18];
};
struct Places15 {
    SkillPlace e[15];
};
struct TreeNames {
    char *name[5];
};
extern const char D_00469058[], D_00469328[], D_00469580[], D_004697D8[], D_00469A30[];     // the tables of the five classes
extern const char D_00469D08[];         // the names of the trees' pictures, by class
extern struct pad zeroPad asm("zeroPad_007D04E0");
extern struct pad netLocalPad[4];
extern int gameControlPaused;
extern int infoButton;
extern char shopPromptOK[2];
float isin(int a);
void fontScissor(int x1, int y1, int x2, int y2);
void multiHudAddHelpMessage(int p, unsigned short *title, unsigned short *body, int side);
void drawNewestQuickSpellMenu(int who, int p, int a, char isSkill, long id);
void statsDrawSkillTreeBranch(int who, int x, int y, int left, int scroll, int isSkill, long id);
int gameButtonToIcon(int button);
void textureSmoothBorder(int x, int y, int w, int h, int a, unsigned int color, int b, int c, int d);
void playerRecomputeWeight(int p);
void msgInventoryAdjustSkill(int p, char type, long long id);
// Draft, about 1190 of 1389: retail works out &t->nodes[i] a second time for describeLevel, ours keeps the first; with it s4..s7 are
// dealt out differently (nothing else is left).
// Runs the skill tree page of player `p`'s stats screen: the ranks and the pipes of the class's entries, the info box of the entry
// under the cursor (its description, what the present and the next rank give), the quick spell menu on the info button, and the
// accept button, which learns the next rank when the entry it needs is known, a point is left and the level is high enough.
void statsRunSkillTree(int p)
{
    int who = statsScreen[p].f34;
    InventoryState *s = &inventory[p];
    int cur = -1;
    PlayerGold *g = &player[who];
    struct pad *pd;
    if (gameControlPaused)
        pd = &zeroPad;
    else
        pd = &netLocalPad[who];
    int mx = (int)s->f44;
    int my = (int)s->f48 + s->f28;
    Places18 wizard = *(Places18 *)D_00469058;
    Places15 warrior = *(Places15 *)D_00469328;
    Places15 shadowKnight = *(Places15 *)D_00469580;
    Places15 cleric = *(Places15 *)D_004697D8;
    Places15 ranger = *(Places15 *)D_00469A30;
    TreeNames names = *(TreeNames *)D_00469D08;
    _texture *tree = (_texture *)lumpFindResource("inventry.lmp", names.name[g->charClass]);
    if (!tree)
        return;
    SkillPlace *table;
    if (g->charClass == 0)
        table = warrior.e;
    else if (g->charClass == 4)
        table = wizard.e;
    else if (g->charClass == 2)
        table = shadowKnight.e;
    else if (g->charClass == 1)
        table = cleric.e;
    else
        table = ranger.e;
    char num[0x50];
    unsigned short buf[0x50];
    unsigned short title[0x80];
    unsigned short desc[0x200];
    unsigned short now[0x200];
    unsigned short then[0x200];
    unsigned short line[0x200];
    char key[0x100];
    fontStart(smallFont, 5, 0x801E6464, -1);
    sprintf(num, "%d   ", g->skillPoints);
    ustrcpy(buf, num);
    fontPrintCenteredu(s->f00 + 0x35, 0x6A, buf, 1000000);
    if (g->skillPoints == 1)
        ustrcpy(buf, textGetString("PointRemaining"));
    else
        ustrcpy(buf, textGetString("PointsRemaining"));
    fontPrintu(s->f00 + 0x46, 0x6A, buf, 1000000);
    fontEnd();
    int learned = 0;
    textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "skillpointheader.tex"), s->f00, 0x62, 5, 0x80808080, s->f00, 0x63, s->f00 + 0x140, 0x200, 0, 0);
    for (int i = 0; table[i].x != -1; i++) {
        SkillPlace *e = &table[i];
        if (e->id) {
            int rank;
            if (!e->isSkill) {
                rank = playerGetFeatRank(who, e->id);
                sprintf(num, "%d   ", rank);
            } else {
                rank = playerGetSkillRank(who, e->id);
                sprintf(num, "%d   ", rank);
            }
            fontStart(smallFont, 5, 0x801E6464, -1);
            if (rank == 0)
                fontColor(0x400F3232, -1, 0);
            fontScissor(s->f00, 0x97, s->f00 + 0x140, 0x1DE);
            fontPrintCentered(s->f00 + e->x + 0x45, e->y - s->f28 + 0x8C, num, 10000);
            fontEnd();
            if (!e->isSkill) {
                if (playerGetFeatRank(who, e->id) > 0)
                    statsDrawSkillTreeBranch(who, e->x, e->y, s->f00, s->f28, 0, e->id);
            } else {
                if (playerGetSkillRank(who, e->id) > 0)
                    statsDrawSkillTreeBranch(who, e->x, e->y, s->f00, s->f28, 1, e->id);
            }
            if (mx >= e->x + s->f00 && mx <= e->x + s->f00 + 0x32 && my >= e->y + 0x9E && my <= e->y + 0xD0) {
                cur = i;
                _texture *corona = (_texture *)lumpFindResource("inventry.lmp", "spelliconcorona.tex");
                int alpha = (int)(isin(drawFrameNm << 10) * 16.0f + 128.0f);
                textureDrawSuperColor(corona, s->f00 + e->x - 0x12, e->y - s->f28 + 0x8C, 5, (alpha << 24) | 0x808080, s->f00, 0x96, s->f00 + 0x140, 0x200, 0, 0);
                if (!e->isSkill) {
                    if (playerGetFeatRank(who, e->id) > 0 && e->id == 0x20000)
                        learned = 1;
                } else {
                    if (playerGetSkillRank(who, e->id) > 0 && skills[(int)e->id]->f08 != 3)
                        learned = 1;
                }
                if (pd->pressed & infoButton) {
                    if (learned) {
                        s->f30 ^= 1;
                        if (netPlayerIsLocal(who))
                            soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "menu_shop_book.anm"), 0, 1.0f);
                    } else {
                        soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "game_butn_cantdo.anm"), 0, 1.0f);
                        multiHudAddHelpMessage(who, textGetString("NoSpellSelected"), textGetString("NoSpellSelectedDesc"), p);
                    }
                }
                if (s->f30)
                    drawNewestQuickSpellMenu(who, p, s->f30, e->isSkill, e->id);
            }
        }
    }
    if ((pd->pressed & infoButton) && !learned) {
        soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "game_butn_cantdo.anm"), 0, 1.0f);
        multiHudAddHelpMessage(who, textGetString("NoSpellSelected"), textGetString("NoSpellSelectedDesc"), p);
    }
    int total = 0;
    int found = 0;
    int i;
    for (i = 0; strcmp(gSkillTree[g->charClass].nodes[i].name, "END"); i++)
        total++;
    if (cur != -1) {
        int rank;
        if (!table[cur].isSkill) {
            SkillTree *t = &gSkillTree[g->charClass];
            for (i = 0; strcmp(t->nodes[i].name, "END"); i++) {
                if (t->nodes[i].props.featId & table[cur].id) {
                    found = i;
                    break;
                }
            }
            ustrcpy(title, textGetString(t->nodes[i].name));
            sprintf(key, "%sDesc", t->nodes[i].name);
            ustrcpy(desc, textGetString(key));
            rank = playerGetFeatRank(who, table[cur].id);
            getFeatCost(who, found);
            describeLevel(now, (skillStruct *)&t->nodes[i], rank, statsScreen[p].f34);
            describeLevel(then, (skillStruct *)&t->nodes[i], rank + 1, statsScreen[p].f34);
        } else {
            long long id = table[cur].id;
            DescribedSkill *sk = (DescribedSkill *)skills[(int)id];
            rank = playerGetSkillRank(who, id);
            sprintf(key, "%s_name", sk->name);
            ustrcpy(title, textGetString(key));
            sprintf(key, "%s_desc", sk->name);
            ustrcpy(desc, textGetString(key));
            sk->getRankDescription(now, rank);
            sk->getRankDescription(then, rank + 1);
        }
        if (s->f30 == 0 && s->f50 == 5) {
            shopDisableMouse[p] = pad[who].buttons & 2;
            if (shopDisableMouse[p])
                shopPromptOK[p] = 0;
        }
        int x = s->f00 + 0x12;
        int y;
        if (s->f30 == 0 && (s->f48 > 260.0f || (pad[who].buttons & 2)))
            y = 0x99;
        else
            y = 0x114;
        fontStart(smallFont, 6, 0x801E6464, -1);
        ustrcpy(line, textGetString("FeatName"));
        fontPrintu(x, y, line, 1000000);
        fontColor(0x7E424E43, -1, 0);
        if (language == 0)
            fontPrintu(x + 0x3F, y, title, 1000000);
        else
            fontPrintu(x + 0x4E, y, title, 1000000);
        int y2 = y + 0x11;
        if (cur != -1) {
            fontColor(0x801E6464, -1, 0);
            fontPrintu(x, y2, textGetString("FeatRequiredLevel"), 1000000);
            sprintf(key, "%d", table[cur].level + rank);
            if (player[who].f058 >= table[cur].level + rank)
                fontColor(0x7E424E43, -1, 0);
            else
                fontColor(0x80031978, -1, 0);
            fontPrint(x + 0x77, y2, key, 100000);
            y2 += 0x11;
        }
        fontColor(0x801E6464, -1, 0);
        fontPrintu(x, y2, textGetString("FeatDescription"), 1000000);
        fontColor(0x7E424E43, -1, 0);
        if (s->f30 == 0 && (pad[who].buttons & 2)) {
            y2 += 0x11;
            y2 += fontPrintWrapu(x + 0xB, y2, desc, 0x112, -100, 0x258, 0x11);
        } else {
            usprintf(line, textGetString("FeatDescriptionHow"), (float)gameButtonToIcon(2), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            fontPrintu(x + 0x58, y2, line, 1000000);
            y2 += 0x11;
        }
        if (s->f30 == 0 && (pad[who].buttons & 2)) {
            if (rank) {
                fontColor(0x801E6464, -1, 0);
                fontPrintu(x, y2, textGetString("CurrentLevel"), 1000000);
                y2 += 0x11;
                fontColor(0x7E424E43, -1, 0);
                y2 += fontPrintWrapu(x + 0xB, y2, now, 0x112, -100, 0x258, 0x11);
            }
        }
        if (rank + 1 <= 20) {
            fontColor(0x801E6464, -1, 0);
            fontPrintu(x, y2, textGetString("NextLevel"), 1000000);
            y2 += 0x11;
            fontColor(0x7E424E43, -1, 0);
            y2 += fontPrintWrapu(x + 0xB, y2, then, 0x112, -100, 0x258, 0x11);
        }
        fontEnd();
        textureSmoothBorder(x - 0xA, y - 4, 0x131, y2 - y + 0x14, 6, 0x78000000, 0, 0, 0);
        if (!shopDisableMouse[p] && (pad[statsScreen[p].f34].pressed & padAcceptButton)) {
            int ok = 0;
            if (table[cur].needId == -1) {
                ok = 1;
            } else if (table[cur].needId == 0) {
                if (playerGetSkillRank(who, 60) > 0 || playerGetSkillRank(who, 61) > 0)
                    ok = 1;
            } else if (table[cur].needKind == 0) {
                if (table[cur].id == 0x40 && player[who].charClass == 2) {
                    if (playerGetFeatRank(who, 16) > 0 || playerGetSkillRank(who, 59) > 0)
                        ok = 1;
                } else if (table[cur].id == 0x40 && player[who].charClass == 3) {
                    if (playerGetSkillRank(who, 48) > 0 || playerGetSkillRank(who, 61) > 0)
                        ok = 1;
                } else {
                    if (playerGetFeatRank(who, table[cur].needId) > 0)
                        ok = 1;
                }
            } else if (table[cur].needKind == 1) {
                if (table[cur].id == 57) {
                    if (playerGetSkillRank(who, 58) > 0 || playerGetSkillRank(who, 1) > 0)
                        ok = 1;
                } else if (table[cur].id == 40) {
                    if (playerGetSkillRank(who, 9) > 0 || playerGetSkillRank(who, 11) > 0)
                        ok = 1;
                } else if (table[cur].id == 42) {
                    if (playerGetSkillRank(who, 49) > 0 || playerGetSkillRank(who, 40) > 0)
                        ok = 1;
                } else if (table[cur].id == 55 && player[who].charClass == 1) {
                    if (playerGetSkillRank(who, 16) > 0 || playerGetFeatRank(who, 64) > 0)
                        ok = 1;
                } else if (table[cur].id == 19) {
                    if (playerGetSkillRank(who, 60) > 0 || playerGetSkillRank(who, 48) > 0)
                        ok = 1;
                } else if (table[cur].id == 36) {
                    if (playerGetSkillRank(who, 59) > 0 || playerGetFeatRank(who, 16) > 0)
                        ok = 1;
                } else {
                    ok = playerGetSkillRank(who, table[cur].needId) > 0;
                }
            }
            if (ok && total && rank < 20 && player[who].f058 >= table[cur].level + rank) {
                int id = table[cur].id;
                if (!table[cur].isSkill) {
                    if (g->skillPoints > 0) {
                        int q = statsScreen[p].f34;
                        msgInventoryAdjustSkill(q, 0, table[cur].id);
                        if (netPlayerIsLocal(q))
                            soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "game_lvl_select.anm"), 0, 1.0f);
                    }
                } else {
                    if (g->skillPoints > 0) {
                        if (netPlayerIsLocal(who))
                            soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "game_lvl_select.anm"), 0, 1.0f);
                        msgInventoryAdjustSkill(who, 1, id);
                    }
                }
                playerRecomputeAbilityModifiers();
                playerRecomputeWeight(statsScreen[p].f34);
            }
        }
    }
    textureDrawSuperColor(tree, s->f00, 0x9E - s->f28, 3, 0x80808080, s->f00, 0x63, s->f00 + 0x140, 0x200, 0, 0);
}
#endif

// Draws one entry of the skill tree's page: the frame around its place (at the top, in the middle or, for the last ones of a
// class, at the bottom) and the pipe that joins it to the entry it opens, which depends on the class and on the skill or feat
// `id`.
void statsDrawSkillTreeBranch(int who, int x, int y, int left, int scroll, int isSkill, long id)
{
    char name[100];
    if (y < 30)
        sprintf(name, "spellholdtop.tex");
    else
        sprintf(name, "spellholdmid.tex");
    if (isSkill)
        playerGetSkillRank(who, id);
    else
        playerGetFeatRank(who, id);
    left -= 5;
    if (player[who].charClass == 0) {
        if (isSkill) {
            if (id == 38 || id == 35 || id == 51 || id == 9)
                sprintf(name, "spellholdbot.tex");
            switch (id) {
            case 60:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipebarblunt.tex"), left + 44, 245 - scroll, 5, 0x60FFFFFF, left + 44, 0x63, left + 364, 0x200, 0, 0);
                break;
            case 61:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipebarslashing.tex"), left + 154, 245 - scroll, 5, 0x60FFFFFF, left + 154, 0x63, left + 474, 0x200, 0, 0);
                break;
            case 2:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipebarslam.tex"), left + 262, 341 - scroll, 5, 0x60FFFFFF, left + 262, 0x63, left + 582, 0x200, 0, 0);
                break;
            case 49:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipebarendurance.tex"), left + 154, 429 - scroll, 5, 0x60FFFFFF, left + 154, 0x63, left + 474, 0x200, 0, 0);
                break;
            case 53:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipebarcriticalhit.tex"), left + 203, 429 - scroll, 5, 0x60FFFFFF, left + 203, 0x63, left + 523, 0x200, 0, 0);
                break;
            case 41:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipebarslam.tex"), left + 262, 614 - scroll, 5, 0x60FFFFFF, left + 262, 0x63, left + 582, 0x200, 0, 0);
                break;
            }
        } else {
            if (id == 0x40000)
                sprintf(name, "spellholdbot.tex");
            switch (id) {
            case 0x20000:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipebarslam.tex"), left + 44, 341 - scroll, 5, 0x60FFFFFF, left + 44, 0x63, left + 364, 0x200, 0, 0);
                break;
            case 0x10:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipebarslam.tex"), left + 154, 341 - scroll, 5, 0x60FFFFFF, left + 154, 0x63, left + 474, 0x200, 0, 0);
                break;
            case 0x40:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipebarshieldbash.tex"), left + 44, 429 - scroll, 5, 0x60FFFFFF, left + 44, 0x63, left + 364, 0x200, 0, 0);
                break;
            }
        }
    } else if (player[who].charClass == 1) {
        if (isSkill) {
            if (id == 31 || id == 39 || id == 22)
                sprintf(name, "spellholdbot.tex");
            switch (id) {
            case 60:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipeclrblunt.tex"), left + 44, 242 - scroll, 5, 0x60FFFFFF, left + 44, 0x63, left + 364, 0x200, 0, 0);
                break;
            case 16:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipeclrholybolt.tex"), left + 44, 338 - scroll, 5, 0x60FFFFFF, left + 44, 0x63, left + 364, 0x200, 0, 0);
                break;
            case 34:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipeclrshieldbash.tex"), left + 44, 435 - scroll, 5, 0x60FFFFFF, left + 44, 0x63, left + 364, 0x200, 0, 0);
                break;
            case 55:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipebarslam.tex"), left + 154, 435 - scroll, 5, 0x60FFFFFF, left + 154, 0x63, left + 474, 0x200, 0, 0);
                break;
            case 54:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipebarslam.tex"), left + 262, 435 - scroll, 5, 0x60FFFFFF, left + 262, 0x63, left + 582, 0x200, 0, 0);
                break;
            case 10:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipebarslam.tex"), left + 154, 523 - scroll, 5, 0x60FFFFFF, left + 154, 0x63, left + 474, 0x200, 0, 0);
                break;
            case 15:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipebarslam.tex"), left + 262, 523 - scroll, 5, 0x60FFFFFF, left + 262, 0x63, left + 582, 0x200, 0, 0);
                break;
            case 20:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipeclrblindinglight.tex"), left + 44, 611 - scroll, 5, 0x60FFFFFF, left + 44, 0x63, left + 364, 0x200, 0, 0);
                break;
            case 21:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipeclrdismissundead.tex"), left + 262, 611 - scroll, 5, 0x60FFFFFF, left + 262, 0x63, left + 582, 0x200, 0, 0);
                break;
            }
        } else {
            switch (id) {
            case 0x40:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipeclrendurance.tex"), left + 154, 338 - scroll, 5, 0x60FFFFFF, left + 154, 0x63, left + 474, 0x200, 0, 0);
                break;
            }
        }
    } else if (player[who].charClass == 3) {
        if (isSkill) {
            if (id == 50 || id == 45 || id == 47 || id == 32)
                sprintf(name, "spellholdbot.tex");
            switch (id) {
            case 60:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "piperngblunt.tex"), left + 44, 244 - scroll, 5, 0x60FFFFFF, left + 44, 0x63, left + 364, 0x200, 0, 0);
                break;
            case 48:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "piperngarchery.tex"), left + 44, 244 - scroll, 5, 0x60FFFFFF, left + 44, 0x63, left + 364, 0x200, 0, 0);
                break;
            case 61:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "piperngslashing.tex"), left + 262, 244 - scroll, 5, 0x60FFFFFF, left + 262, 0x63, left + 582, 0x200, 0, 0);
                break;
            case 33:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "piperngregenration.tex"), left + 44, 341 - scroll, 5, 0x60FFFFFF, left + 44, 0x63, left + 364, 0x200, 0, 0);
                break;
            case 32:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipeclrshieldbash.tex"), left + 262, 525 - scroll, 5, 0x60FFFFFF, left + 262, 0x63, left + 582, 0x200, 0, 0);
                break;
            case 46:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "piperngmultishot.tex"), left + 101, 341 - scroll, 5, 0x60FFFFFF, left + 101, 0x63, left + 421, 0x200, 0, 0);
                break;
            case 44:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipeclrshieldbash.tex"), left + 101, 438 - scroll, 5, 0x60FFFFFF, left + 101, 0x63, left + 421, 0x200, 0, 0);
                break;
            case 43:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipeclrshieldbash.tex"), left + 205, 438 - scroll, 5, 0x60FFFFFF, left + 205, 0x63, left + 525, 0x200, 0, 0);
                break;
            case 19:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipeclrshieldbash.tex"), left + 44, 525 - scroll, 5, 0x60FFFFFF, left + 44, 0x63, left + 364, 0x200, 0, 0);
                break;
            }
        } else {
            switch (id) {
            case 0x40:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "piperngregenration.tex"), left + 262, 341 - scroll, 5, 0x60FFFFFF, left + 262, 0x63, left + 582, 0x200, 0, 0);
                break;
            case 0x40000:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipeclrshieldbash.tex"), left + 262, 525 - scroll, 5, 0x60FFFFFF, left + 262, 0x63, left + 582, 0x200, 0, 0);
                break;
            }
        }
    } else if (player[who].charClass == 2) {
        if (isSkill) {
            if (id == 42)
                sprintf(name, "spellholdbot.tex");
            switch (id) {
            case 60:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipeshkblunt.tex"), left + 44, 244 - scroll, 5, 0x60FFFFFF, left + 44, 0x63, left + 364, 0x200, 0, 0);
                break;
            case 61:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipeshkslashing.tex"), left + 154, 244 - scroll, 5, 0x60FFFFFF, left + 154, 0x63, left + 474, 0x200, 0, 0);
                break;
            case 4:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipeclrdismissundead.tex"), left + 44, 342 - scroll, 5, 0x60FFFFFF, left + 44, 0x63, left + 364, 0x200, 0, 0);
                break;
            case 59:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipeshklifetap.tex"), left + 154, 342 - scroll, 5, 0x60FFFFFF, left + 154, 0x63, left + 474, 0x200, 0, 0);
                break;
            case 6:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipebarslam.tex"), left + 44, 439 - scroll, 5, 0x60FFFFFF, left + 44, 0x63, left + 364, 0x200, 0, 0);
                break;
            case 36:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipebarslam.tex"), left + 154, 439 - scroll, 5, 0x60FFFFFF, left + 154, 0x63, left + 474, 0x200, 0, 0);
                break;
            case 5:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipeclrdismissundead.tex"), left + 44, 527 - scroll, 5, 0x60FFFFFF, left + 44, 0x63, left + 364, 0x200, 0, 0);
                break;
            case 9:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipeshkriposte.tex"), left + 154, 527 - scroll, 5, 0x60FFFFFF, left + 154, 0x63, left + 474, 0x200, 0, 0);
                break;
            case 11:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipeshkraiseskeleton.tex"), left + 203, 527 - scroll, 5, 0x60FFFFFF, left + 203, 0x63, left + 523, 0x200, 0, 0);
                break;
            case 49:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipeshkshieldbash.tex"), left + 44, 624 - scroll, 5, 0x60FFFFFF, left + 44, 0x63, left + 364, 0x200, 0, 0);
                break;
            case 40:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipeshkconvertundead.tex"), left + 95, 624 - scroll, 5, 0x60FFFFFF, left + 95, 0x63, left + 415, 0x200, 0, 0);
                break;
            }
        } else {
            switch (id) {
            case 0x40:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipebarslam.tex"), left + 262, 439 - scroll, 5, 0x60FFFFFF, left + 262, 0x63, left + 582, 0x200, 0, 0);
                break;
            case 0x10:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipeshkbindwound.tex"), left + 154, 342 - scroll, 5, 0x60FFFFFF, left + 154, 0x63, left + 474, 0x200, 0, 0);
                break;
            }
        }
    } else if (player[who].charClass == 4) {
        if (isSkill) {
            if (id == 56 || id == 13 || id == 18 || id == 52 || id == 16)
                sprintf(name, "spellholdbot.tex");
            switch (id) {
            case 60:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipewizblunt.tex"), left + 44, 242 - scroll, 5, 0x60FFFFFF, left + 44, 0x63, left + 364, 0x200, 0, 0);
                break;
            case 23:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipebarslam.tex"), left + 44, 338 - scroll, 5, 0x60FFFFFF, left + 44, 0x63, left + 364, 0x200, 0, 0);
                break;
            case 37:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipebarslam.tex"), left + 262, 338 - scroll, 5, 0x60FFFFFF, left + 262, 0x63, left + 582, 0x200, 0, 0);
                break;
            case 58:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipewizfroststorm.tex"), left + 44, 426 - scroll, 5, 0x60FFFFFF, left + 44, 0x63, left + 364, 0x200, 0, 0);
                break;
            case 1:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipewizlightningbeam.tex"), left + 154, 426 - scroll, 5, 0x60FFFFFF, left + 154, 0x63, left + 474, 0x200, 0, 0);
                break;
            case 14:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "piperngregenration.tex"), left + 44, 607 - scroll, 5, 0x60FFFFFF, left + 44, 0x63, left + 364, 0x200, 0, 0);
                break;
            case 57:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipewizshockoffire.tex"), left + 104, 607 - scroll, 5, 0x60FFFFFF, left + 104, 0x63, left + 424, 0x200, 0, 0);
                break;
            case 12:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "piperngregenration.tex"), left + 262, 607 - scroll, 5, 0x60FFFFFF, left + 262, 0x63, left + 582, 0x200, 0, 0);
                break;
            case 8:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipewizfireflare.tex"), left + 104, 704 - scroll, 5, 0x60FFFFFF, left + 104, 0x63, left + 424, 0x200, 0, 0);
                break;
            case 7:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipewizfireflare.tex"), left + 203, 704 - scroll, 5, 0x60FFFFFF, left + 203, 0x63, left + 523, 0x200, 0, 0);
                break;
            }
        } else {
            switch (id) {
            case 0x200:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipebarslam.tex"), left + 154, 338 - scroll, 5, 0x60FFFFFF, left + 154, 0x63, left + 474, 0x200, 0, 0);
                break;
            case 0x40:
                textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", "pipebarslam.tex"), left + 152, 426 - scroll, 5, 0x60FFFFFF, left + 152, 0x63, left + 472, 0x200, 0, 0);
                break;
            }
        }
    }
    left += 5;
    textureDrawSuperColor((_texture *)lumpFindResource("inventry.lmp", name), left + x - 9, y - scroll + 0x89, 4, 0x60FFFFFF, left, 0x63, left + 0x140, 0x200, 0, 0);
}
