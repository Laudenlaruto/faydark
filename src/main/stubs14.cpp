// msg_save / msg_getPokeName of a few props and monsters (stand-in classes).

unsigned short *textGetString(char *key);
void ustrcpy(unsigned short *dst, unsigned short *src);

extern char D_00470580[];  // Switch poke name key
extern char D_00470590[];  // RollDoor
extern char D_00470818[];  // WeaponRack
extern char D_00485430[];  // Container
extern char D_004855D8[];  // AutoContainer

class Switch {
public:
    int msg_getPokeName(unsigned short *buf, int n);
};

int Switch::msg_getPokeName(unsigned short *buf, int n)
{
    ustrcpy(buf, textGetString(D_00470580));
    return 1;
}

class RollDoor {
public:
    int msg_getPokeName(unsigned short *buf, int n);
};

int RollDoor::msg_getPokeName(unsigned short *buf, int n)
{
    ustrcpy(buf, textGetString(D_00470590));
    return 1;
}

class WeaponRack {
public:
    int msg_getPokeName(unsigned short *buf, int n);
};

int WeaponRack::msg_getPokeName(unsigned short *buf, int n)
{
    ustrcpy(buf, textGetString(D_00470818));
    return 1;
}

class Container {
public:
    char pad000[0x68];
    int flags;                  // 0x68
    int msg_getPokeName(unsigned short *buf, int n);
};

int Container::msg_getPokeName(unsigned short *buf, int n)
{
    if (flags & 4)
        ustrcpy(buf, textGetString(D_00485430));
    return 1;
}

class AutoContainer {
public:
    char pad000[0x124];
    int flags;                  // 0x124
    int msg_getPokeName(unsigned short *buf, int n);
};

int AutoContainer::msg_getPokeName(unsigned short *buf, int n)
{
    if (flags & 4)
        ustrcpy(buf, textGetString(D_004855D8));
    return 1;
}

extern "C" int strcmp(const char *a, const char *b);
void ustrcpy(unsigned short *dst, char *src);
extern char D_00485390[];
extern char D_00485398[];
extern char levelName[];

class DoorSecret {
public:
    int msg_getPokeName(unsigned short *buf, int n);
};

int DoorSecret::msg_getPokeName(unsigned short *buf, int n)
{
    ustrcpy(buf, D_00485390);
    return strcmp(levelName + 0x51, D_00485398) == 0;
}

class Chest {
public:
    char pad000[0x4C];
    unsigned short f4C;         // 0x4C
    char pad04E[0x54 - 0x4E];
    int f54;                    // 0x54
    unsigned char b58;          // 0x58
    unsigned char b59;          // 0x59
    char pad05A[0x84 - 0x5A];
    int f84;                    // 0x84

    int msg_save(char *buf);
};

int Chest::msg_save(char *buf)
{
    char *start = buf;
    *(int *)buf = f54;
    buf += 4;
    *(short *)buf = f4C;
    buf += 2;
    *buf = b58;
    buf += 1;
    *buf = b59;
    buf += 1;
    *(int *)buf = f84;
    buf += 4;
    return buf - start;
}

class AutoChest {
public:
    char pad000[0xC8];
    int fC8;                    // 0xC8
    char pad0CC[0xD8 - 0xCC];
    int fD8;                    // 0xD8
    unsigned short fDC;         // 0xDC
    char pad0DE[0xE4 - 0xDE];
    unsigned char bE4;          // 0xE4
    unsigned char bE5;          // 0xE5

    int msg_save(char *buf);
};

int AutoChest::msg_save(char *buf)
{
    char *start = buf;
    *(int *)buf = fC8;
    buf += 4;
    *(short *)buf = fDC;
    buf += 2;
    *buf = bE4;
    buf += 1;
    *buf = bE5;
    buf += 1;
    *(int *)buf = fD8;
    buf += 4;
    return buf - start;
}

class Creature {
public:
    int msg_save(char *buf);
};

class Ant : public Creature {
public:
    char pad000[0xD0 - 4];
    int fD0;                    // 0xD0
    int msg_save(char *buf);
};

class CloudGiant : public Creature {
public:
    char pad000[0xD0 - 4];
    int fD0;                    // 0xD0
    int msg_save(char *buf);
};

class Demon : public Creature {
public:
    char pad000[0xD0 - 4];
    int fD0;                    // 0xD0
    int msg_save(char *buf);
};

int Ant::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = fD0;
    buf += 4;
    return buf - start;
}

int CloudGiant::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = fD0;
    buf += 4;
    return buf - start;
}

int Demon::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = fD0;
    buf += 4;
    return buf - start;
}
