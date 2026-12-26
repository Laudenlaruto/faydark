// srs/vset: a set of fixed-size keys kept in a vtree.
class vtree_t {
public:

    char pad0[0x8 - 0x0];
    int size;
};

class vset_t;

typedef int (*vset_cmp_t)(const void *, const void *);

void vtree_init(vtree_t *, int, vset_cmp_t, int);
int vtree_get_size(vtree_t *);
void *vtree_lookup(const vtree_t *, const void *);
void vtree_insert(vtree_t *, void *);
void *vtree_remove_first(vtree_t *);

extern "C" void *__wrap_malloc(unsigned int);
extern "C" void __wrap_free(void *);
extern "C" void *memcpy(void *, const void *, unsigned int);

void vset_init(vset_t *a0, vset_cmp_t a1, int a2)
{
    vtree_init((vtree_t *)a0, a2, a1, 0);
}

int vset_get_size(vset_t *a0)
{
    return vtree_get_size((vtree_t *)a0);
}

int vset_contains(vset_t *a0, const void *a1)
{
    return vtree_lookup((vtree_t *)a0, a1) != 0;
}

int vset_add(vset_t *a0, const void *a1)
{
    vtree_t *t = (vtree_t *)a0;
    int r;
    if (vtree_lookup(t, a1)) {
        r = 0;
    } else {
        void *p = __wrap_malloc(t->size + 0x10);
        r = -2;
        if (p) {
            memcpy(p, a1, t->size);
            vtree_insert(t, p);
            r = 0;
        }
    }
    return r;
}

void vset_remove_all(vset_t *a0)
{
    void *p;
    while ((p = vtree_remove_first((vtree_t *)a0)) != 0)
        __wrap_free(p);
}
