// main/playerSelectionStart: the character selection screen (the rest of the unit is in stubs2.cpp and friends).
#include "gameobject.h"

extern int needEnforce;
extern int nmPlayers;
extern signed char playerSelectInfo[];   // 0x29 bytes per player: name[0x20], class, a, b, d, c, e[4]
void playerInit(int index, int cls, char *name, signed char a, signed char b, signed char c, signed char d, char *e);

extern int selectMode;
extern int curPlayer;
extern int src;
extern int dst;
extern float delta;
extern const char D_00485F58[];     // "name"
extern "C" int strcmp(const char *, const char *);

struct SelectTarget {
    char *name;
    char pad[0x27C - 4];
};
extern SelectTarget targets[];

// Whether the NPC is shown in the character selection: it also sets or clears the NPC's 0x200000 flag.
int playerSelectionNPCVisible(NPC *npc)
{
    if ((unsigned)(selectMode - 7) < 2)
        return 1;
    int i = 0;
    char *name = npc->findTagString((char *)D_00485F58, 0);
    while (i < 10 && strcmp(targets[i].name, name) != 0)
        i++;
    npc->flags64 &= ~0x200000LL;
    if (i == 8 && playerSelectInfo[curPlayer * 0x29 + 0x20] < 8)
        npc->flags64 |= 0x200000;
    if (delta != 0.0f && src == 7 && dst == 8 && i == 9)
        npc->flags64 |= 0x200000;
    if (i == 10)
        return 1;
    return (unsigned)(i - playerSelectInfo[curPlayer * 0x29 + 0x20] + 1) < 3;
}

#ifdef NONMATCHING
// 20/67 aligned, 0xc0 vs retail 0x10c: retail keeps the byte offsets of playerSelectInfo (i*41 + 0x20/0x21/0x25) in separate
// registers (s0, s1, s3, s4), builds the -1 with `xor` + `movz` and saves s0-s6; struct and flat-char forms both give the lean loop.
// Re-applies the selection to every player once, after the lobby changed it.
void playerSelectionEnforce()
{
    if (needEnforce) {
        for (int i = 0; i < nmPlayers; i++) {
            signed char *s = playerSelectInfo + i * 0x29;
            signed char *t = (signed char *)targets + s[0x20] * 0x27C + 0x10;
            playerInit(i, t[0], (char *)s, t[9] != t[2] ? s[0x21] : -1, s[0x22], s[0x24], s[0x23], (char *)s + 0x25);
        }
        needEnforce = 0;
    }
}
#endif
