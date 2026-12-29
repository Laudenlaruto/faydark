// Instances of basic_string that retail has with _S_oom_malloc() and _S_refill() of the allocator expanded: they come from a unit that had used these
// before (which one is not known).
#include <string>

template void *__malloc_alloc_template<0>::_S_oom_malloc(size_t);
template void *__default_alloc_template<false, 0>::_S_refill(size_t);
template basic_string<char> &basic_string<char>::replace(size_t, size_t, size_t, char);
template void basic_string<unsigned short>::resize(size_t, unsigned short);
