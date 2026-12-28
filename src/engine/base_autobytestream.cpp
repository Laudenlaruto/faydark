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

}
