// RealmService::RealmGatewayAPICore: connects to the online service (first a server that names the right one, then the keys) and passes its answers on.
#include "realmgateway_core.h"

namespace RealmService {

static inline const unsigned short* const* pointersOf(NamePointers& pointers)
{
    return pointers.size() ? &pointers[0] : 0;
}

RealmGatewayAPICore::RealmGatewayAPICore(const char* aHost, short aPort, RealmGatewayAPI* anApi)
    : GenericAPI::GenericAPICore(aHost, aPort, 60, 5, 0, 90, 32, 32, 120, 64), api(anApi), gotKey(false), gotAddress(false), host(aHost), port(aPort)
{
}

RealmGatewayAPICore::~RealmGatewayAPICore()
{
}

void RealmGatewayAPICore::OnConnect(const char*, short)
{
    if (!gotAddress) {
        ReqGetServerAddress* request = new ReqGetServerAddress(api->getSession());
        ResGetServerAddress* response = new ResGetServerAddress(0);
        submitRequest(request, response);
    } else if (!gotKey) {
        ReqGetEncryptionKey* request = new ReqGetEncryptionKey(api->getSession(), encryptor.getPublicKey());
        ResGetEncryptionKey* response = new ResGetEncryptionKey(0);
        submitRequest(request, response);
    } else {
        api->onConnect();
    }
}

void RealmGatewayAPICore::OnDisconnect(const char*, short)
{
    if (gotAddress && gotKey) {
        api->onDisconnect();
        changeHostPort(0, host.c_str(), port);
        gotAddress = false;
        gotKey = false;
    }
}

void RealmGatewayAPICore::responseCallback(GenericAPI::GenericResponse* response)
{
    switch (response->type) {
    case 67:
    {
        ResGetServerAddress* r = (ResGetServerAddress*)response;
        if (r->getResult() == 0) {
            gotAddress = true;
            changeHostPort(0, r->host.c_str(), r->port);
            connections[0]->disconnect();
        } else {
            gotAddress = false;
            gotKey = false;
            changeHostPort(0, host.c_str(), port);
            connections[0]->disconnect();
        }
        break;
    }
    case 39:
    {
        ResGetEncryptionKey* r = (ResGetEncryptionKey*)response;
        if (r->getResult() == 0) {
            String key(r->key);
            String plain(encryptor.decryptAsymmetric(key));
            encryptor.setSymmetricKey(plain);
            gotKey = true;
            api->onConnect();
        } else {
            gotAddress = false;
            gotKey = false;
            changeHostPort(0, host.c_str(), port);
            connections[0]->disconnect();
        }
        break;
    }
    case 36:
        api->onTouchSession(response->getTrack(), response->getResult(), response->getContext());
        break;
    case 0:
        api->onAddBan(response->getTrack(), response->getResult(), response->getContext());
        break;
    case 1:
        api->onAddFriend(response->getTrack(), response->getResult(), response->getContext());
        break;
    case 2:
        api->onAddIgnore(response->getTrack(), response->getResult(), response->getContext());
        break;
    case 3:
        api->onAddInvite(response->getTrack(), response->getResult(), response->getContext());
        break;
    case 4:
        api->onAddRoomModerator(response->getTrack(), response->getResult(), response->getContext());
        break;
    case 5:
        api->onCancelGame(response->getTrack(), response->getResult(), response->getContext());
        break;
    case 38:
    {
        WString text(((ResConsumeKey*)response)->text);
        decryptString(text);
        api->onConsumeKey(response->getTrack(), response->getResult(), text.c_str(), response->getContext());
        break;
    }
    case 6:
    {
        WString text(((ResCreateAccount*)response)->text);
        decryptString(text);
        api->onCreateAccount(response->getTrack(), response->getResult(), text.c_str(), response->getContext());
        break;
    }
    case 7:
    {
        ResCreateAvatar* r = (ResCreateAvatar*)response;
        api->onCreateAvatar(r->getTrack(), r->getResult(), pointersOf(r->firstPointers), r->firstPointers.size(), pointersOf(r->secondPointers),
            r->secondPointers.size(), r->getContext());
        break;
    }
    case 8:
    {
        ResCreatePrivateGame* r = (ResCreatePrivateGame*)response;
        api->onCreatePrivateGame(r->getTrack(), r->getResult(), r->host.c_str(), r->port, r->getContext());
        break;
    }
    case 9:
    {
        ResCreatePrivateRoom* r = (ResCreatePrivateRoom*)response;
        unsigned int count = r->firstPointers.size();
        const unsigned short* const* first = count ? &r->firstPointers[0] : 0;
        unsigned int count2 = r->secondPointers.size();
        const unsigned short* const* second = count2 ? &r->secondPointers[0] : 0;
        api->onCreatePrivateRoom(r->getTrack(), r->getResult(), r->name.c_str(), r->banner.c_str(), first, count, second, count2, r->getContext());
        break;
    }
    case 10:
    {
        ResCreatePublicGame* r = (ResCreatePublicGame*)response;
        api->onCreatePublicGame(r->getTrack(), r->getResult(), r->host.c_str(), r->port, r->getContext());
        break;
    }
    case 11:
        api->onDestroyAvatar(response->getTrack(), response->getResult(), response->getContext());
        break;
    case 37:
    {
        ResDoClientDiscovery* r = (ResDoClientDiscovery*)response;
        api->onDoClientDiscovery(r->getTrack(), r->getResult(), r->host.c_str(), r->port, r->getContext());
        break;
    }
    case 12:
    {
        ResEnterRoom* r = (ResEnterRoom*)response;
        unsigned int count = r->firstPointers.size();
        const unsigned short* const* first = count ? &r->firstPointers[0] : 0;
        unsigned int count2 = r->secondPointers.size();
        const unsigned short* const* second = count2 ? &r->secondPointers[0] : 0;
        api->onEnterRoom(r->getTrack(), r->getResult(), r->name.c_str(), r->banner.c_str(), first, count, second, count2, r->getContext());
        break;
    }
    case 13:
    {
        ResGetGame* r = (ResGetGame*)response;
        api->onGetGame(r->getTrack(), r->getResult(), r->name.c_str(), r->address.c_str(), r->port, r->getContext());
        break;
    }
    case 14:
    {
        ResGetPublicRooms* r = (ResGetPublicRooms*)response;
        unsigned int count = r->firstPointers.size();
        unsigned int count2 = r->secondPointers.size();
        unsigned int count3 = r->third.values.size();
        unsigned int count4 = r->fourth.values.size();
        setMin(count, count2, count3, count4);
        const unsigned short* const* names = 0;
        if (count)
            names = &r->firstPointers[0];
        const unsigned short* const* banners = 0;
        if (count)
            banners = &r->secondPointers[0];
        const unsigned int* thirds = 0;
        if (count)
            thirds = &r->third.values[0];
        const unsigned int* fourths = 0;
        if (count)
            fourths = &r->fourth.values[0];
        api->onGetPublicRooms(r->getTrack(), r->getResult(), names, banners, thirds, fourths, count, r->getContext());
        break;
    }
    case 15:
    {
        ResGetRealmStats* r = (ResGetRealmStats*)response;
        api->onGetRealmStats(r->getTrack(), r->getResult(), r->get20(), r->get24(), r->get28(), r->get2C(), r->get30(), r->get34(), r->get38(), r->get3C(), r->getContext());
        break;
    }
    case 16:
        api->onGetRealmTime(response->getTrack(), response->getResult(), ((ResGetRealmTime*)response)->now, response->getContext());
        break;
    case 17:
    {
        ResGetRoom* r = (ResGetRoom*)response;
        unsigned int count = r->firstPointers.size();
        const unsigned short* const* first = count ? &r->firstPointers[0] : 0;
        unsigned int count2 = r->secondPointers.size();
        const unsigned short* const* second = count2 ? &r->secondPointers[0] : 0;
        api->onGetRoom(r->getTrack(), r->getResult(), r->name.c_str(), r->banner.c_str(), first, count, second, count2, r->getContext());
        break;
    }
    case 18:
    {
        ResGetUserInfo* r = (ResGetUserInfo*)response;
        api->onGetUserInfo(r->getTrack(), r->getResult(), r->get28(), r->get2C(), r->text.c_str(), r->getContext());
        break;
    }
    case 19:
    {
        ResGetUserStats* r = (ResGetUserStats*)response;
        unsigned int count = r->others.values.size();
        const UserStats** others = new const UserStats*[count];
        for (unsigned int i = 0; i < count; i++)
            others[i] = &r->others.values[i];
        api->onGetUserStats(r->getTrack(), r->getResult(), r->own, others, count, r->getContext());
        delete[] others;
        break;
    }
    case 20:
        api->onKickAvatar(response->getTrack(), response->getResult(), response->getContext());
        break;
    case 21:
        api->onLeaveRoom(response->getTrack(), response->getResult(), response->getContext());
        break;
    case 22:
    {
        WString text(((ResLogin*)response)->text);
        decryptString(text);
        api->onLogin(response->getTrack(), response->getResult(), text.c_str(), response->getContext());
        break;
    }
    case 23:
        api->onLogout(response->getTrack(), response->getResult(), response->getContext());
        break;
    case 24:
    {
        ResMatchGame* r = (ResMatchGame*)response;
        unsigned int count = r->firstPointers.size();
        unsigned int count2 = r->secondPointers.size();
        unsigned int count3 = r->thirdPointers.size();
        unsigned int count4 = r->numbers.size();
        unsigned int count5 = r->data.size();
        setMin(count, count2, count3, count4, count5);
        const unsigned short* const* firsts = 0;
        if (count)
            firsts = &r->firstPointers[0];
        const unsigned short* const* seconds = 0;
        if (count)
            seconds = &r->secondPointers[0];
        const unsigned short* const* thirds = 0;
        if (count)
            thirds = &r->thirdPointers[0];
        const int* numbers = 0;
        if (count)
            numbers = &r->numbers[0];
        const Blob* data = 0;
        if (count)
            data = &r->data[0];
        api->onMatchGame(r->getTrack(), r->getResult(), count, firsts, seconds, thirds, numbers, data, r->getContext());
        break;
    }
    case 25:
        api->onModifyRoomBanner(response->getTrack(), response->getResult(), response->getContext());
        break;
    case 26:
        api->onRecordGameOutcome(response->getTrack(), response->getResult(), response->getContext());
        break;
    case 27:
        api->onRemoveBan(response->getTrack(), response->getResult(), response->getContext());
        break;
    case 28:
        api->onRemoveFriend(response->getTrack(), response->getResult(), response->getContext());
        break;
    case 29:
        api->onRemoveIgnore(response->getTrack(), response->getResult(), response->getContext());
        break;
    case 30:
        api->onRemoveInvite(response->getTrack(), response->getResult(), response->getContext());
        break;
    case 31:
        api->onRemoveRoomModerator(response->getTrack(), response->getResult(), response->getContext());
        break;
    case 32:
        api->onRoundTrip(response->getTrack(), response->getResult(), response->getContext());
        break;
    case 33:
        api->onSendInstantMessage(response->getTrack(), response->getResult(), response->getContext());
        break;
    case 34:
        api->onSendRoomMessage(response->getTrack(), response->getResult(), response->getContext());
        break;
    case 35:
        api->onStartGame(response->getTrack(), response->getResult(), ((ResStartGame*)response)->game, response->getContext());
        break;
    case 40:
        api->onChangePassword(response->getTrack(), response->getResult(), response->getContext());
        break;
    case 41:
        api->onChangeEmail(response->getTrack(), response->getResult(), response->getContext());
        break;
    case 66:
    {
        ResGetRules* r = (ResGetRules*)response;
        api->onGetRules(r->getTrack(), r->getResult(), r->text.data(), r->text.size(), r->getContext());
        break;
    }
    case 68:
        api->onUpdateGameData(response->getTrack(), response->getResult(), response->getContext());
        break;
    }
}

void RealmGatewayAPICore::responseCallback(short type, Base::ByteStream::ReadIterator& it)
{
    switch (type) {
    case 48:
    {
        NotifyInstantMessage message(it);
        api->notifyInstantMessage(message.text8.c_str(), message.textC.c_str());
        break;
    }
    case 61:
    {
        NotifyRoomMessage message(it);
        api->notifyRoomMessage(message.text8.c_str(), message.textC.c_str(), message.text10.c_str());
        break;
    }
    case 47:
    {
        NotifyFriendStatus message(it);
        api->notifyFriendStatus(message.text8.c_str(), message.fC);
        break;
    }
    case 46:
    {
        NotifyEnterRoom message(it);
        api->notifyEnterRoom(message.text8.c_str(), message.textC.c_str());
        break;
    }
    case 51:
    {
        NotifyLeaveRoom message(it);
        api->notifyLeaveRoom(message.text8.c_str(), message.textC.c_str());
        break;
    }
    case 50:
    {
        NotifyKickRoom message(it);
        api->notifyKickRoom(message.text8.c_str(), message.textC.c_str(), message.text10.c_str());
        break;
    }
    case 49:
    {
        NotifyKickAvatar message(it);
        api->notifyKickAvatar(message.text8.c_str(), message.textC.c_str());
        break;
    }
    case 53:
    {
        NotifyModeratorAddedRoom message(it);
        api->notifyModeratorAddedRoom(message.text8.c_str(), message.textC.c_str(), message.text10.c_str());
        break;
    }
    case 52:
    {
        NotifyModeratorAddedAvatar message(it);
        api->notifyModeratorAddedAvatar(message.text8.c_str(), message.textC.c_str());
        break;
    }
    case 55:
    {
        NotifyModeratorRemovedRoom message(it);
        api->notifyModeratorRemovedRoom(message.text8.c_str(), message.textC.c_str(), message.text10.c_str());
        break;
    }
    case 54:
    {
        NotifyModeratorRemovedAvatar message(it);
        api->notifyModeratorRemovedAvatar(message.text8.c_str(), message.textC.c_str());
        break;
    }
    case 43:
    {
        NotifyAddBanRoom message(it);
        api->notifyAddBanRoom(message.text8.c_str(), message.textC.c_str(), message.text10.c_str());
        break;
    }
    case 42:
    {
        NotifyAddBanAvatar message(it);
        api->notifyAddBanAvatar(message.text8.c_str(), message.textC.c_str());
        break;
    }
    case 57:
    {
        NotifyRemoveBanRoom message(it);
        api->notifyRemoveBanRoom(message.text8.c_str(), message.textC.c_str(), message.text10.c_str());
        break;
    }
    case 56:
    {
        NotifyRemoveBanAvatar message(it);
        api->notifyRemoveBanAvatar(message.text8.c_str(), message.textC.c_str());
        break;
    }
    case 45:
    {
        NotifyAddInviteRoom message(it);
        api->notifyAddInviteRoom(message.text8.c_str(), message.textC.c_str(), message.text10.c_str());
        break;
    }
    case 44:
    {
        NotifyAddInviteAvatar message(it);
        api->notifyAddInviteAvatar(message.text8.c_str(), message.textC.c_str());
        break;
    }
    case 59:
    {
        NotifyRemoveInviteRoom message(it);
        api->notifyRemoveInviteRoom(message.text8.c_str(), message.textC.c_str(), message.text10.c_str());
        break;
    }
    case 58:
    {
        NotifyRemoveInviteAvatar message(it);
        api->notifyRemoveInviteAvatar(message.text8.c_str(), message.textC.c_str());
        break;
    }
    case 60:
    {
        NotifyRoomBanner message(it);
        api->notifyRoomBanner(message.text8.c_str(), message.textC.c_str());
        break;
    }
    case 62:
    {
        NotifyGameDiscovered message(it);
        api->notifyGameDiscovered(message.host.c_str(), message.port);
        break;
    }
    case 63:
    {
        NotifyClientReqConnect message(it);
        api->notifyClientRequestsConnect(message.host.c_str(), message.port);
        break;
    }
    case 64:
    {
        NotifyClientDiscovered message(it);
        api->notifyClientDiscovered(message.host.c_str(), message.port);
        break;
    }
    case 65:
    {
        NotifyForcedLogout message(it);
        api->notifyForcedLogout(message.reason);
        break;
    }
    }
}

void RealmGatewayAPICore::encryptString(WString& s)
{
    String text;
    text.assign((const char*)s.data(), s.size() * 2);
    text = encryptor.encryptSymmetric(text);
    s.assign((const unsigned short*)text.data(), text.size() / 2);
}

void RealmGatewayAPICore::decryptString(WString& s)
{
    String text;
    text.assign((const char*)s.data(), s.size() * 2);
    text = encryptor.decryptSymmetric(text);
    s.assign((const unsigned short*)text.data(), text.size() / 2);
}

void RealmGatewayAPICore::encryptString(String& s)
{
    s = encryptor.encryptSymmetric(s);
}

void RealmGatewayAPICore::decryptString(String& s)
{
    s = encryptor.decryptSymmetric(s);
}

}
