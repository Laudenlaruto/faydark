// Destructors of the RealmService messages: each only drops to the GenericMessage base.
#include "genericapi.h"

namespace RealmService {

NotifyForcedLogout::~NotifyForcedLogout() {}
ReqGetServerAddress::~ReqGetServerAddress() {}
ReqGetRealmStats::~ReqGetRealmStats() {}
ReqGetRealmTime::~ReqGetRealmTime() {}
ReqRoundTrip::~ReqRoundTrip() {}
ResTouchSession::~ResTouchSession() {}
ResAddBan::~ResAddBan() {}
ResAddFriend::~ResAddFriend() {}
ResAddIgnore::~ResAddIgnore() {}
ResAddInvite::~ResAddInvite() {}
ResAddRoomModerator::~ResAddRoomModerator() {}
ResCancelGame::~ResCancelGame() {}
ResDestroyAvatar::~ResDestroyAvatar() {}
ResGetRealmStats::~ResGetRealmStats() {}
ResGetRealmTime::~ResGetRealmTime() {}
ResKickAvatar::~ResKickAvatar() {}
ResLeaveRoom::~ResLeaveRoom() {}
ResLogout::~ResLogout() {}
ResModifyRoomBanner::~ResModifyRoomBanner() {}
ResRecordGameOutcome::~ResRecordGameOutcome() {}
ResRemoveBan::~ResRemoveBan() {}
ResRemoveFriend::~ResRemoveFriend() {}
ResRemoveIgnore::~ResRemoveIgnore() {}
ResRemoveInvite::~ResRemoveInvite() {}
ResRemoveRoomModerator::~ResRemoveRoomModerator() {}
ResRoundTrip::~ResRoundTrip() {}
ResSendInstantMessage::~ResSendInstantMessage() {}
ResSendRoomMessage::~ResSendRoomMessage() {}
ResStartGame::~ResStartGame() {}
ResChangePassword::~ResChangePassword() {}
ResChangeEmail::~ResChangeEmail() {}
ResUpdateGameData::~ResUpdateGameData() {}

}
