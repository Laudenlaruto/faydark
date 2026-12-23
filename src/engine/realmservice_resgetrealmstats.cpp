// Small accessors of srs/RealmService_ResGetRealmStats. The classes are partial: only the members these functions touch.

class RealmService {
public:

    class ResGetEncryptionKey {
    public:
        const char *getEncryptionKey() const;

        char pad0[0x20 - 0x0];
        char f20;
    };

    class ResGetServerAddress {
    public:
        const char *getServerAddress() const;
        int getServerPort() const;

        char pad0[0x20 - 0x0];
        char f20;
        char pad21[0x24 - 0x21];
        int f24;
    };

    class ResConsumeKey {
    public:
        char *getSessionID();

        char pad0[0x20 - 0x0];
        char f20;
    };

    class ResCreateAccount {
    public:
        char *getSessionID();

        char pad0[0x20 - 0x0];
        char f20;
    };

    class ResCreateAvatar {
    public:
        char *getFriendList();
        char *getFriendListPtrs();
        char *getOnlineFriendList();
        char *getOnlineFriendListPtrs();

        char pad0[0x20 - 0x0];
        char f20;
        char pad21[0x2C - 0x21];
        char f2C;
        char pad2D[0x38 - 0x2D];
        char f38;
        char pad39[0x44 - 0x39];
        char f44;
    };

    class ResCreatePrivateGame {
    public:
        const char *getDiscoveryHost() const;
        int getDiscoveryPort() const;

        char pad0[0x20 - 0x0];
        char f20;
        char pad21[0x24 - 0x21];
        int f24;
    };

    class ResCreatePrivateRoom {
    public:
        char *getRoomName();
        char *getRoomBanner();
        char *getMemberList();
        char *getMemberListPtrs();
        char *getModeratorList();
        char *getModeratorListPtrs();

        char pad0[0x20 - 0x0];
        char f20;
        char pad21[0x24 - 0x21];
        char f24;
        char pad25[0x28 - 0x25];
        char f28;
        char pad29[0x34 - 0x29];
        char f34;
        char pad35[0x40 - 0x35];
        char f40;
        char pad41[0x4C - 0x41];
        char f4C;
    };

    class ResCreatePublicGame {
    public:
        const char *getDiscoveryHost() const;
        int getDiscoveryPort() const;

        char pad0[0x20 - 0x0];
        char f20;
        char pad21[0x24 - 0x21];
        int f24;
    };

    class ResDoClientDiscovery {
    public:
        const char *getDiscoveryHost() const;
        int getDiscoveryPort() const;

        char pad0[0x20 - 0x0];
        char f20;
        char pad21[0x24 - 0x21];
        int f24;
    };

    class ResEnterRoom {
    public:
        char *getRoomName();
        char *getRoomBanner();
        char *getMemberList();
        char *getMemberListPtrs();
        char *getModeratorList();
        char *getModeratorListPtrs();

        char pad0[0x20 - 0x0];
        char f20;
        char pad21[0x24 - 0x21];
        char f24;
        char pad25[0x28 - 0x25];
        char f28;
        char pad29[0x34 - 0x29];
        char f34;
        char pad35[0x40 - 0x35];
        char f40;
        char pad41[0x4C - 0x41];
        char f4C;
    };

    class ResGetGame {
    public:
        char *getGameLocation();
        char *getGameOwnerName();
        int getMatchGameID();

        char pad0[0x20 - 0x0];
        char f20;
        char pad21[0x24 - 0x21];
        char f24;
        char pad25[0x28 - 0x25];
        int f28;
    };

    class ResGetPublicRooms {
    public:
        char *getRoomNames();
        char *getRoomNamesPtrs();
        char *getRoomBanners();
        char *getRoomBannersPtrs();
        char *getRoomCurSizes();
        char *getRoomMaxSizes();

        char pad0[0x20 - 0x0];
        char f20;
        char pad21[0x2C - 0x21];
        char f2C;
        char pad2D[0x38 - 0x2D];
        char f38;
        char pad39[0x44 - 0x39];
        char f44;
        char pad45[0x54 - 0x45];
        char f54;
        char pad55[0x64 - 0x55];
        char f64;
    };

    class ResGetRealmStats {
    public:
        int getUsersLoggedInGame();
        int getUsersLoggedInRealm();
        int getGamesRunningGame();
        int getGamesRunningRealm();
        int getUsersPlayingGame();
        int getUsersPlayingRealm();
        int getUnmatchedGamesGame();
        int getUnmatchedGamesRealm();

