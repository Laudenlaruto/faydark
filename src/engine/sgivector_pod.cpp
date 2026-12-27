// vector instantiations for element types that need no construction.
#include "sgivector_impl.h"

template void vector<int>::_M_insert_aux(int*, const int&);
template void vector<unsigned int>::_M_insert_aux(unsigned int*, const unsigned int&);
namespace Base {
class AutoVariableBase;
class ByteStream {
public:
    class Data;
};
}
template void vector<Base::AutoVariableBase*>::_M_insert_aux(Base::AutoVariableBase**, Base::AutoVariableBase* const&);
template void vector<Base::ByteStream::Data*>::_M_insert_aux(Base::ByteStream::Data**, Base::ByteStream::Data* const&);
template void vector<const unsigned short*>::_M_insert_aux(const unsigned short**, const unsigned short* const&);
