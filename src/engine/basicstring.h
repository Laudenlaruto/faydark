// The parts of SGI's <bastring.h> (libstdc++ 2.95.3) the engine's messages instantiate: the reference
// counted basic_string with the single-client node allocator. Engine units are built without the library
// include path, so the layout and the inline destructor are declared here.
#pragma once

typedef __SIZE_TYPE__ size_t;

extern "C" void free(void* p);
extern "C" size_t strlen(const char* s);

template <class charT>
struct string_char_traits {
    static bool ne(const charT& c1, const charT& c2) { return (c1 != c2); }
    static charT eos() { return 0; }
    static size_t length(const charT* s)
    {
        size_t l = 0;
        while (ne(*s++, eos()))
            ++l;
        return l;
    }
};

template <>
struct string_char_traits<char> {
    static size_t length(const char* s) { return strlen(s); }
};

#ifndef SGI_VECTOR_H
template <int inst>
class __malloc_alloc_template {
public:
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
#endif

template <class charT, class traits, class Alloc>
class basic_string {
    struct Rep {
        size_t len;
        size_t res;
        size_t ref;
        bool selfish;

        charT* data() { return reinterpret_cast<charT*>(this + 1); }
        charT* clone();
        charT* grab()
        {
            if (selfish)
                return clone();
            ++ref;
            return data();
        }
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
    static const size_t npos = static_cast<size_t>(-1);

    basic_string() : dat(nilRep.grab()) {}
    basic_string(const basic_string& str) : dat(str.rep()->grab()) {}
    basic_string(const charT* s) : dat(nilRep.grab()) { assign(s); }

#ifdef BASICSTRING_ASSIGN
    // Only for units that assign strings: declaring it changes the code of the inlined destructors elsewhere.
    basic_string& operator=(const basic_string& str)
    {
        if (&str != this) {
            rep()->release();
            dat = str.rep()->grab();
        }
        return *this;
    }

#endif
#ifdef BASICSTRING_SUBSTR
    // Only for units that use these, as above.
    basic_string(const basic_string& str, size_t pos, size_t n) : dat(nilRep.grab()) { assign(str, pos, n); }
    basic_string& replace(size_t pos1, size_t n1, const basic_string& str, size_t pos2, size_t n2);
    basic_string& assign(const basic_string& str, size_t pos, size_t n) { return replace(0, npos, str, pos, n); }
    basic_string& append(const basic_string& str) { return replace(length(), 0, str, 0, npos); }
    basic_string& operator+=(const basic_string& str) { return append(str); }
    basic_string substr(size_t pos, size_t n) const { return basic_string(*this, pos, n); }
    size_t length() const { return rep()->len; }
#endif
#ifdef BASICSTRING_CONVERT
    // Only for units that use these, as above.
    typedef const charT* const_iterator;

    basic_string& replace(size_t pos1, size_t n1, size_t n2, charT c);
    basic_string& append(size_t n, charT c) { return replace(length(), 0, n, c); }
    size_t length() const { return rep()->len; }
    void resize(size_t n, charT c);
    void resize(size_t n) { resize(n, charT()); }
    void alloc(size_t size, bool save);
    void unique() { if (rep()->ref > 1) alloc(length(), true); }
    void selfish() { unique(); rep()->selfish = true; }
    charT& operator[](size_t pos) { selfish(); return rep()->data()[pos]; }
    const_iterator begin() const { return rep()->data(); }
    const_iterator end() const { return rep()->data() + length(); }
#endif
    basic_string& replace(size_t pos1, size_t n1, const charT* s, size_t n2);
    basic_string& assign(const charT* s, size_t n) { return replace(0, npos, s, n); }
    basic_string& assign(const charT* s) { return assign(s, traits::length(s)); }

    ~basic_string() { rep()->release(); }

    size_t size() const { return rep()->len; }
    const charT* data() const { return dat; }
#ifdef BASICSTRING_C_STR
    // Only for units that use it, as above.
    const charT* c_str() const
    {
        if (size() == 0)
            return (const charT*)"";    // for wide strings too, as in libstdc++
        terminate();
        return data();
    }
    void terminate() const
    {
        charT* end = rep()->data() + size();
        *end = charT();
    }
#endif

private:
    static Rep nilRep;
    charT* dat;
};

#ifdef BASICSTRING_CONVERT
template <class charT, class traits, class Alloc>
inline basic_string<charT, traits, Alloc> operator+(const basic_string<charT, traits, Alloc>& lhs, charT rhs)
{
    basic_string<charT, traits, Alloc> str(lhs);
    str.append(1, rhs);
    return str;
}
#endif

typedef basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> > String;
typedef basic_string<unsigned short, string_char_traits<unsigned short>, __default_alloc_template<false, 0> > WString;