        char pad0[0x20 - 0x0];
        int f20;
        int f24;
        int f28;
        int f2C;
        int f30;
        int f34;
        int f38;
        int f3C;
    };

    class ResGetRealmTime {
    public:
        int getCurRealmTime();

        char pad0[0x20 - 0x0];
        int f20;
    };

    class ResGetRoom {
    public:
        char *getRoomName();
        char *getRoomBanner();
        char *getMemberList();
        char *getMemberListPtrs();
        char *getModeratorList();
        char *getModeratorListPtrs();

        char pad0[0x20 - 0x0];
        char f20;
        char pad21[0x24 - 0x21];
        char f24;
        char pad25[0x28 - 0x25];
        char f28;
        char pad29[0x34 - 0x29];
        char f34;
        char pad35[0x40 - 0x35];
        char f40;
        char pad41[0x4C - 0x41];
        char f4C;
    };

    class ResGetUserInfo {
    public:
        int getStationID();
        int getRealmID();
        int getOnline();
        int getInGame();
        char *getChatRoom();

        char pad0[0x20 - 0x0];
        int f20;
        int f24;
        int f28;
        int f2C;
        char f30;
    };

    class ResGetUserStats {
    public:
        char *getOverallStats();
        char *getStatsByGameType();

        char pad0[0x20 - 0x0];
        char f20;
        char pad21[0x58 - 0x21];
        char f58;
    };

    class ResLogin {
    public:
        char *getSessionID();

        char pad0[0x20 - 0x0];
        char f20;
    };

    class ResMatchGame {
    public:
        char *getGameLocations();
        char *getGameLocationsPtrs();
        char *getGameNames();
        char *getGameNamesPtrs();
        char *getGameOwnerNames();
        char *getGameOwnerNamesPtrs();
        char *getMatchGameIDs();
        char *getGameBlobs();

        char pad0[0x20 - 0x0];
        char f20;
        char pad21[0x2C - 0x21];
        char f2C;
        char pad2D[0x38 - 0x2D];
        char f38;
        char pad39[0x44 - 0x39];
        char f44;
        char pad45[0x50 - 0x45];
        char f50;
        char pad51[0x5C - 0x51];
        char f5C;
        char pad5D[0x68 - 0x5D];
        char f68;
        char pad69[0x74 - 0x69];
        char f74;
    };

    class ResStartGame {
    public:
        int getGameID();

        char pad0[0x20 - 0x0];
        int f20;
    };

    class ResGetRules {
    public:
        char *getRules();

        char pad0[0x20 - 0x0];
        char f20;
    };
};

const char *RealmService::ResGetEncryptionKey::getEncryptionKey() const
{
    return &f20;
}

const char *RealmService::ResGetServerAddress::getServerAddress() const
{
    return &f20;
}

int RealmService::ResGetServerAddress::getServerPort() const
{
    return f24;
}

char *RealmService::ResConsumeKey::getSessionID()
{
    return &f20;
}

char *RealmService::ResCreateAccount::getSessionID()
{
    return &f20;
}

char *RealmService::ResCreateAvatar::getFriendList()
{
    return &f20;
}

char *RealmService::ResCreateAvatar::getFriendListPtrs()
{
    return &f2C;
}

char *RealmService::ResCreateAvatar::getOnlineFriendList()
{
    return &f38;
}

char *RealmService::ResCreateAvatar::getOnlineFriendListPtrs()
{
    return &f44;
}

const char *RealmService::ResCreatePrivateGame::getDiscoveryHost() const
{
    return &f20;
}

int RealmService::ResCreatePrivateGame::getDiscoveryPort() const
{
    return f24;
}

char *RealmService::ResCreatePrivateRoom::getRoomName()
{
    return &f20;
}

char *RealmService::ResCreatePrivateRoom::getRoomBanner()
{
    return &f24;
}

char *RealmService::ResCreatePrivateRoom::getMemberList()
{
    return &f28;
}

char *RealmService::ResCreatePrivateRoom::getMemberListPtrs()
{
    return &f34;
}

char *RealmService::ResCreatePrivateRoom::getModeratorList()
{
    return &f40;
}

char *RealmService::ResCreatePrivateRoom::getModeratorListPtrs()
{
    return &f4C;
}

const char *RealmService::ResCreatePublicGame::getDiscoveryHost() const
{
    return &f20;
}

int RealmService::ResCreatePublicGame::getDiscoveryPort() const
{
    return f24;
}

const char *RealmService::ResDoClientDiscovery::getDiscoveryHost() const
{
    return &f20;
}

