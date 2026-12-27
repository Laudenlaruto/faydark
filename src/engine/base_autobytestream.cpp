// Base::AutoByteStream: packs and unpacks the message members registered with it, after their count.
#include "sgivector_impl.h"
#include "autobytestream.h"

namespace Base {

AutoByteStream::AutoByteStream()
{
}

void AutoByteStream::addVariable(AutoVariableBase& variable)
{
    variables.push_back(&variable);
}

int AutoByteStream::getItemCount() const
{
    return variables.size();
}

void AutoByteStream::pack(ByteStream& stream) const
{
    int count = variables.size();
    put(stream, (short)count);
    for (AutoVariableBase* const* p = variables.begin(); p != variables.end(); ++p)
        (*p)->pack(stream);
}

#ifdef NONMATCHING
// FAKEMATCH: retail stores the count back after reading it, which needs an identity helper in get() (see
// realmservice_messages.cpp).
void AutoByteStream::unpack(ByteStream::ReadIterator& it)
{
    short n;
    get(it, n);
    for (AutoVariableBase** p = variables.begin(); p != variables.end(); ++p)
        (*p)->unpack(it);
}
#endif

}
