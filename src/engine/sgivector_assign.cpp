// vector instantiations in which retail expands the allocator's members.
#include "sgialloc_impl.h"
#include "sgivector_impl.h"


template vector<int>& vector<int>::operator=(const vector<int>&);
#ifdef NONMATCHING
// One branch in the inlined allocator is branch-likely where retail has a plain one.
template vector<char>& vector<char>::operator=(const vector<char>&);
#endif
