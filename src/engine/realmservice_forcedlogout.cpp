// RealmService: the server ends the player's session.
#include "service/realmgateway_core.h"

namespace RealmService {

NotifyForcedLogout::NotifyForcedLogout(Base::ByteStream::ReadIterator& it) : GenericMessage(0x41)
{
    Base::get(it, reason);
}

}
