// GenericAPI: the constructors of the messages.
#include "genericapi_core.h"

namespace GenericAPI {

GenericMessage::GenericMessage(short type)
    : type(type)
{
}

GenericRequest::GenericRequest(short type)
    : GenericMessage(type)
{
}

GenericResponse::GenericResponse(short type, unsigned int result, void* context)
    : GenericMessage(type), result(result), context(context)
{
}

}
