// The vector code of the RealmService attribute, statistic and player lists.
#include "sgivector_impl.h"
#include "realmattrs.h"

using namespace RealmService;

#ifdef NONMATCHING
// One or two branches in each differ from retail in being branch-likely or not; MatchGameNode's copy
// constructor is also inlined in retail.
template void vector<Blob>::_M_insert_aux(Blob*, const Blob&);
template void vector<Player>::_M_insert_aux(Player*, const Player&);
template void vector<GameAttrsNode>::_M_insert_aux(GameAttrsNode*, const GameAttrsNode&);
template void vector<MatchGameNode>::_M_insert_aux(MatchGameNode*, const MatchGameNode&);
template void vector<GameAttrs>::_M_insert_aux(GameAttrs*, const GameAttrs&);
template void vector<GameStats>::_M_insert_aux(GameStats*, const GameStats&);
template void vector<GameStatsNode>::_M_insert_aux(GameStatsNode*, const GameStatsNode&);
// operator=: one bnez after a length test is bnezl in ours (Player, GameStats, GameAttrs differ only there).
template vector<Player>& vector<Player>::operator=(const vector<Player>&);
template vector<GameStats>& vector<GameStats>::operator=(const vector<GameStats>&);
template vector<GameAttrs>& vector<GameAttrs>::operator=(const vector<GameAttrs>&);
template vector<MatchGameNode>& vector<MatchGameNode>::operator=(const vector<MatchGameNode>&);
template vector<GameAttrsNode>& vector<GameAttrsNode>::operator=(const vector<GameAttrsNode>&);
template vector<GameStatsNode>& vector<GameStatsNode>::operator=(const vector<GameStatsNode>&);
#endif
