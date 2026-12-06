// jumpGateLoad (unit main/JumpGate), on its own: its source saw memcpy with an int size. That is not the builtin
// prototype, so GCC keeps the 0x1E0-byte copy a call as retail does; with the standard `unsigned` size (resource.h,
// isolated.cpp) it expands the copy inline.
extern "C" void *memcpy(void *dst, const void *src, int n);

extern signed char jumpGateDestCount;
extern unsigned char jumpGateEntries[];

// Loads the saved destination list: a count, then 0x1E0 bytes of entries; returns the size consumed.
int jumpGateLoad(char *buf)
{
    int *p = (int *)(buf + 4);
    int v = p[-1];
    jumpGateDestCount = (signed char)v;
    memcpy(jumpGateEntries, p, 0x1E0);
    return 0x1E4;
}

// Saves the destination list: a count, then 0x1E0 bytes of entries; returns the size written.
int jumpGateSave(char *buf)
{
    *(int *)buf = jumpGateDestCount;
    memcpy(buf + 4, jumpGateEntries, 0x1E0);
    return 0x1E4;
}

// Only used for its size: saves into a scratch buffer.
int jumpGateSaveFootPrint(void)
{
    char buf[0x1000];
    return jumpGateSave(buf);
}
