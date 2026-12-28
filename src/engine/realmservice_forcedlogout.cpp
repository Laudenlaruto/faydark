// RealmService: the server ends the player's session.
#include "wirenumbers.h"
#include "genericapi.h"

namespace RealmService {

class NotifyForcedLogout : public GenericAPI::GenericMessage {
public:
    NotifyForcedLogout(Base::ByteStream::ReadIterator& it);
    ~NotifyForcedLogout();

    short reason;               // 0x08
};

NotifyForcedLogout::NotifyForcedLogout(Base::ByteStream::ReadIterator& it) : GenericMessage(0x41)
{
    Base::get(it, reason);
}

}
