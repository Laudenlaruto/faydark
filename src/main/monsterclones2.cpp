// More Creature-derived clone functions (unit main/GameObject), on their own so the build names them if a header declaration moves them.
// NONMATCHING drafts, same one-liner as monsterclones.cpp. Aligned counts (tools/match.py): Generator 321/352 and Critter 333/401 are
// at retail size; AntQueen 311/370, AntWave 303/348, FemaleDarkElf 306/394, FireBeetle 305/366, Gnome 308/346, Orc 310/422 are close.
// BlackWidow (70/383) is far off: its retail body is not the plain copy constructor.
#ifdef NONMATCHING
#include "gameobject.h"
#include "creature.h"
#include "monsters.h"
#include "generator.h"
#include "web.h"

GameObject *AntQueen::clone() { return new (blockAlloc(sizeof(AntQueen))) AntQueen(*this); }
GameObject *AntWave::clone() { return new (blockAlloc(sizeof(AntWave))) AntWave(*this); }
GameObject *BlackWidow::clone() { return new (blockAlloc(sizeof(BlackWidow))) BlackWidow(*this); }
GameObject *Critter::clone() { return new (blockAlloc(sizeof(Critter))) Critter(*this); }
GameObject *FemaleDarkElf::clone() { return new (blockAlloc(sizeof(FemaleDarkElf))) FemaleDarkElf(*this); }
GameObject *FireBeetle::clone() { return new (blockAlloc(sizeof(FireBeetle))) FireBeetle(*this); }
GameObject *FireFly::clone() { return new (blockAlloc(sizeof(FireFly))) FireFly(*this); }
GameObject *Froglock::clone() { return new (blockAlloc(sizeof(Froglock))) Froglock(*this); }
GameObject *Generator::clone() { return new (blockAlloc(sizeof(Generator))) Generator(*this); }
GameObject *Gnome::clone() { return new (blockAlloc(sizeof(Gnome))) Gnome(*this); }
GameObject *Goblin::clone() { return new (blockAlloc(sizeof(Goblin))) Goblin(*this); }
GameObject *LavaMonster::clone() { return new (blockAlloc(sizeof(LavaMonster))) LavaMonster(*this); }
GameObject *MaleDarkElf::clone() { return new (blockAlloc(sizeof(MaleDarkElf))) MaleDarkElf(*this); }
GameObject *Orc::clone() { return new (blockAlloc(sizeof(Orc))) Orc(*this); }
GameObject *Scorpion::clone() { return new (blockAlloc(sizeof(Scorpion))) Scorpion(*this); }
GameObject *Skeleton::clone() { return new (blockAlloc(sizeof(Skeleton))) Skeleton(*this); }
GameObject *Skelight::clone() { return new (blockAlloc(sizeof(Skelight))) Skelight(*this); }
GameObject *SpiderQueen::clone() { return new (blockAlloc(sizeof(SpiderQueen))) SpiderQueen(*this); }
GameObject *SmallSpider::clone() { return new (blockAlloc(sizeof(SmallSpider))) SmallSpider(*this); }
GameObject *SuperOrc::clone() { return new (blockAlloc(sizeof(SuperOrc))) SuperOrc(*this); }
GameObject *CdEyeball::clone() { return new (blockAlloc(sizeof(CdEyeball))) CdEyeball(*this); }
GameObject *UndeadKnight::clone() { return new (blockAlloc(sizeof(UndeadKnight))) UndeadKnight(*this); }
GameObject *Vampire::clone() { return new (blockAlloc(sizeof(Vampire))) Vampire(*this); }
GameObject *VampireLord::clone() { return new (blockAlloc(sizeof(VampireLord))) VampireLord(*this); }
GameObject *WoodElfSoldier::clone() { return new (blockAlloc(sizeof(WoodElfSoldier))) WoodElfSoldier(*this); }
GameObject *Wraith::clone() { return new (blockAlloc(sizeof(Wraith))) Wraith(*this); }
GameObject *NPC::clone() { return new (blockAlloc(sizeof(NPC))) NPC(*this); }
#endif
