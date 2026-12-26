// The parts of SGI's <bastring.h> (libstdc++ 2.95.3) the engine's messages instantiate: the reference
// counted basic_string with the single-client node allocator. Engine units are built without the library
// include path, so the layout and the inline destructor are declared here.
#pragma once

typedef __SIZE_TYPE__ size_t;

extern "C" void __wrap_free(void* p);

template <class charT>
struct string_char_traits {};

template <int inst>
class __malloc_alloc_template {
public:
    static void deallocate(void* p, size_t) { __wrap_free(p); }
};

template <bool threads, int inst>
class __default_alloc_template {
public:
    union obj {
        obj* next;
        char data[1];
    };

    static obj* _S_free_list[16];

    static size_t _S_freelist_index(size_t bytes) { return (bytes + 7) / 8 - 1; }

    static void deallocate(void* p, size_t n)
    {
        if (n > 128) {
            __malloc_alloc_template<0>::deallocate(p, n);
        } else {
            obj** list = _S_free_list + _S_freelist_index(n);
            obj* q = (obj*)p;
            q->next = *list;
            *list = q;
        }
    }
};

template <class charT, class traits, class Alloc>
class basic_string {
    struct Rep {
        size_t len;
        size_t res;
        size_t ref;
        bool selfish;

        void release()
        {
            if (--ref == 0)
                delete this;
        }
        void operator delete(void* p)
        {
            Alloc::deallocate(p, sizeof(Rep) + ((Rep*)p)->res * sizeof(charT));
        }
    };

    Rep* rep() const { return reinterpret_cast<Rep*>(dat) - 1; }

public:
    ~basic_string() { rep()->release(); }

    size_t size() const { return rep()->len; }
    const charT* data() const { return dat; }

private:
    charT* dat;
};

typedef basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> > String;
typedef basic_string<unsigned short, string_char_traits<unsigned short>, __default_alloc_template<false, 0> > WString;
