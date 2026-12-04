/* main/gsm_create: LG codec library. */

extern void *__wrap_malloc(unsigned int size);
extern void *memset(void *p, int c, unsigned int n);

typedef struct {
    unsigned char pad[0x9A8];
    long long v9A8;
} GsmState;

void *gsm_create(void)
{
    GsmState *ptr = __wrap_malloc(0xA08);
    if (ptr == 0)
        return ptr;
    memset(ptr, 0, 0xA08);
    ptr->v9A8 = 0x28;
    return ptr;
}
