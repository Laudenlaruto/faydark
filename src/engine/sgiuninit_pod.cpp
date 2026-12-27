// uninitialized_copy and fill_n helpers of classes without a type_traits specialization.
#include "platunicode.h"
#include "sgiuninit.h"

namespace RealmService {
// 0x34 bytes; the members are not identified.
struct UserStats {
    unsigned int values[13];    // 0x00
};
}

using Plat_Unicode::Blocks::Range;
using RealmService::UserStats;

template Range* __uninitialized_copy_aux(Range*, Range*, Range*, __false_type);
template Range* __uninitialized_copy_aux(const Range*, const Range*, Range*, __false_type);
template UserStats* __uninitialized_copy_aux(UserStats*, UserStats*, UserStats*, __false_type);

template <class OutputIterator, class Size, class T>
OutputIterator fill_n(OutputIterator first, Size n, const T& value)
{
    for (; n > 0; --n, ++first)
        *first = value;
    return first;
}

template char* fill_n(char*, unsigned int, const char&);
template char* fill_n(char*, int, const int&);
template int* fill_n(int*, int, const int&);
