// Unit main/displayQuestInfo: the stats screen (character sheet, skill tree, quest log).
#include "net.h"
#include "player.h"

extern "C" char *strcpy(char *, const char *);
extern "C" float powf(float, float);

extern "C" int strcmp(const char *, const char *);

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
        PlayerGold::Quest *q = &g->quests[g->f5568];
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
