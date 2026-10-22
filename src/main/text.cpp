// Text table lookup (main/textRemoveText).
#include "text.h"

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
    int idx = one_at_a_time(key, len);
    for (; table[idx]; idx = (idx + 1) & 0x1FFF) {
        if (!strcmp(key, table[idx]))
            return (unsigned short *)(((int)table[idx] + len + 2) & ~1);
    }
    return 0;
}
#endif
