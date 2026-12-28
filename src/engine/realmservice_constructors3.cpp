// RealmService: the responses that hold lists. The classes are partial.
#include "sgivector.h"

namespace GenericAPI {

class GenericMessage {
public:
    short type;                 // 0x00
    virtual ~GenericMessage();  // vtable at 0x04
};

class GenericResponse : public GenericMessage {
public:
    GenericResponse(short type, unsigned int version, void *context);
    virtual ~GenericResponse();

    int unknown8[6];
};

}

namespace Base {

class AutoVariableBase {
public:
    AutoVariableBase();
    virtual ~AutoVariableBase();
};

template <class T> class AutoArray : public AutoVariableBase {
public:
    virtual ~AutoArray();

    vector<T> items;
};

}

namespace RealmService {

class UserStats { int unknown; };

class ResCreateAvatar : public GenericAPI::GenericResponse {
public:
    ResCreateAvatar(void *context);
    virtual ~ResCreateAvatar();

    vector<char *> a, b, c, d;  // 0x20
};

#ifdef NONMATCHING
// 28/31: the order of the stores of the last two lists.
ResCreateAvatar::ResCreateAvatar(void *context) : GenericAPI::GenericResponse(7, 1, context)
{
}
#endif

class ResGetUserStats : public GenericAPI::GenericResponse {
public:
    ResGetUserStats(void *context);
    virtual ~ResGetUserStats();

    char pad20[84 - 32];
    Base::AutoArray<UserStats> stats;   // 0x54
};

ResGetUserStats::ResGetUserStats(void *context) : GenericAPI::GenericResponse(19, 1, context)
{
}

}
