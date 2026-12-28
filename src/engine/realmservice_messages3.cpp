// The RealmService requests and responses: destructors, continued.
#include "realmservice.h"

namespace RealmService {
ReqKickAvatar::~ReqKickAvatar() {}

ReqChangeEmail::~ReqChangeEmail() {}

ReqGetRules::~ReqGetRules() {}

ResCreateAccount::~ResCreateAccount() {}

ResCreatePublicGame::~ResCreatePublicGame() {}

ReqChangePassword::~ReqChangePassword() {}

ResDoClientDiscovery::~ResDoClientDiscovery() {}

ResLogin::~ResLogin() {}

ResCreatePrivateGame::~ResCreatePrivateGame() {}

ResGetGame::~ResGetGame() {}

ResGetUserInfo::~ResGetUserInfo() {}
}
