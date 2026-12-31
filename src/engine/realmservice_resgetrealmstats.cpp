// RealmService: what the game may ask of the answers. Retail expands these where it uses them (realmgatewayapicore.cpp); these are its copies.
#include "service/realmgateway_core.h"

namespace RealmService {

const String& ResGetEncryptionKey::getEncryptionKey() const
{
    return key;
}

const String& ResGetServerAddress::getServerAddress() const
{
    return host;
}

int ResGetServerAddress::getServerPort() const
{
    return port;
}

WString& ResConsumeKey::getSessionID()
{
    return text;
}

WString& ResCreateAccount::getSessionID()
{
    return text;
}

Names& ResCreateAvatar::getFriendList()
{
    return first;
}

NamePointers& ResCreateAvatar::getFriendListPtrs()
{
    return firstPointers;
}

Names& ResCreateAvatar::getOnlineFriendList()
{
    return second;
}

NamePointers& ResCreateAvatar::getOnlineFriendListPtrs()
{
    return secondPointers;
}

const String& ResCreatePrivateGame::getDiscoveryHost() const
{
    return host;
}

int ResCreatePrivateGame::getDiscoveryPort() const
{
    return port;
}

WString& ResCreatePrivateRoom::getRoomName()
{
    return name;
}

WString& ResCreatePrivateRoom::getRoomBanner()
{
    return banner;
}

Names& ResCreatePrivateRoom::getMemberList()
{
    return first;
}

NamePointers& ResCreatePrivateRoom::getMemberListPtrs()
{
    return firstPointers;
}

Names& ResCreatePrivateRoom::getModeratorList()
{
    return second;
}

NamePointers& ResCreatePrivateRoom::getModeratorListPtrs()
{
    return secondPointers;
}

const String& ResCreatePublicGame::getDiscoveryHost() const
{
    return host;
}

int ResCreatePublicGame::getDiscoveryPort() const
{
    return port;
}

const String& ResDoClientDiscovery::getDiscoveryHost() const
{
    return host;
}

int ResDoClientDiscovery::getDiscoveryPort() const
{
    return port;
}

WString& ResEnterRoom::getRoomName()
{
    return name;
}

WString& ResEnterRoom::getRoomBanner()
{
    return banner;
}

Names& ResEnterRoom::getMemberList()
{
    return first;
}

NamePointers& ResEnterRoom::getMemberListPtrs()
{
    return firstPointers;
}

Names& ResEnterRoom::getModeratorList()
{
    return second;
}

NamePointers& ResEnterRoom::getModeratorListPtrs()
{
    return secondPointers;
}

WString& ResGetGame::getGameLocation()
{
    return name;
}

WString& ResGetGame::getGameOwnerName()
{
    return address;
}

int ResGetGame::getMatchGameID()
{
    return port;
}

Names& ResGetPublicRooms::getRoomNames()
{
    return first;
}

NamePointers& ResGetPublicRooms::getRoomNamesPtrs()
{
    return firstPointers;
}

Names& ResGetPublicRooms::getRoomBanners()
{
    return second;
}

NamePointers& ResGetPublicRooms::getRoomBannersPtrs()
{
    return secondPointers;
}

vector<unsigned int>& ResGetPublicRooms::getRoomCurSizes()
{
    return third.values;
}

vector<unsigned int>& ResGetPublicRooms::getRoomMaxSizes()
{
    return fourth.values;
}

unsigned int ResGetRealmStats::getUsersLoggedInGame()
{
    return f20;
}

unsigned int ResGetRealmStats::getUsersLoggedInRealm()
{
    return f24;
}

unsigned int ResGetRealmStats::getGamesRunningGame()
{
    return f28;
}

unsigned int ResGetRealmStats::getGamesRunningRealm()
{
    return f2C;
}

unsigned int ResGetRealmStats::getUsersPlayingGame()
{
    return f30;
}

unsigned int ResGetRealmStats::getUsersPlayingRealm()
{
    return f34;
}

unsigned int ResGetRealmStats::getUnmatchedGamesGame()
{
    return f38;
}

unsigned int ResGetRealmStats::getUnmatchedGamesRealm()
{
    return f3C;
}

unsigned int ResGetRealmTime::getCurRealmTime()
{
    return now;
}

WString& ResGetRoom::getRoomName()
{
    return name;
}

WString& ResGetRoom::getRoomBanner()
{
    return banner;
}

Names& ResGetRoom::getMemberList()
{
    return first;
}

NamePointers& ResGetRoom::getMemberListPtrs()
{
    return firstPointers;
}

Names& ResGetRoom::getModeratorList()
{
    return second;
}

NamePointers& ResGetRoom::getModeratorListPtrs()
{
    return secondPointers;
}

int ResGetUserInfo::getStationID()
{
    return f20;
}

int ResGetUserInfo::getRealmID()
{
    return f24;
}

bool ResGetUserInfo::getOnline()
{
    return f28;
}

bool ResGetUserInfo::getInGame()
{
    return f2C;
}

WString& ResGetUserInfo::getChatRoom()
{
    return text;
}

UserStats& ResGetUserStats::getOverallStats()
{
    return own;
}

vector<UserStats>& ResGetUserStats::getStatsByGameType()
{
    return others.values;
}

WString& ResLogin::getSessionID()
{
    return text;
}

Names& ResMatchGame::getGameLocations()
{
    return first;
}

NamePointers& ResMatchGame::getGameLocationsPtrs()
{
    return firstPointers;
}

Names& ResMatchGame::getGameNames()
{
    return second;
}

NamePointers& ResMatchGame::getGameNamesPtrs()
{
    return secondPointers;
}

Names& ResMatchGame::getGameOwnerNames()
{
    return third;
}

NamePointers& ResMatchGame::getGameOwnerNamesPtrs()
{
    return thirdPointers;
}

vector<int>& ResMatchGame::getMatchGameIDs()
{
    return numbers;
}

vector<Blob>& ResMatchGame::getGameBlobs()
{
    return data;
}

unsigned int ResStartGame::getGameID()
{
    return game;
}

WString& ResGetRules::getRules()
{
    return text;
}

}
