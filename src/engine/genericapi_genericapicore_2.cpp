// GenericAPI::GenericAPICore: goes on with the requests after suspendProcessing().
#define GENERICAPICORE_GETTERS
#include "service/genericapi_core.h"

void GenericAPI::GenericAPICore::resumeProcessing()
{
    suspended = 0;
}
