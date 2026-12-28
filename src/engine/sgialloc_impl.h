// The out-of-line members of SGI's allocators (stl_alloc.h). Retail expands them inside some of the vector
// instantiations, so the units holding those define them.
#pragma once

#include "sgivector.h"

class ostream {
public:
    ostream& operator<<(const char* s);
    ostream& operator<<(ostream& (*manipulator)(ostream&)) { return (*manipulator)(*this); }

private:
    char _M_state[0x40];        // the size of libio's ostream
};

extern ostream cerr;
ostream& endl(ostream& os);
extern "C" void exit(int status);

template <int inst>
SGIALLOC_INLINE void* __malloc_alloc_template<inst>::_S_oom_malloc(size_t n)
{
    void (*handler)();
    void* result;

    for (;;) {
        handler = __malloc_alloc_oom_handler;
        if (0 == handler) {
            cerr << "out of memory" << endl;
            exit(1);
        }
        (*handler)();
        result = malloc(n);
        if (result)
            return result;
    }
}

template <bool threads, int inst>
SGIALLOC_INLINE void* __default_alloc_template<threads, inst>::_S_refill(size_t n)
{
    int nobjs = 20;
    char* chunk = _S_chunk_alloc(n, nobjs);
    obj** list;
    obj* result;
    obj* current;
    obj* next;
    int i;

    if (1 == nobjs)
        return chunk;
    list = _S_free_list + _S_freelist_index(n);
    result = (obj*)chunk;
    *list = next = (obj*)(chunk + n);
    for (i = 1; ; i++) {
        current = next;
        next = (obj*)((char*)next + n);
        if (nobjs - 1 == i) {
            current->next = 0;
            break;
        } else {
            current->next = next;
        }
    }
    return result;
}
