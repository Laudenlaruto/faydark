// msg_save / msg_load of objects that persist a single field. They return the number of bytes written/read.
//
// Retail increments the buffer parameter itself and subtracts a saved copy (`move v0,a1 ... subu v0,a1,v0`); GCC only
// keeps it that way when the copy `start` is a separate variable and the *parameter* is advanced.

class DoorSecret {
public:
    char pad000[0x58];
    unsigned char open;         // 0x58

    int msg_save(char *buf);
};

int DoorSecret::msg_save(char *buf)
{
    char *start = buf;
    *buf = open;
    buf += 1;
    return buf - start;
}

class FloorSwitch {
public:
    char pad000[0x50];
    unsigned char pressed;      // 0x50

    int msg_save(char *buf);
    int msg_load(char *buf);
};

int FloorSwitch::msg_save(char *buf)
{
    char *start = buf;
    *buf = pressed;
    buf += 1;
    return buf - start;
}

#ifdef NONMATCHING
// FloorSwitch/FallPlatform/Shooter::msg_load: identical except retail loads the full-width value (lb / lw / lh)
// and stores the low part, ours narrows the load (lbu / lbu / lhu).
int FloorSwitch::msg_load(char *buf)
{
    char *start = buf;
    buf += 1;
    pressed = ((signed char *)buf)[-1];
    return buf - start;
}
#endif

class FallPlatform {
public:
    char pad000[0x69];
    char state;                 // 0x69

    int msg_save(char *buf);
    int msg_load(char *buf);
};

int FallPlatform::msg_save(char *buf)
{
    char *start = buf;
    *(int *)buf = state;
    buf += 4;
    return buf - start;
}

#ifdef NONMATCHING
int FallPlatform::msg_load(char *buf)
{
    char *start = buf;
    buf += 4;
    state = ((int *)buf)[-1];
    return buf - start;
}
#endif

class Counter {
public:
    char pad000[0x4C];
    int count;                  // 0x4C

    int msg_save(char *buf);
    int msg_load(char *buf);
};

int Counter::msg_save(char *buf)
{
    char *start = buf;
    *(int *)buf = count;
    buf += 4;
    return buf - start;
}

int Counter::msg_load(char *buf)
{
    char *start = buf;
    buf += 4;
    count = ((int *)buf)[-1];
    return buf - start;
}

class Gold {
public:
    char pad000[0x80];
    int amount;                 // 0x80

    int msg_save(char *buf);
    int msg_load(char *buf);
};

int Gold::msg_save(char *buf)
{
    char *start = buf;
    *(int *)buf = amount;
    buf += 4;
    return buf - start;
}

int Gold::msg_load(char *buf)
{
    char *start = buf;
    buf += 4;
    amount = ((int *)buf)[-1];
    return buf - start;
}

class Shooter {
public:
    char pad000[0x52];
    unsigned short timer;       // 0x52

    int msg_save(char *buf);
    int msg_load(char *buf);
};

int Shooter::msg_save(char *buf)
{
    char *start = buf;
    *(short *)buf = timer;
    buf += 2;
    return buf - start;
}

#ifdef NONMATCHING
int Shooter::msg_load(char *buf)
{
    char *start = buf;
    buf += 2;
    timer = ((short *)buf)[-1];
    return buf - start;
}
#endif

class Torch {
public:
    char pad000[0x8A];
    char lit;                   // 0x8A

    int msg_save(char *buf);
};

int Torch::msg_save(char *buf)
{
    char *start = buf;
    *(int *)buf = lit;
    buf += 4;
    return buf - start;
}

class AutoProp {
public:
    char pad000[0x178];
    int state;                  // 0x178

    int msg_save(char *buf);
};

int AutoProp::msg_save(char *buf)
{
    char *start = buf;
    *(int *)buf = state;
    buf += 4;
    return buf - start;
}

class AutoContainer {
public:
    char pad000[0x13C];
    int state;                  // 0x13C

    int msg_save(char *buf);
};

int AutoContainer::msg_save(char *buf)
{
    char *start = buf;
    *(int *)buf = state;
    buf += 4;
    return buf - start;
}
