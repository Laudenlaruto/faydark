// msg_save / msg_getPokeName of a few props and monsters (stand-in classes).

unsigned short *textGetString(char *key);
void ustrcpy(unsigned short *dst, unsigned short *src);


class Switch {
public:
    int msg_getPokeName(unsigned short *buf, int n);
};

int Switch::msg_getPokeName(unsigned short *buf, int n)
{
    ustrcpy(buf, textGetString("FlipSwitch"));
    return 1;
}

class RollDoor {
public:
    int msg_getPokeName(unsigned short *buf, int n);
};

int RollDoor::msg_getPokeName(unsigned short *buf, int n)
{
    ustrcpy(buf, textGetString("OpenDoor"));
    return 1;
}

class WeaponRack {
public:
    int msg_getPokeName(unsigned short *buf, int n);
};

int WeaponRack::msg_getPokeName(unsigned short *buf, int n)
{
    ustrcpy(buf, textGetString("SearchWeaponRack"));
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
        ustrcpy(buf, textGetString("Ignite"));
    return 1;
}

extern "C" int strcmp(const char *a, const char *b);
void ustrcpy(unsigned short *dst, char *src);
extern char levelName[];

class DoorSecret {
public:
    int msg_getPokeName(unsigned short *buf, int n);
};

int DoorSecret::msg_getPokeName(unsigned short *buf, int n)
{
    ustrcpy(buf, " ");
    return strcmp(levelName + 0x51, "cellar1") == 0;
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

int Ant::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = fD0;
    buf += 4;
    return buf - start;
}
