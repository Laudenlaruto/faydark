// Text table lookup (main/textRemoveText).
#include "text.h"

#ifdef NONMATCHING
// 104/116 aligned: retail keeps ':' (like 'N' and 'F') in a callee-saved register (s7), so its frame has 8 saved
// registers and 0x250 bytes; ours loads ':' with `li` where it is stored (7 registers, 0x240).
// Looks a key up; a missing key gets a "NF:<key>" placeholder from a ring of 16 buffers.
unsigned short *textGetString(char *name)
{
    char key[0x200];
    char *d = key;
    while (*name) {
        if (*name != '"')
            *d++ = *name;
        name++;
    }
    *d = 0;
    int len = strlen(key);
    int idx = hashKey(key, len);
    for (;;) {
        if (!table[idx]) {
            unknownSpinner = (unknownSpinner + 1) & 0xF;
            memset(&unknownBuffer[unknownSpinner * 20], 0, 40);
            unsigned short *slot = &unknownBuffer[unknownSpinner * 20];
            slot[0] = 'N';
            slot[1] = 'F';
            slot[2] = ':';
            for (int i = 0; i < 16; i++)
                slot[3 + i] = key[i];
            return slot;
        }
        if (!strcmp(key, table[idx]))
            return (unsigned short *)(((int)table[idx] + len + 2) & ~1);
        idx = (idx + 1) & 0x1FFF;
    }
}
#endif

#ifdef NONMATCHING
// Same hoisting of the table address as textRemoveText.
void textAddText(void *buf)
{
    char *rec = (char *)buf;
    while (*rec) {
        int len = strlen(rec);
        int idx = hashKey(rec, len);
        while (table[idx])
            idx = (idx + 1) & 0x1FFF;
        table[idx] = rec;
        short *t = (short *)(((int)rec + len + 2) & ~1);
        while (*t)
            t++;
        rec = (char *)(t + 1);
    }
}
#endif

#ifdef NONMATCHING
// 63/74 aligned: retail uses two copies of the table address (s1 for the store, s2 for the first probe) and
// re-materialises it for the probe loop; ours keeps the %hi part in an extra callee-saved register (s3).
// Unregister a block of records ("key\0" padded to an even size, UTF-16 text, zero-terminated; ends with an empty key).
void textRemoveText(void *buf)
{
    char *rec = (char *)buf;
    while (*rec) {
        int len = strlen(rec);
        int idx = hashKey(rec, len);
        while (rec != table[idx])
            idx = (idx + 1) & 0x1FFF;
        table[idx] = 0;
        short *t = (short *)(((int)rec + len + 2) & ~1);
        while (*t)
            t++;
        rec = (char *)(t + 1);
    }
}
#endif

#ifdef NONMATCHING
// 33-37/72: structure is right; retail's probe loop is entered in the middle (`b` over the
// `idx = (idx + 1) & 0x1FFF` update, with `lui table` in the delay slot) and keeps `li -2` out of the loop.
// Plain for(;;) / while forms all lay the loop out differently. one_at_a_time is inlined here, and no
// out-of-line copy is emitted by ee-gcc for the `inline` helper, so it is not matched on its own.
unsigned short *textGetStringNoNotFound(char *name)
{
    char key[0x200];
    char *d = key;
    while (*name) {
        if (*name != '"')
            *d++ = *name;
        name++;
    }
    *d = 0;
    int len = strlen(key);
    int idx = hashKey(key, len);
    for (; table[idx]; idx = (idx + 1) & 0x1FFF) {
        if (!strcmp(key, table[idx]))
            return (unsigned short *)(((int)table[idx] + len + 2) & ~1);
    }
    return 0;
}
#endif

int one_at_a_time(char *key, int len)
{
    return hashKey(key, len);
}