int RealmService::ResDoClientDiscovery::getDiscoveryPort() const
{
    return f24;
}

char *RealmService::ResEnterRoom::getRoomName()
{
    return &f20;
}

char *RealmService::ResEnterRoom::getRoomBanner()
{
    return &f24;
}

char *RealmService::ResEnterRoom::getMemberList()
{
    return &f28;
}

char *RealmService::ResEnterRoom::getMemberListPtrs()
{
    return &f34;
}

char *RealmService::ResEnterRoom::getModeratorList()
{
    return &f40;
}

char *RealmService::ResEnterRoom::getModeratorListPtrs()
{
    return &f4C;
}

char *RealmService::ResGetGame::getGameLocation()
{
    return &f20;
}

char *RealmService::ResGetGame::getGameOwnerName()
{
    return &f24;
}

int RealmService::ResGetGame::getMatchGameID()
{
    return f28;
}

char *RealmService::ResGetPublicRooms::getRoomNames()
{
    return &f20;
}

char *RealmService::ResGetPublicRooms::getRoomNamesPtrs()
{
    return &f2C;
}

char *RealmService::ResGetPublicRooms::getRoomBanners()
{
    return &f38;
}

char *RealmService::ResGetPublicRooms::getRoomBannersPtrs()
{
    return &f44;
}

char *RealmService::ResGetPublicRooms::getRoomCurSizes()
{
    return &f54;
}

char *RealmService::ResGetPublicRooms::getRoomMaxSizes()
{
    return &f64;
}

int RealmService::ResGetRealmStats::getUsersLoggedInGame()
{
    return f20;
}

int RealmService::ResGetRealmStats::getUsersLoggedInRealm()
{
    return f24;
}

int RealmService::ResGetRealmStats::getGamesRunningGame()
{
    return f28;
}

int RealmService::ResGetRealmStats::getGamesRunningRealm()
{
    return f2C;
}

int RealmService::ResGetRealmStats::getUsersPlayingGame()
{
    return f30;
}

int RealmService::ResGetRealmStats::getUsersPlayingRealm()
{
    return f34;
}

int RealmService::ResGetRealmStats::getUnmatchedGamesGame()
{
    return f38;
}

int RealmService::ResGetRealmStats::getUnmatchedGamesRealm()
{
    return f3C;
}

int RealmService::ResGetRealmTime::getCurRealmTime()
{
    return f20;
}

char *RealmService::ResGetRoom::getRoomName()
{
    return &f20;
}

char *RealmService::ResGetRoom::getRoomBanner()
{
    return &f24;
}

char *RealmService::ResGetRoom::getMemberList()
{
    return &f28;
}

char *RealmService::ResGetRoom::getMemberListPtrs()
{
    return &f34;
}

char *RealmService::ResGetRoom::getModeratorList()
{
    return &f40;
}

char *RealmService::ResGetRoom::getModeratorListPtrs()
{
    return &f4C;
}

int RealmService::ResGetUserInfo::getStationID()
{
    return f20;
}

int RealmService::ResGetUserInfo::getRealmID()
{
    return f24;
}

int RealmService::ResGetUserInfo::getOnline()
{
    return f28;
}

int RealmService::ResGetUserInfo::getInGame()
{
    return f2C;
}

char *RealmService::ResGetUserInfo::getChatRoom()
{
    return &f30;
}

char *RealmService::ResGetUserStats::getOverallStats()
{
    return &f20;
}

char *RealmService::ResGetUserStats::getStatsByGameType()
{
    return &f58;
}

char *RealmService::ResLogin::getSessionID()
{
    return &f20;
}

char *RealmService::ResMatchGame::getGameLocations()
{
    return &f20;
}

char *RealmService::ResMatchGame::getGameLocationsPtrs()
{
    return &f2C;
}

char *RealmService::ResMatchGame::getGameNames()
{
    return &f38;
}

char *RealmService::ResMatchGame::getGameNamesPtrs()
{
    return &f44;
}

char *RealmService::ResMatchGame::getGameOwnerNames()
{
    return &f50;
}

char *RealmService::ResMatchGame::getGameOwnerNamesPtrs()
{
    return &f5C;
}

char *RealmService::ResMatchGame::getMatchGameIDs()
{
    return &f68;
}

char *RealmService::ResMatchGame::getGameBlobs()
{
    return &f74;
}

int RealmService::ResStartGame::getGameID()
{
    return f20;
}

char *RealmService::ResGetRules::getRules()
{
    return &f20;
}
