// Home of the out-of-line copies of GenericAPI's inline message members.
#pragma implementation "genericapi.h"
#include "genericapi.h"

namespace GenericAPI {

GenericMessage::GenericMessage(short type)
    : type(type)
{
}

GenericRequest::GenericRequest(short type)
    : GenericMessage(type)
{
}

}
