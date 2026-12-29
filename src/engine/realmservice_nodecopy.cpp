// The uninitialized_copy helpers of MatchGameNode: its copy constructor is expanded in them.
#include "realmattrs.h"
#include "sgiuninit.h"

namespace RealmService {

inline MatchGameNode::MatchGameNode(const MatchGameNode& other)
    : type(other.type), key(other.key), text(other.text), number(other.number), low(other.low),
      high(other.high), level(other.level) {}

}

using namespace RealmService;

template MatchGameNode* __uninitialized_copy_aux(MatchGameNode*, MatchGameNode*, MatchGameNode*, __false_type);
template MatchGameNode* __uninitialized_copy_aux(const MatchGameNode*, const MatchGameNode*, MatchGameNode*, __false_type);
