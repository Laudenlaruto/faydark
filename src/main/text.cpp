// Text table lookup (main/textRemoveText).
#include "text.h"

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
    char **slot;
    for (;;) {
        slot = &table[idx];
        if (*slot == 0) {
            unknownSpinner = (unknownSpinner + 1) & 0xF;
            memset(&unknownBuffer[unknownSpinner * 20], 0, 40);
            unsigned short *o = &unknownBuffer[unknownSpinner * 20];
            o[0] = 'N';
            o[1] = 'F';
            o[2] = ':';
            for (int i = 0; i < 16; i++)
                o[3 + i] = key[i];
            return o;
        }
        if (strcmp(key, *slot) == 0)
            break;
        idx = (idx + 1) & 0x1FFF;
    }
    return (unsigned short *)(((int)*slot + len + 2) & ~1);
}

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

// Like textGetString, but a missing key gives 0. The probe keeps the slot address in a variable (`slot`).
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
    char **slot;
    for (;;) {
        slot = &table[idx];
        if (*slot == 0)
            return 0;
        if (strcmp(key, *slot) == 0)
            break;
        idx = (idx + 1) & 0x1FFF;
    }
    return (unsigned short *)(((int)*slot + len + 2) & ~1);
}

int one_at_a_time(char *key, int len)
{
    return hashKey(key, len);
}
