// libstdc++/libc one-liners and template instantiations.
template <class T>
void swap(T &a, T &b)
{
    T t = a;
    a = b;
    b = t;
}

template void swap(int &, int &);
template void swap(short &, short &);
template void swap(float &, float &);

extern void *_impure_ptr[];
extern char lconv[];
extern "C" int getpid();
void terminate() __attribute__((noreturn));

extern "C" int *__errno() { return (int *)_impure_ptr[0]; }
extern "C" void *_localeconv_r(void *r) { return lconv; }
extern "C" int _getpid_r(void *r) { return getpid(); }
void __default_unexpected() { terminate(); }
