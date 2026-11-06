// The debug menus (unit main/debugRecall).
#ifndef DEBUGRECALL_H
#define DEBUGRECALL_H

// One line of a debug menu (16 bytes); a menu ends with a line without name.
struct Menu {
    char *name;                 // 0x00
    int color;                  // 0x04: text colour index
    char pad08[8];
};

int MC_NameToAct(char *name);
void colorLevelNames(Menu *menu);

#endif
