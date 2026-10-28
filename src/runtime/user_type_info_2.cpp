// main/user_type_info_2: libstdc++ run-time type information (tinfo.h / tinfo.cc of GCC 2.96)
// and the exception classes.

class type_info {
    const char *_name;
public:
    type_info(const char *n) : _name(n) {}
    virtual ~type_info();
    const char *name() const;
};

class __user_type_info : public type_info {
public:
    __user_type_info(const char *n);

    enum sub_kind {
        unknown = 0,
        not_contained,
        contained_ambig,
        contained_mask = 4,
        contained_virtual_mask = 1,
        contained_public_mask = 2,
        contained_private = contained_mask,
        contained_public = contained_mask | contained_public_mask
    };

    static bool contained_p(sub_kind access_path);
    static bool contained_public_p(sub_kind access_path);
    static bool contained_nonpublic_p(sub_kind access_path);
    static bool contained_nonvirtual_p(sub_kind access_path);
    static bool contained_virtual_p(sub_kind access_path);
};

class exception {
public:
    exception() {}
    virtual ~exception();
    virtual const char *what() const;
};

class bad_exception : public exception {
public:
    bad_exception();
};

class bad_cast : public exception {
public:
    bad_cast();
};

class bad_typeid : public exception {
public:
    bad_typeid();
};

class bad_alloc : public exception {
public:
    virtual const char *what() const;
};

extern const char D_0047E1E0[];     // "bad_alloc"

const char *type_info::name() const { return _name; }

__user_type_info::__user_type_info(const char *n) : type_info(n) {}

bool __user_type_info::contained_p(sub_kind access_path)
{
    return access_path >= contained_mask;
}

bool __user_type_info::contained_public_p(sub_kind access_path)
{
    return access_path >= contained_public;
}

bool __user_type_info::contained_nonpublic_p(sub_kind access_path)
{
    return (access_path & contained_public) == contained_mask;
}

bool __user_type_info::contained_nonvirtual_p(sub_kind access_path)
{
    return (access_path & (contained_mask | contained_virtual_mask)) == contained_mask;
}

bool __user_type_info::contained_virtual_p(sub_kind access_path)
{
    return (access_path & (contained_mask | contained_virtual_mask)) == (contained_mask | contained_virtual_mask);
}

bad_exception::bad_exception() {}

bad_cast::bad_cast() {}

bad_typeid::bad_typeid() {}

const char *bad_alloc::what() const { return D_0047E1E0; }

void *operator new(unsigned, void *p) { return p; }
// matches, but is the last function before alignment padding (0x31B500..0x31B510): configure.py cannot split the
// piece after it, so it is not listed in config/decompiled.txt yet
void *operator new[](unsigned, void *p) { return p; }
