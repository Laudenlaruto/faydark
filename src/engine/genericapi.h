// GenericAPI (the engine's request/response messages) and the RealmService messages built on it.
// Only what the destructors need is declared; the data member before the vtable pointer is unknown.
#pragma once

namespace GenericAPI {

class GenericMessage {
public:
    int unknown0;               // 0x00
    virtual ~GenericMessage() {}
};

class GenericRequest : public GenericMessage {
public:
    ~GenericRequest();
};

class GenericResponse : public GenericMessage {
public:
    ~GenericResponse();
};

}

namespace RealmService {

class NotifyForcedLogout : public GenericAPI::GenericMessage { public: ~NotifyForcedLogout(); };
class ReqGetServerAddress : public GenericAPI::GenericMessage { public: ~ReqGetServerAddress(); };
class ReqGetRealmStats : public GenericAPI::GenericMessage { public: ~ReqGetRealmStats(); };
class ReqGetRealmTime : public GenericAPI::GenericMessage { public: ~ReqGetRealmTime(); };
class ReqRoundTrip : public GenericAPI::GenericMessage { public: ~ReqRoundTrip(); };
class ResTouchSession : public GenericAPI::GenericMessage { public: ~ResTouchSession(); };
class ResAddBan : public GenericAPI::GenericMessage { public: ~ResAddBan(); };
class ResAddFriend : public GenericAPI::GenericMessage { public: ~ResAddFriend(); };
class ResAddIgnore : public GenericAPI::GenericMessage { public: ~ResAddIgnore(); };
class ResAddInvite : public GenericAPI::GenericMessage { public: ~ResAddInvite(); };
class ResAddRoomModerator : public GenericAPI::GenericMessage { public: ~ResAddRoomModerator(); };
class ResCancelGame : public GenericAPI::GenericMessage { public: ~ResCancelGame(); };
class ResDestroyAvatar : public GenericAPI::GenericMessage { public: ~ResDestroyAvatar(); };
class ResGetRealmStats : public GenericAPI::GenericMessage { public: ~ResGetRealmStats(); };
class ResGetRealmTime : public GenericAPI::GenericMessage { public: ~ResGetRealmTime(); };
class ResKickAvatar : public GenericAPI::GenericMessage { public: ~ResKickAvatar(); };
class ResLeaveRoom : public GenericAPI::GenericMessage { public: ~ResLeaveRoom(); };
class ResLogout : public GenericAPI::GenericMessage { public: ~ResLogout(); };
class ResModifyRoomBanner : public GenericAPI::GenericMessage { public: ~ResModifyRoomBanner(); };
class ResRecordGameOutcome : public GenericAPI::GenericMessage { public: ~ResRecordGameOutcome(); };
class ResRemoveBan : public GenericAPI::GenericMessage { public: ~ResRemoveBan(); };
class ResRemoveFriend : public GenericAPI::GenericMessage { public: ~ResRemoveFriend(); };
class ResRemoveIgnore : public GenericAPI::GenericMessage { public: ~ResRemoveIgnore(); };
class ResRemoveInvite : public GenericAPI::GenericMessage { public: ~ResRemoveInvite(); };
class ResRemoveRoomModerator : public GenericAPI::GenericMessage { public: ~ResRemoveRoomModerator(); };
class ResRoundTrip : public GenericAPI::GenericMessage { public: ~ResRoundTrip(); };
class ResSendInstantMessage : public GenericAPI::GenericMessage { public: ~ResSendInstantMessage(); };
class ResSendRoomMessage : public GenericAPI::GenericMessage { public: ~ResSendRoomMessage(); };
class ResStartGame : public GenericAPI::GenericMessage { public: ~ResStartGame(); };
class ResChangePassword : public GenericAPI::GenericMessage { public: ~ResChangePassword(); };
class ResChangeEmail : public GenericAPI::GenericMessage { public: ~ResChangeEmail(); };
class ResUpdateGameData : public GenericAPI::GenericMessage { public: ~ResUpdateGameData(); };

}
