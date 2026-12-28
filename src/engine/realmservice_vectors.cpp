// The vector code of the RealmService attribute, statistic and player lists.
#include "sgivector_impl.h"
#include "realmattrs.h"

using namespace RealmService;

template void vector<Blob>::_M_insert_aux(Blob*, const Blob&);
template void vector<Player>::_M_insert_aux(Player*, const Player&);
template void vector<GameAttrs>::_M_insert_aux(GameAttrs*, const GameAttrs&);
template void vector<GameStats>::_M_insert_aux(GameStats*, const GameStats&);
template vector<Player>& vector<Player>::operator=(const vector<Player>&);
template vector<GameStats>& vector<GameStats>::operator=(const vector<GameStats>&);
template vector<GameAttrs>& vector<GameAttrs>::operator=(const vector<GameAttrs>&);

#ifdef NONMATCHING
// Retail has MatchGameNode's copy constructor and the allocator's out-of-memory loop expanded in it.
template void vector<MatchGameNode>::_M_insert_aux(MatchGameNode*, const MatchGameNode&);
#endif
