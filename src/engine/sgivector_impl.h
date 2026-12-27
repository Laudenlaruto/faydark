// The member definitions of sgivector.h's vector, for the files that instantiate them.
#pragma once

#include "sgivector.h"

template <class T, class Alloc>
vector<T, Alloc>& vector<T, Alloc>::operator=(const vector<T, Alloc>& x)
{
    if (&x != this) {
        const size_type xlen = x.size();
        if (xlen > capacity()) {
            iterator tmp = _M_allocate_and_copy(xlen, x.begin(), x.end());
            destroy(this->_M_start, this->_M_finish);
            this->_M_deallocate(this->_M_start, this->_M_end_of_storage - this->_M_start);
            this->_M_start = tmp;
            this->_M_end_of_storage = this->_M_start + xlen;
        } else if (size() >= xlen) {
            iterator i = copy(x.begin(), x.end(), begin());
            destroy(i, end());
        } else {
            copy(x.begin(), x.begin() + size(), this->_M_start);
            uninitialized_copy(x.begin() + size(), x.end(), this->_M_finish);
        }
        this->_M_finish = this->_M_start + xlen;
    }
    return *this;
}

template <class T, class Alloc>
void vector<T, Alloc>::_M_insert_aux(iterator position, const T& x)
{
    if (this->_M_finish != this->_M_end_of_storage) {
        construct(this->_M_finish, *(this->_M_finish - 1));
        ++this->_M_finish;
        T x_copy = x;
        copy_backward(position, this->_M_finish - 2, this->_M_finish - 1);
        *position = x_copy;
    } else {
        const size_type old_size = size();
        const size_type len = old_size != 0 ? 2 * old_size : 1;
        iterator new_start = this->_M_allocate(len);
        iterator new_finish = new_start;
        new_finish = uninitialized_copy(this->_M_start, position, new_start);
        construct(new_finish, x);
        ++new_finish;
        new_finish = uninitialized_copy(position, this->_M_finish, new_finish);
        destroy(begin(), end());
        this->_M_deallocate(this->_M_start, this->_M_end_of_storage - this->_M_start);
        this->_M_start = new_start;
        this->_M_finish = new_finish;
        this->_M_end_of_storage = new_start + len;
    }
}
