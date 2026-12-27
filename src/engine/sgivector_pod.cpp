// vector instantiations for element types that need no construction.
#include "sgivector_impl.h"

template void vector<int>::_M_insert_aux(int*, const int&);
template void vector<unsigned int>::_M_insert_aux(unsigned int*, const unsigned int&);
template vector<int>& vector<int>::operator=(const vector<int>&);
template vector<char>& vector<char>::operator=(const vector<char>&);
namespace Base {
class AutoVariableBase;
class ByteStream {
public:
    class Data;
};
}
namespace GenericAPI {
class GenericConnection;
}
template void vector<const unsigned short*>::_M_insert_aux(const unsigned short**, const unsigned short* const&);
template void vector<Base::AutoVariableBase*>::_M_insert_aux(Base::AutoVariableBase**, Base::AutoVariableBase* const&);
template void vector<Base::ByteStream::Data*>::_M_insert_aux(Base::ByteStream::Data**, Base::ByteStream::Data* const&);
template void vector<GenericAPI::GenericConnection*>::_M_insert_aux(GenericAPI::GenericConnection**,
    GenericAPI::GenericConnection* const&);
