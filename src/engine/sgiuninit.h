// SGI's construct, destroy, copy and uninitialized_copy as in libstdc++ 2.95.3 (src/lib/libstdc++-2.95.3/stl:
// stl_construct.h, stl_algobase.h, stl_uninitialized.h). Engine units are built without the library include path.
#pragma once

#include "placementnew.h"

extern "C" void* memmove(void* dst, const void* src, __SIZE_TYPE__ n);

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
    for (; first != last; ++first)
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

inline void destroy(char*, char*) {}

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
    for (int n = last - first; n > 0; --n)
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

// SGI's overload for char ranges.
inline char* uninitialized_copy(const char* first, const char* last, char* result)
{
    memmove(result, first, last - first);
    return result + (last - first);
}
