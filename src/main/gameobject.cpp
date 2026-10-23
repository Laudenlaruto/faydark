// main/GameObject
#include "gameobject.h"
#include "trigger.h"

GameObject *GameObject::clone() { return new (blockAlloc(sizeof(GameObject))) GameObject(*this); }
GameObject *Blocker::clone() { return new (blockAlloc(sizeof(Blocker))) Blocker(*this); }
GameObject *PushTrigger::clone() { return new (blockAlloc(sizeof(PushTrigger))) PushTrigger(*this); }
GameObject *Player1::clone() { return new (blockAlloc(sizeof(Player1))) Player1(*this); }
GameObject *charAmbient_Light::clone() { return new (blockAlloc(sizeof(charAmbient_Light))) charAmbient_Light(*this); }
GameObject *charDirectional_Light::clone() { return new (blockAlloc(sizeof(charDirectional_Light))) charDirectional_Light(*this); }
GameObject *charDirectional_LightD::clone() { return new (blockAlloc(sizeof(charDirectional_LightD))) charDirectional_LightD(*this); }
GameObject *PokeReflector::clone() { return new (blockAlloc(sizeof(PokeReflector))) PokeReflector(*this); }
