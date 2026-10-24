// main/exception: libstdc++'s exception support (exception.cc in GCC 2.96).
// Runtime code: built with exceptions on (config/cflags.txt, src/runtime/*).

typedef void (*terminate_handler)();
typedef void (*unexpected_handler)();

// Static in the original file; the data is not migrated yet, so they are reached
// as arrays of unknown size (no gp-relative access, like retail).
extern terminate_handler __terminate_func[];
extern unexpected_handler __unexpected_func[];

void terminate() __attribute__((noreturn));

void __default_unexpected() { terminate(); }

terminate_handler set_terminate(terminate_handler func)
{
    terminate_handler old = __terminate_func[0];
    __terminate_func[0] = func;
    return old;
}

unexpected_handler set_unexpected(unexpected_handler func)
{
    unexpected_handler old = __unexpected_func[0];
    __unexpected_func[0] = func;
    return old;
}
