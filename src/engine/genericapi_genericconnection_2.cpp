// GenericAPI::GenericConnection: the copy of a small member that is expanded elsewhere.
#define GENERICCONNECTION_GETTERS
#include "service/genericapi_core.h"

bool GenericAPI::GenericConnection::isConnected()
{
    return connected;
}
