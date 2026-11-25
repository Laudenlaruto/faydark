// Unit main/displayQuestInfo: the stats screen (character sheet, skill tree, quest log).
#include "net.h"
#include "player.h"
#include "netlobby.h"
#include "inventory.h"
#include "font.h"

extern "C" char *strcpy(char *, const char *);
extern "C" float powf(float, float);

extern "C" int strcmp(const char *, const char *);

struct skillStruct {            // an entry of the skill tables: the name of its description text comes first
    char name[0x20];
};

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
