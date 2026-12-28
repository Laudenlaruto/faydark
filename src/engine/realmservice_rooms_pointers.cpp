// The pointers to the text of a list of names.
#include "realmservice_rooms.h"

namespace RealmService {

void RealmResponse::populatePtrVector(Names& strings, NamePointers& pointers)
{
    int count = strings.size();
    for (unsigned int i = 0; i < count; i++)
        pointers.push_back((*(strings.begin() + i)).c_str());
}

}
