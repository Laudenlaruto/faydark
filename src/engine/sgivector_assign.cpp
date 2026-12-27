// vector instantiations in which retail expands the allocator's members.
#include "sgialloc_impl.h"
#include "sgivector_impl.h"


template vector<int>& vector<int>::operator=(const vector<int>&);
template vector<char>& vector<char>::operator=(const vector<char>&);
