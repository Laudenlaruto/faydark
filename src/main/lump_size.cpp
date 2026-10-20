// Matches the retail SLUS_205.65 build.

struct LumpEntry {
    char *name;
    int offset;
    int size;
};

struct LumpHeader {
    unsigned short count;
    unsigned short pad;
    LumpEntry entries[1];
};

// Size of the header + name table: the last name's offset plus slack.
int lumpHeaderSize(void *lump)
{
    LumpHeader *h = (LumpHeader *)lump;
    LumpEntry *last = &h->entries[h->count - 1];
    return (int)last->name + 0x80;
}
