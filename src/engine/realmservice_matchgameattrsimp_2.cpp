// RealmService: the lists behind the handles.
#define REALM_NODELIST
#include "realmattrs.h"

namespace RealmService {

const vector<MatchGameNode>& MatchGameAttrsImp::getNodeList() const
{
    return nodes;
}

const vector<GameAttrsNode>& GameAttrsImp::getNodeList() const
{
    return nodes;
}

const vector<GameStatsNode>& GameStatsImp::getNodeList() const
{
    return nodes;
}

}
