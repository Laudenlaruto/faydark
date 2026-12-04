/* main/gsm_destroy: LG codec library. */

extern void __wrap_free(void *p);

void gsm_destroy(int p)
{
    if (p != 0)
        __wrap_free((void *)p);
}
