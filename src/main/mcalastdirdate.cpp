// MCA_GetLastDirDate (main/MCA_Process), apart from the headers.
int strcmp(const char *a, const char *b);

// A directory entry as the card library lists it: 0x40 bytes, with the date near the start and the name after.
struct DirEntry {
    char pad00[0xC];
    unsigned char day;
    unsigned char month;
    unsigned short year;
    char pad10[0x20 - 0x10];
    char name[0x20];
};

extern DirEntry MCA_DirContents[];
extern int lastDirCount;

// Looks up a save by name (the last entry that matches wins) and gives back the date it was written.
// Retail walks the entries from two bases (the entry and its name) instead of one.
#ifdef NONMATCHING
void MCA_GetLastDirDate(char *name, int *year, int *month, int *day)
{
    int i = 0;
    if (lastDirCount > 0) {
        do {
            DirEntry *e = &MCA_DirContents[i];
            i++;
            if (strcmp(name, e->name) == 0) {
                *year = e->year;
                *month = e->month;
                *day = e->day;
            }
        } while (i < lastDirCount);
    }
}
#endif
