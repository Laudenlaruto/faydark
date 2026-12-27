// The uninitialized_copy helpers of the RealmService vectors.
#include "realmattrs.h"
#include "sgiuninit.h"

using namespace RealmService;

template GameAttrsNode* __uninitialized_copy_aux(GameAttrsNode*, GameAttrsNode*, GameAttrsNode*, __false_type);
template GameAttrsNode* __uninitialized_copy_aux(const GameAttrsNode*, const GameAttrsNode*, GameAttrsNode*, __false_type);
template GameStatsNode* __uninitialized_copy_aux(GameStatsNode*, GameStatsNode*, GameStatsNode*, __false_type);
template GameStatsNode* __uninitialized_copy_aux(const GameStatsNode*, const GameStatsNode*, GameStatsNode*, __false_type);
template Player* __uninitialized_copy_aux(Player*, Player*, Player*, __false_type);
template Player* __uninitialized_copy_aux(const Player*, const Player*, Player*, __false_type);
template GameAttrs* __uninitialized_copy_aux(GameAttrs*, GameAttrs*, GameAttrs*, __false_type);
template GameAttrs* __uninitialized_copy_aux(const GameAttrs*, const GameAttrs*, GameAttrs*, __false_type);
template GameStats* __uninitialized_copy_aux(GameStats*, GameStats*, GameStats*, __false_type);
template GameStats* __uninitialized_copy_aux(const GameStats*, const GameStats*, GameStats*, __false_type);
template Blob* __uninitialized_copy_aux(Blob*, Blob*, Blob*, __false_type);
