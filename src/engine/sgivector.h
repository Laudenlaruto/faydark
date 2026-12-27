// SGI's vector as in libstdc++ 2.95.3 (src/lib/libstdc++-2.95.3/stl: stl_vector.h, stl_alloc.h, stl_algobase.h,
// stl_uninitialized.h), for the instantiations the engine carries. Engine units are built without the library
// include path, so the parts they instantiate are repeated here.
#pragma once

typedef __SIZE_TYPE__ size_t;

extern "C" void* __wrap_malloc(size_t n);
extern "C" void __wrap_free(void* p);
extern "C" void* memmove(void* dst, const void* src, size_t n);

inline void* operator new(size_t, void* p) throw() { return p; }

template <int inst>
class __malloc_alloc_template {
public:
    static void* _S_oom_malloc(size_t n);
    static void* allocate(size_t n)
    {
        void* result = __wrap_malloc(n);
        if (0 == result)
            result = _S_oom_malloc(n);
        return result;
    }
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

    static size_t _S_round_up(size_t bytes) { return (bytes + 7) & ~7; }
    static size_t _S_freelist_index(size_t bytes) { return (bytes + 7) / 8 - 1; }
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

struct __true_type {};
struct __false_type {};

template <class T> struct __type_traits {
    typedef __false_type is_POD_type;
    typedef __false_type has_trivial_assignment_operator;
    typedef __false_type has_trivial_destructor;
};
#define SGI_POD(T)                                             \
    template <> struct __type_traits<T> {                      \
        typedef __true_type is_POD_type;                       \
        typedef __true_type has_trivial_assignment_operator;   \
        typedef __true_type has_trivial_destructor;            \
    }
SGI_POD(char);
SGI_POD(int);
SGI_POD(unsigned int);
template <class T> struct __type_traits<T*> {
    typedef __true_type is_POD_type;
    typedef __true_type has_trivial_assignment_operator;
    typedef __true_type has_trivial_destructor;
};

// SGI's __VALUE_TYPE: the iterator is passed by reference, so retail keeps it on the stack.
template <class T>
inline T* __value_type(T* const&)
{
    return (T*)0;
}

template <class T1, class T2>
inline void construct(T1* p, const T2& value)
{
    new (p) T1(value);
}

template <class T>
inline void destroy(T* pointer)
{
    pointer->~T();
}

template <class ForwardIterator>
inline void __destroy_aux(ForwardIterator first, ForwardIterator last, __false_type)
{
    for (; first < last; ++first)
        destroy(&*first);
}

template <class ForwardIterator>
inline void __destroy_aux(ForwardIterator, ForwardIterator, __true_type) {}

template <class ForwardIterator, class T>
inline void __destroy(ForwardIterator first, ForwardIterator last, T*)
{
    typedef typename __type_traits<T>::has_trivial_destructor trivial_destructor;
    __destroy_aux(first, last, trivial_destructor());
}

template <class T>
inline void destroy(T* first, T* last)
{
    __destroy(first, last, __value_type(first));
}

template <class T>
inline T* __copy_t(const T* first, const T* last, T* result, __true_type)
{
    memmove(result, first, sizeof(T) * (last - first));
    return result + (last - first);
}

template <class T>
inline T* __copy_t(const T* first, const T* last, T* result, __false_type)
{
    for (int n = last - first; n > 0; --n) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}

template <class T>
inline T* copy(const T* first, const T* last, T* result)
{
    typedef typename __type_traits<T>::has_trivial_assignment_operator trivial;
    return __copy_t(first, last, result, trivial());
}

template <class T>
inline T* __copy_backward_t(const T* first, const T* last, T* result, __true_type)
{
    const int n = last - first;
    memmove(result - n, first, sizeof(T) * n);
    return result - n;
}

template <class T>
inline T* __copy_backward_t(const T* first, const T* last, T* result, __false_type)
{
    int n = last - first;
    while (n-- > 0)
        *--result = *--last;
    return result;
}

template <class T>
inline T* copy_backward(const T* first, const T* last, T* result)
{
    typedef typename __type_traits<T>::has_trivial_assignment_operator trivial;
    return __copy_backward_t(first, last, result, trivial());
}

template <class T>
inline T* __uninitialized_copy_aux(const T* first, const T* last, T* result, __true_type)
{
    return copy(first, last, result);
}

template <class InputIterator, class ForwardIterator>
ForwardIterator __uninitialized_copy_aux(InputIterator first, InputIterator last, ForwardIterator result,
                                         __false_type)
{
    ForwardIterator cur = result;
    for (; first != last; ++first, ++cur)
        construct(&*cur, *first);
    return cur;
}

template <class InputIterator, class ForwardIterator, class T>
inline ForwardIterator __uninitialized_copy(InputIterator first, InputIterator last, ForwardIterator result, T*)
{
    typedef typename __type_traits<T>::is_POD_type is_POD;
    return __uninitialized_copy_aux(first, last, result, is_POD());
}

template <class InputIterator, class ForwardIterator>
inline ForwardIterator uninitialized_copy(InputIterator first, InputIterator last, ForwardIterator result)
{
    return __uninitialized_copy(first, last, result, __value_type(result));
}

template <class T> class allocator {};

template <class T, class Alloc>
class _Vector_base {
public:
    _Vector_base(const Alloc&) : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}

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
