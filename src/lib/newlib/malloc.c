/* main/malloc: Sony's malloc entry points for the EE's newlib (their libc/stdlib/malloc.c, calloc.c, realloc.c,
   malign.c; not public). Each takes the malloc lock around the reentrant function of newlib's mallocr.c. */

struct _reent;
extern struct _reent *_impure_ptr;

void __malloc_lock(struct _reent *);
void __malloc_unlock(struct _reent *);
void *_malloc_r(struct _reent *, unsigned int);
void _free_r(struct _reent *, void *);
void *_calloc_r(struct _reent *, unsigned int, unsigned int);
void *_realloc_r(struct _reent *, void *, unsigned int);
void *_memalign_r(struct _reent *, unsigned int, unsigned int);

void *malloc(unsigned int nbytes) {
    void *p;

    __malloc_lock(_impure_ptr);
    p = _malloc_r(_impure_ptr, nbytes);
    __malloc_unlock(_impure_ptr);
    return p;
}

void free(void *aptr) {
    __malloc_lock(_impure_ptr);
    _free_r(_impure_ptr, aptr);
    __malloc_unlock(_impure_ptr);
}

void *calloc(unsigned int n, unsigned int size) {
    void *p;

    __malloc_lock(_impure_ptr);
    p = _calloc_r(_impure_ptr, n, size);
    __malloc_unlock(_impure_ptr);
    return p;
}

void *realloc(void *ap, unsigned int nbytes) {
    void *p;

    __malloc_lock(_impure_ptr);
    p = _realloc_r(_impure_ptr, ap, nbytes);
    __malloc_unlock(_impure_ptr);
    return p;
}

void *memalign(unsigned int align, unsigned int nbytes) {
    void *p;

    __malloc_lock(_impure_ptr);
    p = _memalign_r(_impure_ptr, align, nbytes);
    __malloc_unlock(_impure_ptr);
    return p;
}
