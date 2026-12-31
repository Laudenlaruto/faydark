// What lies on the memory card and in the RAM slot (ramSlot, 0xB29C8 bytes: one saved game).
#ifndef SAVEGAME_H
#define SAVEGAME_H

// An entry of the card's directory (Sony's libmc has the original); MCA_DirContents, sortedDir and quickLoadStamp are of it.
struct sceMcTblGetDir {         // 0x40 bytes
    unsigned long long created; // 0x00: seconds, minutes, hour, day, month (a byte each, from the second on), then the year
    unsigned long long changed; // 0x08
    int size;                   // 0x10: of the file, in bytes
    char pad14[0x20 - 0x14];    // 0x14: attributes, reserved
    char name[0x20];            // 0x20
};

struct SlotInfoHeader {         // 0x70 bytes: what a save says about itself (slotInfoHeaders)
    char level[0x64];           // 0x00: the name of its level
    unsigned int seconds;       // 0x64: played so far
    char pad68[2];
    unsigned short nmPlayers;   // 0x6A
    signed char difficulty;     // 0x6C
    char pad6D[3];
};

struct PackRec {                // a level the save holds
    char name[0x14];            // 0x00
    int size;                   // 0x14: of its data
};
struct SaveTail {               // the end of a save, at 0x1B610 of the RAM slot: which levels it holds, then their data
    PackRec rec[26];
    char data[4];
};
struct GameState {              // a script variable
    char name[0x20];
    char value[4];              // an int; as bytes, because the save holds it at any address
};

#endif
