// SGI's vector as in libstdc++ 2.95.3 (src/lib/libstdc++-2.95.3/stl: stl_vector.h, stl_alloc.h, stl_algobase.h,
// stl_uninitialized.h), for the instantiations the engine carries. Engine units are built without the library
// include path, so the parts they instantiate are repeated here.
#pragma once

// basicstring.h and realmattrs.h declare only the parts they need; a unit that instantiates vector code
// includes this header first, and they then use these definitions.
#define SGI_VECTOR_H

#include "sgiuninit.h"

typedef __SIZE_TYPE__ size_t;

// _S_oom_malloc and _S_refill (sgialloc_impl.h).
#ifndef SGIALLOC_INLINE             // a unit that compiles them as functions of their own defines it empty
#define SGIALLOC_INLINE inline
#endif

extern "C" void* malloc(size_t n);
extern "C" void free(void* p);

template <int inst>
class __malloc_alloc_template {
public:
    static void (*__malloc_alloc_oom_handler)();
    static SGIALLOC_INLINE void* _S_oom_malloc(size_t n);
    static void* allocate(size_t n)
    {
        void* result = malloc(n);
        if (0 == result)
            result = _S_oom_malloc(n);
        return result;
    }
    static void deallocate(void* p, size_t) { free(p); }
};

template <bool threads, int inst>
class __default_alloc_template {
public:
    union obj {
        obj* next;
        char data[1];
    };

    static obj* _S_free_list[16];

    static size_t _S_round_up(size_t bytes) { return (bytes + 7) & ~7; }
    static size_t _S_freelist_index(size_t bytes) { return (bytes + 7) / 8 - 1; }
    static char* _S_chunk_alloc(size_t size, int& nobjs);
    static void* _S_refill(size_t n);

    static void* allocate(size_t n)
    {
        obj** list;
        obj* result;

        if (n > 128)
            return __malloc_alloc_template<0>::allocate(n);
        list = _S_free_list + _S_freelist_index(n);
        result = *list;
        if (result == 0) {
            void* r = _S_refill(_S_round_up(n));
            return r;
        }
        *list = result->next;
        return result;
    }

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

typedef __default_alloc_template<false, 0> alloc;

template <class T, class Alloc>
class simple_alloc {
public:
    static T* allocate(size_t n) { return 0 == n ? 0 : (T*)Alloc::allocate(n * sizeof(T)); }
    static void deallocate(T* p, size_t n)
    {
        if (0 != n)
            Alloc::deallocate(p, n * sizeof(T));
    }
};

template <class T> class allocator {
public:
    allocator() {}
    allocator(const allocator&) {}
    ~allocator() {}
};

template <class T, class Alloc>
class _Vector_base {
public:
    _Vector_base(const Alloc&) : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
#ifdef SGI_VECTOR_COPY              // only for units that copy vectors
    _Vector_base(size_t n, const Alloc&) : _M_start(0), _M_finish(0), _M_end_of_storage(0)
    {
        _M_start = _M_allocate(n);
        _M_finish = _M_start;
        _M_end_of_storage = _M_start + n;
    }
#endif
    ~_Vector_base() { _M_deallocate(_M_start, _M_end_of_storage - _M_start); }

    T* _M_start;                // 0x00
    T* _M_finish;               // 0x04
    T* _M_end_of_storage;       // 0x08

    typedef simple_alloc<T, alloc> data_allocator;
    T* _M_allocate(size_t n) { return data_allocator::allocate(n); }
    void _M_deallocate(T* p, size_t n) { data_allocator::deallocate(p, n); }
};

template <class T, class Alloc = allocator<T> >
class vector : public _Vector_base<T, Alloc> {
public:
    typedef T* iterator;
    typedef const T* const_iterator;
    typedef size_t size_type;

    iterator begin() { return this->_M_start; }
    const_iterator begin() const { return this->_M_start; }
    iterator end() { return this->_M_finish; }
    const_iterator end() const { return this->_M_finish; }
    size_type size() const { return size_type(end() - begin()); }
    size_type capacity() const { return size_type(this->_M_end_of_storage - begin()); }

    explicit vector(const Alloc& a = Alloc()) : _Vector_base<T, Alloc>(a) {}
#ifdef SGI_VECTOR_COPY
    vector(const vector& x) : _Vector_base<T, Alloc>(x.size(), Alloc())
    {
        this->_M_finish = uninitialized_copy(x.begin(), x.end(), this->_M_start);
    }

    T& operator[](size_type n) { return *(begin() + n); }
    const T& operator[](size_type n) const { return *(begin() + n); }
#endif
    ~vector() { destroy(begin(), end()); }
    vector& operator=(const vector& other);
    void push_back(const T& x)
    {
        if (this->_M_finish != this->_M_end_of_storage) {
            construct(this->_M_finish, x);
            ++this->_M_finish;
        } else {
            _M_insert_aux(end(), x);
        }
    }
    void _M_insert_aux(iterator position, const T& x);

    iterator _M_allocate_and_copy(size_type n, const_iterator first, const_iterator last)
    {
        iterator result = this->_M_allocate(n);
        uninitialized_copy(first, last, result);
        return result;
    }
};
