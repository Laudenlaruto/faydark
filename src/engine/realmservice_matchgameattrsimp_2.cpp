// Small accessors of srs/RealmService_MatchGameAttrsImp_2. The classes are partial: only the members these functions touch.

class RealmService {
public:

    class MatchGameAttrsImp {
    public:
        const void *getNodeList() const;
    };

    class GameAttrsImp {
    public:
        const void *getNodeList() const;
    };

    class GameStatsImp {
    public:
        const void *getNodeList() const;
    };
};

const void *RealmService::MatchGameAttrsImp::getNodeList() const
{
    return this;
}

const void *RealmService::GameAttrsImp::getNodeList() const
{
    return this;
}

const void *RealmService::GameStatsImp::getNodeList() const
{
    return this;
}
