// Lump (.lmp archive) header helpers. Matches the retail SLUS_205.65 build.

struct LumpEntry {
    char *name;   // offset of the name on disk; turned into a pointer by lumpInitNames
    int offset;   // member data, relative to the lump
    int size;
};

struct LumpHeader {
    unsigned short count;
    unsigned short pad;
    LumpEntry entries[1];
};

void lumpInitNames(void *lump)
{
    LumpHeader *h = (LumpHeader *)lump;
    int i;
    LumpEntry *e = h->entries;
    for (i = 0; i < h->count; i++)
        e[i].name += (int)lump;
}
