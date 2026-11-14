// main/GameObject (clone functions first, then the net code)
#include "net.h"
#include "gameobject.h"
#include "trigger.h"
#include "cat.h"
#include "generator.h"
#include "monsters.h"

extern const char D_004608A0[];     // "Out of sync (seed=%08x:%d)\n"
extern const char D_00461E40[];     // "runObjects"
extern const char D_00461E30[];     // "drawObjects"

// First in the file on purpose: GCC's CSE hashes `partners` by the address of its name, so this function compiles
// differently depending on the text before it (tools/fragile.py), and the clones below keep growing.
void compareStatePackets(statePacket *a, statePacket *b, int idx)
{
    if (a->active != 0 && a->frame != b->frame) {
        if (MC_Debug) {
            char buf[80];
            unsigned short wbuf[80];
            sprintf(buf, D_004608A0, megatileSeed, megatileRot);
            ustrcpy(wbuf, buf);
            hudSetInfoMessage(wbuf, 300, -1, 0);
            eRandState = eRandState * 1664525 + 1013904223;
            int r = (eRandState >> 16) & 0xff;
            eRandState = eRandState * 1664525 + 1013904223;
            int g = (eRandState >> 16) & 0xff;
            eRandState = eRandState * 1664525 + 1013904223;
            int bl = (eRandState >> 16) & 0xff;
            engineSetScreenColor(r, g, bl, 128);
        }
        partners[idx].f44D7 = 1;
    }
}

GameObject *GameObject::clone() { return new (blockAlloc(sizeof(GameObject))) GameObject(*this); }
GameObject *Blocker::clone() { return new (blockAlloc(sizeof(Blocker))) Blocker(*this); }
GameObject *ShockProjectile::clone() { return 0; }
GameObject *TriggerParams::clone() { return new (blockAlloc(sizeof(TriggerParams))) TriggerParams(*this); }
GameObject *PushTrigger::clone() { return new (blockAlloc(sizeof(PushTrigger))) PushTrigger(*this); }
GameObject *Player1::clone() { return new (blockAlloc(sizeof(Player1))) Player1(*this); }
GameObject *charAmbient_Light::clone() { return new (blockAlloc(sizeof(charAmbient_Light))) charAmbient_Light(*this); }
GameObject *charDirectional_Light::clone() { return new (blockAlloc(sizeof(charDirectional_Light))) charDirectional_Light(*this); }
GameObject *charDirectional_LightD::clone() { return new (blockAlloc(sizeof(charDirectional_LightD))) charDirectional_LightD(*this); }
GameObject *PokeReflector::clone() { return new (blockAlloc(sizeof(PokeReflector))) PokeReflector(*this); }
GameObject *Timer::clone() { return new (blockAlloc(sizeof(Timer))) Timer(*this); }
GameObject *WeaponRack::clone() { return new (blockAlloc(sizeof(WeaponRack))) WeaponRack(*this); }
GameObject *Counter::clone() { return new (blockAlloc(sizeof(Counter))) Counter(*this); }
GameObject *Fire::clone() { return new (blockAlloc(sizeof(Fire))) Fire(*this); }
GameObject *Lever::clone() { return new (blockAlloc(sizeof(Lever))) Lever(*this); }
GameObject *Switch::clone() { return new (blockAlloc(sizeof(Switch))) Switch(*this); }
GameObject *ShopDaemon::clone() { return new (blockAlloc(sizeof(ShopDaemon))) ShopDaemon(*this); }
GameObject *Weather::clone() { return new (blockAlloc(sizeof(Weather))) Weather(*this); }
GameObject *WorldPart::clone() { return new (blockAlloc(sizeof(WorldPart))) WorldPart(*this); }
GameObject *IceChunk::clone() { return new (blockAlloc(sizeof(IceChunk))) IceChunk(*this); }
GameObject *MissileTrap::clone() { return new (blockAlloc(sizeof(MissileTrap))) MissileTrap(*this); }
GameObject *Candle2::clone() { return new (blockAlloc(sizeof(Candle2))) Candle2(*this); }
GameObject *Candle::clone() { return new (blockAlloc(sizeof(Candle))) Candle(*this); }
GameObject *poisonGasSpell::clone() { return new (blockAlloc(sizeof(poisonGasSpell))) poisonGasSpell(*this); }
GameObject *FireBomblet::clone() { return new (blockAlloc(sizeof(FireBomblet))) FireBomblet(*this); }
GameObject *Lantern::clone() { return new (blockAlloc(sizeof(Lantern))) Lantern(*this); }
GameObject *UserParamProp::clone() { return new (blockAlloc(sizeof(UserParamProp))) UserParamProp(*this); }
#ifdef NONMATCHING
// 81/92 aligned (f64 and f68 as pointers): the base fields at 0x34/0x44 are copied in another order by retail and the
// run 0x58..0x68 differs in two loads
GameObject *Container::clone()
{ return new (blockAlloc(sizeof(Container))) Container(*this); }
#endif
GameObject *Prop::clone() { return new (blockAlloc(sizeof(Prop))) Prop(*this); }
GameObject *ParticleProp::clone() { return new (blockAlloc(sizeof(ParticleProp))) ParticleProp(*this); }
GameObject *ItemProp::clone() { return new (blockAlloc(sizeof(ItemProp))) ItemProp(*this); }
GameObject *Shooter::clone() { return new (blockAlloc(sizeof(Shooter))) Shooter(*this); }
GameObject *FlyingText::clone() { return new (blockAlloc(sizeof(FlyingText))) FlyingText(*this); }
GameObject *FireEffect::clone() { return new (blockAlloc(sizeof(FireEffect))) FireEffect(*this); }
GameObject *RecallEffect::clone() { return new (blockAlloc(sizeof(RecallEffect))) RecallEffect(*this); }
GameObject *FrostStormSpell::clone() { return new (blockAlloc(sizeof(FrostStormSpell))) FrostStormSpell(*this); }
GameObject *Sparks::clone() { return new (blockAlloc(sizeof(Sparks))) Sparks(*this); }
GameObject *OniBall::clone() { return new (blockAlloc(sizeof(OniBall))) OniBall(*this); }
GameObject *LostSoul::clone() { return new (blockAlloc(sizeof(LostSoul))) LostSoul(*this); }
GameObject *UnholyAura::clone() { return new (blockAlloc(sizeof(UnholyAura))) UnholyAura(*this); }
GameObject *IceBall::clone() { return new (blockAlloc(sizeof(IceBall))) IceBall(*this); }
GameObject *GroundPoundEffect::clone() { return new (blockAlloc(sizeof(GroundPoundEffect))) GroundPoundEffect(*this); }
GameObject *DoorSwing::clone() { return new (blockAlloc(sizeof(DoorSwing))) DoorSwing(*this); }
GameObject *RollDoor::clone() { return new (blockAlloc(sizeof(RollDoor))) RollDoor(*this); }
GameObject *FloorSwitch::clone() { return new (blockAlloc(sizeof(FloorSwitch))) FloorSwitch(*this); }
#ifdef NONMATCHING
// 66/78 aligned: retail copies the base field at 0x44 after the one at 0x40 and the last ints of the class out of order.
GameObject *Ice::clone()
{ return new (blockAlloc(sizeof(Ice))) Ice(*this); }
#endif
GameObject *CosmeticProp::clone() { return new (blockAlloc(sizeof(CosmeticProp))) CosmeticProp(*this); }
GameObject *DummyDamager::clone() { return new (blockAlloc(sizeof(DummyDamager))) DummyDamager(*this); }
GameObject *Torch::clone() { return new (blockAlloc(sizeof(Torch))) Torch(*this); }
GameObject *StaticFire::clone() { return new (blockAlloc(sizeof(StaticFire))) StaticFire(*this); }
GameObject *Lamp::clone() { return new (blockAlloc(sizeof(Lamp))) Lamp(*this); }
GameObject *JumpGate::clone() { return new (blockAlloc(sizeof(JumpGate))) JumpGate(*this); }
GameObject *LooseIceChunk::clone() { return new (blockAlloc(sizeof(LooseIceChunk))) LooseIceChunk(*this); }
GameObject *FrostStormIceChunk::clone() { return new (blockAlloc(sizeof(FrostStormIceChunk))) FrostStormIceChunk(*this); }
GameObject *PhIce::clone() { return new (blockAlloc(sizeof(PhIce))) PhIce(*this); }
GameObject *GutChunk::clone() { return new (blockAlloc(sizeof(GutChunk))) GutChunk(*this); }
GameObject *PhProp::clone() { return new (blockAlloc(sizeof(PhProp))) PhProp(*this); }
GameObject *WebTrap::clone() { return new (blockAlloc(sizeof(WebTrap))) WebTrap(*this); }
#ifdef NONMATCHING
// 235/245 aligned, same size: retail computes the source of the f124 ListHead copy late (delay slot) and loads
// f1C0 before f1B8/f1BC at the end; int/pointer variants of f120, f1B8..f1C0 do not change it
GameObject *MissileWeapon::clone()
{ return new (blockAlloc(sizeof(MissileWeapon))) MissileWeapon(*this); }
GameObject *playerProjectile::clone()
{ return new (blockAlloc(sizeof(playerProjectile))) playerProjectile(*this); }
// 242/252 aligned: the MissileWeapon part is the same as above (inlined copy), then the ListHead at 0x1C4
GameObject *beetleProjectile::clone()
{ return new (blockAlloc(sizeof(beetleProjectile))) beetleProjectile(*this); }
#endif
GameObject *LightEffect::clone() { return new (blockAlloc(sizeof(LightEffect))) LightEffect(*this); }
GameObject *AnimatedMissile::clone() { return new (blockAlloc(sizeof(AnimatedMissile))) AnimatedMissile(*this); }
GameObject *Savepoint::clone() { return new (blockAlloc(sizeof(Savepoint))) Savepoint(*this); }
GameObject *Chest::clone() { return new (blockAlloc(sizeof(Chest))) Chest(*this); }
#ifdef NONMATCHING
// 320/351 aligned, same size: only the Creature part differs, as in Creature::clone (0xDC..0x100 and 0x2E0..0x2EC
// copy schedule, plus the registers of the 0x358 ldl/sdl run).
// The copy schedule follows the alias sets of the members (loads from the source may move above stores to the new
// object only when the types differ). Experiments with Creature's members: routeSideFlag (0x2E0) as a pointer or an
// enum fixes the 0x2E0..0x2EC copy, and chunkSet/createdFrame/f0FC (0xF4/F8/FC) all as `GameObject *` (a single pointer
// type, the same as f100's: giving f100 another pointee type breaks it; distinct enums or one shared enum do not work)
// fix 0xDC..0x100 exactly: with both, 339/351 and only the
// registers of the 0x358 ldl/sdl run (a2,a3,t0 in retail, t0,t1,v0 here) are left (rasolve on Creature::clone in that
// configuration: "none", the registers are the block move's reload scratch registers, not pseudos). But these members are used as plain
// integers (`frameNm - f0FC`, `createdFrame = frameNm`), so the header keeps ints: the real types of those members are
// still unknown (some 4-byte type that is not int/unsigned int and shares an alias set with pointers).
// All the monster clones (Ant...NPC) are this plus their own fields from 0x3C0, so fixing Creature fixes them
// (Generator's own part, from 0x3C0, already matches).
GameObject *Cat::clone()
{ return new (blockAlloc(sizeof(Cat))) Cat(*this); }
GameObject *Generator::clone()
{ return new (blockAlloc(sizeof(Generator))) Generator(*this); }
#endif
#ifdef NONMATCHING
// 303/334 aligned, same size (fD0 and f100 as pointers, each +4): only the schedule of two groups of word copies
// differs (0xEC..0x100: retail copies chunkSet/createdFrame first; and hurtFlags/hurtDir at 0x2E8: retail copies
// hurtDir early and hurtFlags in the delay slot of the next ListHead call), see the pointer lesson in
// docs/decompiling.md.
// The monster clones (Ghoul...) are this plus their own fields from 0x3C0.
GameObject *Creature::clone()
{ return new (blockAlloc(sizeof(Creature))) Creature(*this); }
// CosmeticPropAnim::clone, 72/85 aligned (f58 a pointer): retail loads the base field at 0x34 first and copies f58 last; the pointer/int mix of
// f4C..f60 that gives that schedule is not found
GameObject *CosmeticPropAnim::clone()
{ return new (blockAlloc(sizeof(CosmeticPropAnim))) CosmeticPropAnim(*this); }
#endif
#ifdef NONMATCHING
// The monster clones: Creature's part (the same schedule problem as Creature::clone above, see there) plus the
// monster's own fields from 0x3C0, still padding in monsters.h (the allocation sizes are retail's).
GameObject *Ant::clone()
{ return new (blockAlloc(sizeof(Ant))) Ant(*this); }
GameObject *AntQueen::clone()
{ return new (blockAlloc(sizeof(AntQueen))) AntQueen(*this); }
GameObject *AntWave::clone()
{ return new (blockAlloc(sizeof(AntWave))) AntWave(*this); }
GameObject *Badger::clone()
{ return new (blockAlloc(sizeof(Badger))) Badger(*this); }
GameObject *BlackWidow::clone()
{ return new (blockAlloc(sizeof(BlackWidow))) BlackWidow(*this); }
GameObject *Critter::clone()
{ return new (blockAlloc(sizeof(Critter))) Critter(*this); }
GameObject *Cyclops::clone()
{ return new (blockAlloc(sizeof(Cyclops))) Cyclops(*this); }
GameObject *FemaleDarkElf::clone()
{ return new (blockAlloc(sizeof(FemaleDarkElf))) FemaleDarkElf(*this); }
GameObject *FireBeetle::clone()
{ return new (blockAlloc(sizeof(FireBeetle))) FireBeetle(*this); }
GameObject *FireFly::clone()
{ return new (blockAlloc(sizeof(FireFly))) FireFly(*this); }
GameObject *Froglock::clone()
{ return new (blockAlloc(sizeof(Froglock))) Froglock(*this); }
GameObject *Ghoul::clone()
{ return new (blockAlloc(sizeof(Ghoul))) Ghoul(*this); }
GameObject *Gnome::clone()
{ return new (blockAlloc(sizeof(Gnome))) Gnome(*this); }
GameObject *Goblin::clone()
{ return new (blockAlloc(sizeof(Goblin))) Goblin(*this); }
GameObject *LavaMonster::clone()
{ return new (blockAlloc(sizeof(LavaMonster))) LavaMonster(*this); }
GameObject *MaleDarkElf::clone()
{ return new (blockAlloc(sizeof(MaleDarkElf))) MaleDarkElf(*this); }
GameObject *Orc::clone()
{ return new (blockAlloc(sizeof(Orc))) Orc(*this); }
GameObject *Scorpion::clone()
{ return new (blockAlloc(sizeof(Scorpion))) Scorpion(*this); }
GameObject *Skeleton::clone()
{ return new (blockAlloc(sizeof(Skeleton))) Skeleton(*this); }
GameObject *Skelight::clone()
{ return new (blockAlloc(sizeof(Skelight))) Skelight(*this); }
GameObject *Spider::clone()
{ return new (blockAlloc(sizeof(Spider))) Spider(*this); }
GameObject *SpiderQueen::clone()
{ return new (blockAlloc(sizeof(SpiderQueen))) SpiderQueen(*this); }
GameObject *SmallSpider::clone()
{ return new (blockAlloc(sizeof(SmallSpider))) SmallSpider(*this); }
GameObject *SuperOrc::clone()
{ return new (blockAlloc(sizeof(SuperOrc))) SuperOrc(*this); }
GameObject *CdEyeball::clone()
{ return new (blockAlloc(sizeof(CdEyeball))) CdEyeball(*this); }
GameObject *UndeadKnight::clone()
{ return new (blockAlloc(sizeof(UndeadKnight))) UndeadKnight(*this); }
GameObject *Vampire::clone()
{ return new (blockAlloc(sizeof(Vampire))) Vampire(*this); }
GameObject *VampireLord::clone()
{ return new (blockAlloc(sizeof(VampireLord))) VampireLord(*this); }
GameObject *WoodElfSoldier::clone()
{ return new (blockAlloc(sizeof(WoodElfSoldier))) WoodElfSoldier(*this); }
GameObject *Wraith::clone()
{ return new (blockAlloc(sizeof(Wraith))) Wraith(*this); }
GameObject *NPC::clone()
{ return new (blockAlloc(sizeof(NPC))) NPC(*this); }
GameObject *Teleporter::clone()
{ return new (blockAlloc(sizeof(Teleporter))) Teleporter(*this); }
#endif
#ifdef NONMATCHING
// 121/143 aligned, same size: retail copies pointers fF4..fFC interleaved with f10C..f114 and the ints f104/f108
// last (loads hoisted); the layout of 0xF4..0x118 that gives that schedule is not found
GameObject *PushPhysicsProp::clone()
{ return new (blockAlloc(sizeof(PushPhysicsProp))) PushPhysicsProp(*this); }
#endif
GameObject *Gold::clone() { return new (blockAlloc(sizeof(Gold))) Gold(*this); }
GameObject *DoorSecret::clone() { return new (blockAlloc(sizeof(DoorSecret))) DoorSecret(*this); }
#ifdef NONMATCHING
// 61/78 aligned: scheduling of the member copies after the last int fields differs from retail
GameObject *PointSourceSound::clone()
{ return new (blockAlloc(sizeof(PointSourceSound))) PointSourceSound(*this); }
#endif
GameObject *FallPlatform::clone() { return new (blockAlloc(sizeof(FallPlatform))) FallPlatform(*this); }
GameObject *HolyBolt::clone() { return new (blockAlloc(sizeof(HolyBolt))) HolyBolt(*this); }
GameObject *Root::clone() { return new (blockAlloc(sizeof(Root))) Root(*this); }
GameObject *WaveMaker::clone() { return new (blockAlloc(sizeof(WaveMaker))) WaveMaker(*this); }
GameObject *VehicleBodySphere::clone() { return new (blockAlloc(sizeof(VehicleBodySphere))) VehicleBodySphere(*this); }
GameObject *WaterSpout::clone() { return new (blockAlloc(sizeof(WaterSpout))) WaterSpout(*this); }
GameObject *GlowingShaft::clone() { return new (blockAlloc(sizeof(GlowingShaft))) GlowingShaft(*this); }
GameObject *LooseFire::clone() { return new (blockAlloc(sizeof(LooseFire))) LooseFire(*this); }
GameObject *Projectile::clone() { return new (blockAlloc(sizeof(Projectile))) Projectile(*this); }
GameObject *GlowingCylinder::clone() { return new (blockAlloc(sizeof(GlowingCylinder))) GlowingCylinder(*this); }
GameObject *FireBomb::clone() { return new (blockAlloc(sizeof(FireBomb))) FireBomb(*this); }
GameObject *dustCloud::clone() { return new (blockAlloc(sizeof(dustCloud))) dustCloud(*this); }
GameObject *FireBombletJr::clone() { return new (blockAlloc(sizeof(FireBombletJr))) FireBombletJr(*this); }
GameObject *FireTrail::clone() { return new (blockAlloc(sizeof(FireTrail))) FireTrail(*this); }
GameObject *FireTrailMaker::clone() { return new (blockAlloc(sizeof(FireTrailMaker))) FireTrailMaker(*this); }
GameObject *Trigger::clone() { return new (blockAlloc(sizeof(Trigger))) Trigger(*this); }

#ifdef NONMATCHING
// 78/106 aligned, same size. The `continue` form, partners[i] for the tests and the port, and a separate
// p = &partners[i] for the ip copy give retail's mult-per-iteration shape; left are register numbers (retail keeps
// len/mask in s5/s8, we use s4/s7) and a hoisted lui of g_net_buf.
// A packet of the network game: header word (type + 0xBD44) followed by the data.
struct NetPacket {
    int header;
    unsigned char data[500];
};

// Sends packet `type` to the partners whose bit is set in `mask`: local ones get the packet handler called, remote
// ones receive it over UDP.
void netSendPacket(int type, int mask, unsigned char *data, int len)
{
    if (!netNetworkMode)
        return;
    NetPacket pkt;
    sceInetAddress addr;
    pkt.header = type + 0xBD44;
    memcpy(pkt.data, data, len);
    int i;
    for (i = 0; i < nmPartners; i++) {
        if (!((mask >> i) & 1))
            continue;
        if (partners[i].isLocal) {
            NetHandler handler = pktHandler[type];
            if (handler)
                handler(pkt.data, len);
        } else if (!partners[i].disconnected) {
            int port = partners[i].port;
            NetPartner *p;
            broadcastConnectionFlags = 0;
            memset(&addr, 0, sizeof(addr));
            p = &partners[i];
            for (int j = 0; j < 4; j++)
                addr.ip[j] = p->ip[j];
            sceInetSendTo(cd_004F3E90, (int)g_net_buf, broadcastConnection, &pkt, len + 4, 0, &addr, port, 1000);
        }
    }
}
#endif

extern int engineDisplayDisable;
void netGameStep(bool a, bool b);
int engineSyncVBlank(void);

void netWaitForPeersToCatchUp()
{
    int tries = 0;
    engineDisplayDisable = 3;
    for (;;) {
        int behind = 0;
        for (int i = 0; i < nmPartners; i++) {
            if (partners[i].isLocal)
                continue;
            if (partners[i].disconnected)
                continue;
            if (partners[i].peerFrame < trueNetFrameNm)
                behind = 1;
        }
        if (!behind)
            break;
        if (tries++ >= 0x79)
            break;
        netGameStep(true, true);
        engineSyncVBlank();
    }
}

// peerSendDataMsg is in isolated.cpp.

// The controller buttons of one player as saved in the game configuration.
struct ButtonSet {
    int attack;                 // 0x00
    int spell1;                 // 0x04
    int spell2;                 // 0x08
    int action;                 // 0x0C
    int block;                  // 0x10
    int healthPotion;           // 0x14
    int energyPotion;           // 0x18
    int automap;                // 0x1C
    int weaponToggle;           // 0x20
};

struct MCConfig {
    char pad00[0x34];
    ButtonSet buttons[4];       // 0x34
    char padC4[0xFC - 0xC4];
};

extern MCConfig MC_GameConfig;
extern int attackButton[4];
extern int spellButton1[4];
extern int spellButton2[4];
extern int actionButton[4];
extern int blockButton[4];
extern int automapButton[4];
extern int healthPotionButton[4];
extern int energyPotionButton[4];
extern int weaponToggleButton[4];

void netRestoreButtonConfigs()
{
    for (int i = 0; i < 4; i++) {
        attackButton[i] = MC_GameConfig.buttons[i].attack;
        spellButton1[i] = MC_GameConfig.buttons[i].spell1;
        spellButton2[i] = MC_GameConfig.buttons[i].spell2;
        actionButton[i] = MC_GameConfig.buttons[i].action;
        automapButton[i] = MC_GameConfig.buttons[i].automap;
        blockButton[i] = MC_GameConfig.buttons[i].block;
        healthPotionButton[i] = MC_GameConfig.buttons[i].healthPotion;
        energyPotionButton[i] = MC_GameConfig.buttons[i].energyPotion;
        weaponToggleButton[i] = MC_GameConfig.buttons[i].weaponToggle;
    }
}

int netRegisterMessageHandler(NetHandler handler)
{
    int i;
    for (i = 0; i < 16; i++) {
        if (msgHandler[i] == handler)
            return i;
    }
    for (i = 0; i < 16 && msgHandler[i] != 0; i++)
        ;
    msgHandler[i] = handler;
    return i;
}

int netGetLocalPlayerNm(int n);

void netSendMessage(int id, unsigned char *data, int len)
{
    if (!netNetworkMode) {
        msgHandler[id](data, len);
        return;
    }
    NetPartner *p = &partners[netGetLocalPlayerNm(0)];
    int i = 0;
    p->sendBuf[p->sendHead % 0x1FFF] = id;
    p->sendBuf[(p->sendHead + 1) % 0x1FFF] = len;
    for (; i < len; i++)
        p->sendBuf[(p->sendHead + i + 2) & 0x1FFF] = data[i];
    p->sendHead = (p->sendHead + len + 2) & 0x1FFF;
}

int netRegisterPacketHandler(NetHandler h)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (pktHandler[i] == h)
            return i;
    }
    for (i = 0; i < 4; i++) {
        if (pktHandler[i] == 0)
            break;
    }
    pktHandler[i] = h;
    return i;
}

void netStart()
{
    int v = trueNetFrameNm;
    localNetFrameNm = v;
    sentStatePacketFrameNm = v;
    syncRandState = 0;
    worldPlotRouteSetEnable(0);
    noAdvanceTime = 0;
    derivedFrameNm = localNetFrameNm - 10;
}

int netPlayerIsConnected(int i)
{
    if (!netNetworkMode)
        return 1;
    if (i >= nmPartners)
        return 0;
    NetPartner *p = &partners[i];
    return p->disconnected == 0;
}

void netDisconnect()
{
    for (int i = 0; i < 4; i++) {
        if (!netPlayerIsLocal(i) && i < nmPartners) {
            partners[i].disconnected = 1;
        }
    }
    totallyDisconnected = 1;
}

void netClearContact()
{
    for (int i = 0; i < nmPartners; i++)
        partners[i].contact = 0;
}

int netInContact()
{
    for (int i = 0; i < nmPartners; i++) {
        if (partners[i].isLocal)
            continue;
        if (partners[i].disconnected)
            continue;
        if (partners[i].f44D6)
            continue;
        if (partners[i].contact == 0)
            return 0;
    }
    return 1;
}

int netGetNmConnectedPartners()
{
    int n = 0;
    for (int i = 0; i < nmPartners; i++) {
        if (!partners[i].disconnected && !partners[i].f44D6)
            n++;
    }
    return n;
}

short netGetCameraYaw(int player)
{
    if (netNetworkMode == 0)
        return gameCam->GetYaw();
    return netCameraYaw[player];
}

int netGetCameraCustomControl(int player)
{
    if (netNetworkMode == 0)
        return gameCam->f34 != 1;
    return netCameraYaw[player] & 1;
}

int netPlayerIsLocal(int i)
{
    if (i >= nmPartners)
        return 1;
    NetPartner *p = &partners[i];
    return p->isLocal;
}

int netGetLocalPlayerNm(int n)
{
    if (!netNetworkMode)
        return n;
    for (int i = 0; i < nmPartners; i++) {
        if (partners[i].isLocal) {
            if (--n == -1)
                return i;
        }
    }
    return -1;
}

// Kicks a remote partner (host only): marks it and resets the kick state. Every access indexes partners[] again.
void netKickPlayer(int n)
{
    if (n >= nmPartners)
        return;
    if (netGetLocalPlayerNm(0) != 0)
        return;
    if (partners[n].isLocal)
        return;
    if (partners[n].disconnected)
        return;
    if (partners[n].f44D6)
        return;
    partners[n].f44D6 = 1;
    partners[n].f44D8 = -1;
    partners[n].f44DC = 1;
    memset(&kickState, 0, 8);
    kickState.active = 1;
}

int netGetLocalPlayerNmSafe(int n)
{
    int i;
    for (i = 0; i < nmPartners; i++) {
        if (partners[i].isLocal) {
            if (n-- == 0)
                return i;
        }
    }
    return -1;
}

void peerMsg(int a, int b, sceInetAddress *addr, int port, char *data, int len)
{
    PeerPacket pkt;
    pkt.word1 = a;
    pkt.word2 = b;
    int outLen = 0;
    pkt.peer = launchPeers[netGameLaunchInfo.peerIndex].id;
    if (len != 0 && data != 0)
        memcpy(pkt.data, data, len);
    sceInetSendTo(cd_004F3E90, lnet_buf, udpLaunchConnection, &pkt, 512, &outLen, addr, port, 100);
}

int getChecksum(char *buf, int len)
{
    int sum = 535;
    for (int i = 0; i < len; i++) {
        if (i & 1)
            sum += (buf[i] * 3) ^ 0x30e15f;
        else
            sum -= (buf[i] & 0x148f37) * (i & 7);
        sum += buf[0];
    }
    return sum & 0xffff;
}

void netGetMyIP(unsigned char *out)
{
    out[3] = myaddr[7];
    out[2] = myaddr[6];
    out[1] = myaddr[5];
    out[0] = myaddr[4];
}

static inline float distSq(Point3 *a, Point3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz;
}

int netCheckActivation(Point3 p, float radius)
{
    int hit = 0;
    for (int i = 0; i < nmPlayers; i++) {
        Creature *c = player[i].creature;
        if (c) {
            if (distSq(&p, &c->pos) < radius * radius)
                hit = 1;
        }
    }
    return hit;
}

#ifdef NONMATCHING
// netBlankController / netBlankControllerButtons: right operations, register/schedule differs (retail uses two
// address registers for the read and the writes); 6/17 and 8/15 identical
void netBlankController(int i, int v)
{
    padBlank[i].maxValue = v < padBlank[i].maxValue ? padBlank[i].maxValue : v;
    padBlank[i].blank = 1;
    padBlank[i].buttons = -1;
}

void netBlankControllerButtons(int i, int v, int buttons)
{
    padBlank[i].maxValue = v < padBlank[i].maxValue ? padBlank[i].maxValue : v;
    padBlank[i].blank = 0;
    padBlank[i].buttons = buttons;
}
#endif

void objectInit()
{
    int i, j;

    engineAddTask(runObjectsTask, 10, (char *)D_00461E40, 0);
    engineAddTask(drawObjectsTask, 21, (char *)D_00461E30, 1);
    {
        ListHead list;          // an empty list, destroyed at once (its destructor is the listDestroy call)
        list.first = 0;
    }
    for (i = 0; i < 120; i++) {
        for (j = 0; j < 120; j++) {
            objectGrid[i][j].first = 0;
            ghostObjectGrid[i][j].first = 0;
        }
    }
    offTheGrid_00486890.first = 0;
    objectStrings = 0;
    for (j = 0; j < 512; j++) {
        stringHash[j] = 0;
        objectHash[j] = 0;
    }
}

// objectRemoveString, objectAddString, objectFindObject, netDisconnectPlayer, objectAddToSlowRunList,
// objectAddToMediumRunList, objectFindTagString, objectFindTagInt and GameObject's findTagString, findTagInt, findTagFloat and removeTag are
// in isolated.cpp

// qsort comparator on the float at offset 4 of each element
int rlcompare(void const *a, void const *b)
{
    float fa = *(float const *)((char const *)a + 4);
    float fb = *(float const *)((char const *)b + 4);

    if (fa < fb)
        return -1;
    if (fb < fa)
        return 1;
    return 0;
}

#ifdef NONMATCHING
// 121/199 aligned, 0x20 bytes bigger: retail recomputes (sp+0x1F)&-16 and the socket address hi part at the loop end
// instead of hoisting them, uses the byte-wise isLocal/disconnected tests (we merge them into an lhu) and keeps the
// loaded `disconnected` byte (0 on that path) as the operand of the max() for sendControlPacket's second argument.
// Drains the UDP socket: control packets go to receiveControlPacket, game packets to their handler, a kick marks the
// local machine as kicked, and a "peers dropped" mask makes the host resend the control state to the partners left.
void receivePackets()
{
    char *buf;
    int n = 0;
    if (netNetworkMode) {
        int i;
        for (i = 0; i < nmPartners; i++) {
            if (partners[i].isLocal && --n == -1) {
                buf = g_net_buf;
                goto ready;
            }
        }
    }
    buf = g_net_buf;
ready:
    unsigned char raw[0x7D0];
    unsigned char *pkt;
    char addr[16];
    char addr2[16];
    int len;
    for (;;) {
        pkt = (unsigned char *)(((int)raw + 15) & ~15);
        broadcastConnectionFlags = 0;
        len = sceInetRecvFrom(cd_004F3E90, buf, broadcastConnection, pkt, 0x7C0, &broadcastConnectionFlags, addr, addr2, 0);
        if (len < 0)
            break;
        int type = *(int *)pkt;
        if ((unsigned)(type - 0xBD44) < 4) {
            NetHandler handler = pktHandler[type - 0xBD44];
            if (handler)
                handler(pkt + 4, len - 4);
            continue;
        }
        switch (type) {
        case 0xBD42:
            receiveControlPacket((int *)pkt, len, true);
            break;
        case 0xBD3F:
            receiveControlPacket((int *)pkt, len, false);
            break;
        case 0xBD43:
            if (netKickedOut == 0)
                netKickedOut = 1;
            break;
        case 0xBD41: {
            int mask = ((int *)pkt)[1];
            for (int i = 0; i < nmPartners; i++) {
                if ((mask >> i) & 1) {
                    partners[i].f44D6 = 1;
                    partners[i].f44D8 = -1;
                }
            }
            for (int i = 0; i < nmPartners; i++) {
                NetPartner *p = &partners[i];
                if (!p->isLocal && !p->disconnected && p->f44D6) {
                    CCompress cc;
                    int v = p->f44BC - 0x28;
                    sendControlPacket(0, v < 0 ? 0 : v, p->f44BC, 0xBD42, i, cc, true);
                }
            }
            break;
        }
        }
    }
}
#endif

// Shuts the network down: closes the broadcast socket, optionally brings the interface down, and resets every partner
// slot (including the two compression states of each) back to the single local player.
void netFree(bool downInterface)
{
    if (!netInitState)
        return;
    netInitState = 0;
    if (broadcastConnection >= 0) {
        sceInetClose(cd_004F3E90, g_net_buf, broadcastConnection, 1000);
        broadcastConnection = -1;
    }
    if (downInterface) {
        sceInetCtlDownInterface(cd_004F3E90, g_net_buf, 0);
        netInterfaceIsUp = 0;
    }
    sceLibnetTerminate(cd_004F3E90);
    netNetworkMode = 0;
    netNmPartners = 1;
    memset(partners, 0, 4 * sizeof(NetPartner));
    for (int i = 0; i < 4; i++) {
        partners[i].comp0 = CCompress();
        partners[i].comp1 = CCompress();
    }
    nmPartners = 0;
}

#ifdef NONMATCHING
// 384/391 aligned, same size as retail with netInitState set first and the three frame counters as separate
// statements; what is left is the first store group: retail keeps the 1 for the frame counters in v1 (stored -16812,
// -16820, -16816 before the memset argument setup) and a second 1 in v0 for netInitState (stored after them), where
// we use v1 for the char store and v0 for the counters; no source order found that gives retail's.
// Resets the network state (frame counters, pad state, the four compression states) and brings the library up.
void netInit()
{
    if (netInitState)
        return;
    netInitState = 1;
    trueNetFrameNm = 1;
    localNetFrameNm = 1;
    localNetSentFrameNm = 1;
    totallyDisconnected = 0;
    netTrouble = 0;
    netKickedOut = 0;
    memset(netCameraYaw, 0, 8);
    memset(padBlank, 0, 0x30);
    memset(netLocalPadState, 0, 0x20);
    localPredictedPlayer = 0;
    logChecksum = 0;
    compImmediateCompressor = CCompress();
    compImmediateDecompressor = CDecompress();
    compLocalCompressor = CCompress();
    compLocalDecompressor = CDecompress();
    memset(&kickState, 0, 8);
    msgBufferSent = 0;
    derivedFrameNm = -10;
    sentStatePacketFrameNm = 0;
    memset(localPlayerPadState, 0, 8);
    noAdvanceTime = 0;
    int ifid = -1000;
    currentTime = 0;
    lastPingTime = 0;
    isModem = 0;
    sceSifMInitRpc(0);
    sceLibnetInitialize(cd_004F3E90, 0x800, 0x2000, 0x20);
    if (ifid == -1000) {
        if (sceInetGetInterfaceList(cd_004F3E90, g_net_buf, &ifid, 1) != 1)
            ifid = -100;
    }
    if (ifid != -100)
        sceInetInterfaceControl(cd_004F3E90, g_net_buf, ifid, 9, myaddr, 16);
    if (sceSifSearchModuleByName(D_00460A48) >= 0)
        isModem = 1;
}
#endif

#include "objectlists.h"

// The world is cut into a 120x120 grid of 256-unit cells (the origin is 0x3C00 into it); every object sits in the
// list of its cell, in the ghost grid when flag 0x800 is set, or in the off-grid list.
void objectRemoveFromGrid(GameObject *obj)
{
    ListNode *n = obj->list08.first->partner;
    n->prev->next = n->next;
    if (n->next)
        n->next->prev = n->prev;
    n->next = offTheGrid_00486890.first;
    n->prev = (ListNode *)&offTheGrid_00486890;
    offTheGrid_00486890.first = n;
    if (n->next)
        n->next->prev = n;
}

int objectIsOffGrid(GameObject *obj)
{
    for (ListSafeIterator it(&offTheGrid_00486890, 0); it.back; it.next()) {
        if (it.back->object == obj)
            return 1;
    }
    return 0;
}

void objectUpdateInGrid(GameObject *obj)
{
    ListNode *n = obj->list08.first->partner;
    n->prev->next = n->next;
    if (n->next)
        n->next->prev = n->prev;
    int x = ((int)obj->pos.x + 0x3C00) >> 8;
    int y = ((int)obj->pos.y + 0x3C00) >> 8;
    ListHead *head;
    if (x >= 0 && x < 120 && y >= 0 && y < 120) {
        if (obj->flags & 0x800)
            head = &ghostObjectGrid[y][x];
        else
            head = &objectGrid[y][x];
    } else {
        head = &offTheGrid_00486890;
    }
    n->next = head->first;
    n->prev = (ListNode *)head;
    head->first = n;
    if (n->next)
        n->next->prev = n;
}

void objectAddToGrid(GameObject *obj)
{
    int x = ((int)obj->pos.x + 0x3C00) >> 8;
    int y = ((int)obj->pos.y + 0x3C00) >> 8;
    ListHead *head;
    if (!(obj->flags & 2) && x >= 0 && x < 120 && y >= 0 && y < 120) {
        if (obj->flags & 0x800)
            head = &ghostObjectGrid[y][x];
        else
            head = &objectGrid[y][x];
    } else {
        head = &offTheGrid_00486890;
    }
    listOnewayLink(head, &obj->list08, obj);
}

void objectAlwaysDraw(GameObject *obj)
{
    listOnewayLink(&alwaysDrawList, (ListHead *)obj, obj);
    obj->flags |= 2;
}

void objectRemoveFromRunList(GameObject *obj)
{
    if (obj->list04.first)
        listRemove(obj->list04.first);
}

void objectCancelAllAlwaysDraw()
{
    for (ListSafeIterator it(&alwaysDrawList, objectIgnoreFlags); it.back; it.next())
        ((GameObject *)it.back->object)->flags &= ~2;
    listDestroy(&alwaysDrawList);
}

// The tag lookups lower-case the key in place, then walk the "key=value" strings looking for the index-th one that
// starts with the key followed by '='.
#define LOWER_KEY(key) \
    for (char *p_ = (key); *p_; p_++) { \
        int c_ = *p_; \
        int d_ = c_; \
        if (isupper(c_)) \
            d_ = c_ + 32; \
        *p_ = d_; \
    }

// The resource map's first entry names the lump and remembers (in `anim`) the resourceFrame it was resolved in; the
// others are resolved to their animations once per frame counter.
void GameObject::setResource(resourceMap *map)
{
    resources = map;
    if (!map)
        return;
    if ((int)map->anim != resourceFrame) {
        int i = 1;
        if (map[1].id) {
            do {
                resources[i].anim = (AnimData *)lumpFindResource((char *)resources[0].id, (char *)resources[i].id);
                i++;
            } while (resources[i].id);
        }
        resources->anim = (AnimData *)resourceFrame;
    }
}

#ifdef NONMATCHING
// Draft, 79/170 aligned, 8 bytes smaller: retail has the findTagString loop inlined twice (the test and the argument
// of objectRemoveString) with the key "name" (D_00483AE8, one shared literal) and strncmp gets the constant 4. An
// `inline` function does not fold strlen(key) (the argument is a parameter); a macro that takes the literal does, and
// both copies then use the one D_00483AE8 like retail (-fwritable-strings is not needed and splits the literals).
// What differs: retail keeps the delete flag in s8 (we spill it, frame 96 vs 80), recomputes the _ctype_ address in
// the lower-casing loop and the `index` copy per use. Removes every "name=" tag of the object from the name tables;
// the three ListHead members' destructors then run listDestroy. The GameObject constructor has the same two copies.
#define TAG_STRING(o, KEY, index, result) \
    do { \
        result = 0; \
        if ((o)->tags) { \
            LOWER_KEY(KEY); \
            int len_ = strlen(KEY); \
            int idx_ = (index); \
            for (int i_ = 0; (o)->tags[i_]; i_++) { \
                if (strncmp((o)->tags[i_], KEY, len_) == 0) { \
                    char *v_ = (o)->tags[i_] + len_; \
                    if (*v_ == '=' && idx_-- == 0) { \
                        result = v_ + 1; \
                        break; \
                    } \
                } \
            } \
        } \
    } while (0)

GameObject::~GameObject()
{
    char *r;
    for (int i = 0;; i++) {
        TAG_STRING(this, "name", i, r);
        if (!r)
            break;
        TAG_STRING(this, "name", i, r);
        objectRemoveString(r, this);
    }
}

// Draft, 90/281 aligned, 0x464 bytes vs retail's 0x34c (first attempt; retail has setResource and the grid insertion
// inlined, with the tag lookups of the destructor): links the object into its grid cell, honours the tag at D_00483AE0
// (moves it to the off-grid list), seeds `seed` from syncRandState and registers every "name=" tag with
// objectAddString (the same two inlined tag lookups as the destructor).
extern char D_00483AE0[];
void objectAddString(char *s, GameObject *o);
GameObject::GameObject(Point3 at, resourceMap *res, char **t)
{
    list00.first = 0;
    list04.first = 0;
    list08.first = 0;
    radius = 24.0f;
    height = 72.0f;
    flags = 0;
    c28 = 0x19;
    c29 = 0x49;
    pos = at;
    name = 0;
    resources = res;
    if (res)
        setResource(res);
    objectAddToGrid(this);
    if (findTagInt(D_00483AE0, 0)) {
        ListNode *n = list08.first->partner;
        n->prev->next = n->next;
        if (n->next)
            n->next->prev = n->prev;
        n->next = offTheGrid_00486890.first;
        n->prev = (ListNode *)&offTheGrid_00486890;
        offTheGrid_00486890.first = n;
        if (n->next)
            n->next->prev = n;
    }
    tags = t;
    syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
    seed = syncRandState >> 16;
    char *r;
    for (int i = 0;; i++) {
        TAG_STRING(this, "name", i, r);
        if (!r)
            break;
        TAG_STRING(this, "name", i, r);
        objectAddString(r, this);
    }
}
#endif

#ifdef NONMATCHING
// objectFindInBox: 72/137 aligned, same size. The loops, clamps and float tests are retail's (the comparisons need the
// `if (a < b) continue` form); what is left is the register numbering of the row/column/count variables (retail
// numbers them one higher from t3 on).
// Collects (up to max - 1 of) the grid objects whose bounding box touches the box lo..hi into `out`, zero-terminated.
// The cells searched are widened by 96 units on every side.
void objectFindInBox(Point3 lo, Point3 hi, GameObject **out, int max)
{
    int n = 0;
    int row0 = ((int)lo.y + 0x3BA0) >> 8;
    int row1 = ((int)hi.y + 0x3C60) >> 8;
    int col0 = ((int)lo.x + 0x3BA0) >> 8;
    int col1 = ((int)hi.x + 0x3C60) >> 8;
    if (row0 < 0)
        row0 = 0;
    if (row1 >= 120)
        row1 = 119;
    if (col0 < 0)
        col0 = 0;
    if (col1 >= 120)
        col1 = 119;
    for (int row = row0; row <= row1; row++) {
        for (int col = col0; col <= col1; col++) {
            for (ListNode *node = objectGrid[row][col].first; node; node = node->next) {
                GameObject *o = (GameObject *)node->object;
                if (!o || (o->flags & objectIgnoreFlags))
                    continue;
                if (o->pos.x + o->radius < lo.x || hi.x < o->pos.x - o->radius)
                    continue;
                if (o->pos.y + o->radius < lo.y || hi.y < o->pos.y - o->radius)
                    continue;
                if (hi.z < o->pos.z || o->pos.z + o->height < lo.z)
                    continue;
                if (n >= max - 1)
                    goto done;
                out[n++] = o;
            }
        }
    }
done:
    out[n] = 0;
}

#endif

// Links into `list` the objects whose centre is closer to pos than radius + their radius.
void objectGetListInRadius(Point3 pos, short unused, float radius, ListHead *list)
{
    Point3 lo, hi;
    GameObject *found[512];
    float lx = pos.x - radius;
    float ly = pos.y - radius;
    float lz = pos.z - radius;
    Point3 *plo = &lo;
    plo->x = lx;
    lo.y = ly;
    float hx = pos.x + radius;
    float hy = pos.y + radius;
    float hz = pos.z + radius;
    lo.z = lz;
    Point3 *phi = &hi;
    phi->x = hx;
    hi.y = hy;
    hi.z = hz;
    objectFindInBox(lo, hi, found, 512);
    for (int i = 0; found[i]; i++) {
        GameObject *o = found[i];
        if (o->flags & 0x4D)
            continue;
        if (sqrtf(distSq(&pos, &o->pos)) < radius + o->radius)
            listLink(list, o);
    }
}

#ifdef NONMATCHING
// objectRadialDamage: 134/135 aligned, same size. Only left: retail emits the `mul.s min*0.5` before `add.s dx+dy`
// (we emit the add first); a named `sum`/`least`/`half` temporary or swapping dx/dy does not change it, permuter 120 s: no 0.
// Hurts every object near pos: the damage falls off linearly from maxDamage at `inner` to nothing at `outer`, with the
// distance approximated as |dx| + |dy| - 0.5 * min(|dx|, |dy|) minus the target's radius.
void objectRadialDamage(GameObject *source, Point3 pos, int maxDamage, float inner, float outer, int kind, int minDamage,
                        int ignoreFlags)
{
    GameObject *found[128];
    Point3 lo;
    Point3 hi;
    float lx = pos.x - outer;
    float ly = pos.y - outer;
    float lz = pos.z - outer;
    Point3 *plo = &lo;
    plo->x = lx;
    lo.y = ly;
    float hx = pos.x + outer;
    float hy = pos.y + outer;
    float hz = pos.z + outer;
    lo.z = lz;
    Point3 *phi = &hi;
    phi->x = hx;
    hi.y = hy;
    hi.z = hz;
    objectFindInBox(lo, hi, found, 128);
    float maxF = (float)maxDamage;
    float scale = outer - inner > 1.0f ? maxF / (outer - inner) : 100.0f;
    for (int i = 0; found[i]; i++) {
        GameObject *o = found[i];
        if (o == source)
            continue;
        if (o->flags & ignoreFlags)
            continue;
        Point3 *op = &o->pos;
        float dx = fabsf(op->x - pos.x);
        float dy = fabsf(op->y - pos.y);
        float sum = dx + dy;
        float d = sum - (dy < dx ? dy : dx) * D_0047FCCC - o->radius;
        if (outer <= d)
            continue;
        float dmg = (outer - d) * scale;
        if (dmg < (float)minDamage)
            dmg = (float)minDamage;
        dmg = maxF < dmg ? maxF : dmg;
        o->msg_hurt((float)(int)dmg, source, kind);
    }
}

// objectFindEmptySpot: 91/269 aligned, 0x54 bytes bigger than retail's. Retail keeps radius, step, 1.0, 1/65536, the box
// half-height and a zero (f25, for the `== 0` test) in float registers, spills the result pointer and `found` to the
// stack (0x2C0/0x2C4) and has a frame of 0x350; the locals' slots (off 0x20, v 0x30, dir 0x40, test 0x50, at 0x60,
// moved 0x70, objs 0x80, lo 0x280, hi 0x2A0) are in the declaration order used here. Looks up to 50 random spots within `radius` of `near` (rejection-sampled direction) that are
// not forbidden, not too far above `near` and clear of other objects (`step` is the clearance); `found` tells whether
// one was found, and the result is the spot (or `near` if none).
Point3 objectFindEmptySpot(Point3 near, int radius, int step, char *found)
{
    Point3 spot = near;
    Point3 off, v, dir, test, at, moved;
    GameObject *objs[128];
    Point3 lo, hi;
    int tries = 0;
    float fradius = (float)radius;
    float fstep = (float)step;
    do {
        float x, y, z;
        do {
            x = (float)syncRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
            y = (float)syncRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
            z = (float)syncRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
        } while (x * x + y * y + z * z > 1.0f);
        dir.x = x;
        dir.y = y;
        dir.z = z;
        v = dir;
        off.x = v.x * fradius;
        off.y = v.y * fradius;
        off.z = 0.0f;
        test.x = off.x + near.x;
        test.y = off.y + near.y;
        test.z = near.z;
        if (worldTestForbidden(world, test, fstep) == 0.0f) {
            at.x = off.x + near.x;
            at.y = off.y + near.y;
            at.z = off.z + near.z;
            float h = worldFindHeight(world, at, fstep);
            if (h - near.z < 6.0f) {
                moved.x = near.x + off.x;
                moved.y = near.y + off.y;
                moved.z = near.z + off.z;
                spot = moved;
                spot.z = h;
                lo.x = spot.x - fstep;
                lo.y = spot.y - fstep;
                lo.z = h - D_0047FCC8;
                hi.x = spot.x + fstep;
                hi.y = spot.y + fstep;
                hi.z = h + D_0047FCC8;
                objectFindInBox(lo, hi, objs, 128);
                int i;
                for (i = 0; objs[i]; i++) {
                    GameObject *o = objs[i];
                    if (o->flags & 1)
                        continue;
                    float dx = o->pos.x - spot.x;
                    float dy = o->pos.y - spot.y;
                    if (dx * dx + dy * dy <= (float)(step * step) + o->radius * o->radius)
                        break;
                }
                if (!objs[i])
                    break;
            }
        }
        tries++;
    } while (tries < 50);
    if (found)
        *found = tries != 50;
    return spot;
}

// objectMoveWithWorldCollision: 81/156 aligned, same size. Retail keeps the six Point3 temporaries (vel, p, normal,
// step, moved, slide) at fixed stack slots reached through callee-saved pointer registers (the pointer-for-x pattern
// on p, step, moved and slide gives the slots and the size), has two pointers to p (s1 and fp) and spills all three
// arguments (pos, mask, normal); ours keeps `mask` in s8, numbers n/slide/moved differently (retail: n s4, hit s5,
// slide s6, moved s7) and so schedules the prologue differently.
// Moves *pos by vel against the world: up to 11 passes of "clip the remaining motion, then slide along the wall that
// stopped it". Returns 1 when something was hit, and gives the last wall normal through `normal`.
int objectMoveWithWorldCollision(Point3 *pos, Point3 vel, float radius, int mask, Point3 *normal)
{
    int hit = 0;
    int passes = 10;
    float remaining = 1.0f;
    Point3 p = *pos;
    Point3 *pp = &p;
    Point3 *pe = &p;
    float eps = D_0047FCD0;
    Point3 n;
    do {
        Point3 step;
        Point3 *ps = &step;
        ps->x = vel.x * remaining;
        step.y = vel.y * remaining;
        step.z = vel.z * remaining;
        float t = worldClipMotion(world, p, step, radius, mask, &n);
        remaining -= t;
        Point3 moved;
        Point3 *pm = &moved;
        pm->x = ps->x * t;
        moved.y = step.y * t;
        moved.z = step.z * t;
        pp->x += pm->x;
        p.y += moved.y;
        p.z += moved.z;
        if (eps < remaining) {
            float d = eps - (n.x * vel.x + n.y * vel.y + n.z * vel.z);
            hit = 1;
            if (d > 0) {
                Point3 slide;
                Point3 *pl = &slide;
                pl->x = n.x * d;
                slide.y = n.y * d;
                slide.z = n.z * d;
                vel.x += pl->x;
                vel.y += slide.y;
                vel.z += slide.z;
            }
        }
    } while (--passes != -1 && eps < remaining);
    *pos = *pe;
    if (normal)
        *normal = n;
    return hit;
}

// Deletes every object (delete list, both grids, off-grid list) and empties the name hash tables. Same nested-loop
// v0/v1 difference as objectIterateGrid below.
void objectClear()
{
    int x, y;
    lastNmBlocksFree = 100000;
    objectKillingEveryone = 1;
    slowListCycle = 0;
    mediumListCycle = 0;
    for (ListSafeIterator it(&deleteList, objectIgnoreFlags); it.back; it.next()) {
        GameObject *o = (GameObject *)it.back->object;
        if (o)
            delete o;
    }
    for (y = 0; y < 120; y++) {
        for (x = 0; x < 120; x++) {
            for (ListSafeIterator it(&objectGrid[y][x], 0); it.back; it.next()) {
                GameObject *o = (GameObject *)it.back->object;
                if (o)
                    delete o;
            }
        }
    }
    for (y = 0; y < 120; y++) {
        for (x = 0; x < 120; x++) {
            for (ListSafeIterator it(&ghostObjectGrid[y][x], 0); it.back; it.next()) {
                GameObject *o = (GameObject *)it.back->object;
                if (o)
                    delete o;
            }
        }
    }
    for (ListSafeIterator it(&offTheGrid_00486890, 0); it.back; it.next()) {
        GameObject *o = (GameObject *)it.back->object;
        if (o)
            delete o;
    }
    objectStrings = 0;
    for (int i = 0; i < 512; i++) {
        stringHash[i] = 0;
        objectHash[i] = 0;
    }
    objectKillingEveryone = 0;
}

// objectIterateGrid / objectIterateRunLists: 100/106 and 76/82 aligned, same size. Only the loops inside another loop
// differ: retail keeps the iterator's `back` in v1 for the loop test and the next object load, ours loads it in v0
// and copies it (the last, unnested loop of objectIterateGrid matches).
// Calls f on every object of the grid cells, the ghost grid and the off-grid list.
void objectIterateGrid(void (*f)(GameObject *))
{
    int x, y;
    for (y = 0; y < 120; y++) {
        for (x = 0; x < 120; x++) {
            for (ListSafeIterator it(&objectGrid[y][x], objectIgnoreFlags); it.back; it.next())
                f((GameObject *)it.back->object);
        }
    }
    for (y = 0; y < 120; y++) {
        for (x = 0; x < 120; x++) {
            for (ListSafeIterator it(&ghostObjectGrid[y][x], objectIgnoreFlags); it.back; it.next())
                f((GameObject *)it.back->object);
        }
    }
    for (ListSafeIterator it(&offTheGrid_00486890, objectIgnoreFlags); it.back; it.next())
        f((GameObject *)it.back->object);
}

// Calls f on every object of the run list, the medium and the slow run lists.
void objectIterateRunLists(void (*f)(GameObject *))
{
    for (ListSafeIterator it(&runList, objectIgnoreFlags); it.back; it.next())
        f((GameObject *)it.back->object);
    for (int i = 0; i < 15; i++) {
        for (ListSafeIterator it(&mediumRunList[i], objectIgnoreFlags); it.back; it.next())
            f((GameObject *)it.back->object);
    }
    for (int i = 0; i < 60; i++) {
        for (ListSafeIterator it(&slowRunList[i], objectIgnoreFlags); it.back; it.next())
            f((GameObject *)it.back->object);
    }
}
#endif

#ifdef NONMATCHING
// Same size, all instructions right, but the registers of `p` and `s` are swapped (retail: p in s0, s in s1) and the
// instruction schedule follows; found no source form that swaps them.
// The save string pool holds [length][text\0] records; returns the offset of the text, adding the string if absent.
int objectSaveAddToStringPool(const char *s)
{
    char *p = poolStart;
    if (!p || !s)
        return 0;
    while (p != poolEnd) {
        char len = *p;
        p++;
        if (*p == *s && strcmp(p, s) == 0)
            return p - poolStart;
        p += len + 1;
    }
    int n = strlen(s);
    *p = n;
    p++;
    strcpy(p, s);
    poolEnd = poolEnd + n + 2;
    return p - poolStart;
}
#endif

#ifdef NONMATCHING
// objectSaveAddToStringPool, inlined into objGet.
static inline int poolAdd(const char *s)
{
    char *p = poolStart;
    if (!p || !s)
        return 0;
    while (p != poolEnd) {
        char len = *p;
        p++;
        if (*p == *s && strcmp(p, s) == 0)
            return p - poolStart;
        p += len + 1;
    }
    int n = strlen(s);
    *p = n;
    p++;
    strcpy(p, s);
    poolEnd = poolEnd + n + 2;
    return p - poolStart;
}

// One object's save record: [name offset][size][heading][x y z][tag offsets, 0][msg_save data], 8-aligned data.
struct ObjectSaveRecord {
    int name;                   // 0x00: save pool offset of the class or tag name
    short size;                 // 0x04: bytes of the whole record
    short heading;              // 0x06
    float x, y, z;              // 0x08
    int tags[1];                // 0x14: save pool offsets, ended by 0
};

// First draft, 98/247 aligned (ours 0x388 bytes, retail 0x3e4): the record layout and control flow follow the asm; the
// three inlined copies of the pool lookup differ (ours allocate p/s in other registers, as in objectSaveAddToStringPool).
int objGet(GameObject *o, char *buf)
{
    char *start = buf;
    ObjectSaveRecord *r = (ObjectSaveRecord *)buf;
    char tmp[0x200];
    char *nm = o->name;
    if (!nm) {
        nm = (char *)typeid(*o).name;
        while ((unsigned)(*nm - '0') < 10)
            nm++;
        r->name = poolAdd(nm);
    } else {
        int i = 0;
        while (nm[i] && nm[i] != ';' && nm[i] != ',') {
            tmp[i] = nm[i];
            i++;
        }
        tmp[i] = 0;
        r->name = poolAdd(tmp);
    }
    r->x = o->pos.x;
    r->heading = o->heading;
    r->y = o->pos.y;
    r->z = o->pos.z;
    int n = 0;
    if (o->tags && o->tags[0]) {
        do {
            r->tags[n] = poolAdd(o->tags[n]);
            n++;
        } while (o->tags[n]);
    }
    r->tags[n] = 0;
    char *data = (char *)(((int)&r->tags[n + 1] + 7) & ~7);
    data += o->msg_save(data);
    data = (char *)(((int)data + 3) & ~3);
    r->size = data - start;
    return data - start;
}
#endif

#ifdef NONMATCHING
// 304/374 aligned with `int` (288 as void), 8 bytes smaller than retail: the constants, grid relinks, box query and the collision tests are
// retail's; left are the register choice of the loop (retail does not keep the found[] base in a register of its own,
// and sums the radii after the sqrt) and the flag test `!(o->flags & 1)` that comes out as xori/andi when nested.
// Moves the object by delta (a velocity, per second) through the world, pushes it out of the objects it overlaps and
// drops it onto the ground or the objects it stands on. Returns bit 0: moved into something, 1: pushed by an object,
// 2: landed.
static inline void relinkInGrid(GameObject *obj)
{
    ListNode *n = obj->list08.first->partner;
    n->prev->next = n->next;
    if (n->next)
        n->next->prev = n->prev;
    int x = ((int)obj->pos.x + 0x3C00) >> 8;
    int y = ((int)obj->pos.y + 0x3C00) >> 8;
    ListHead *head;
    if (x >= 0 && x < 120 && y >= 0 && y < 120) {
        if (obj->flags & 0x800)
            head = &ghostObjectGrid[y][x];
        else
            head = &objectGrid[y][x];
    } else {
        head = &offTheGrid_00486890;
    }
    n->next = head->first;
    n->prev = (ListNode *)head;
    head->first = n;
    if (n->next)
        n->next->prev = n;
}

// Retail returns `result` in v0 (callers ignore it); the header must say `int genericMove` for that, but that changes
// how item::makeRandomPotion compiles (+32 bytes: its symbol-name hashing), so it is declared void until that function
// is moved to isolated.cpp. As void this draft cannot match.
void GameObject::genericMove(Point3 delta, GameObject *other)
{
    int result = 0;
    float floor = -100000.0f;
    delta.x *= 0.016666666f;
    delta.y *= 0.016666666f;
    delta.z *= 0.016666666f;
    if (delta.x * delta.x + delta.y * delta.y + delta.z * delta.z > 0.001f) {
        int mode = 1;
        if (flags & 0x20)
            mode = 3;
        if (flags & 0x40)
            mode |= 4;
        result = objectMoveWithWorldCollision(&pos, delta, radius, mode, 0) != 0;
        relinkInGrid(this);
    }
    Point3 lo, hi;
    lo.x = pos.x - radius;
    lo.y = pos.y - radius;
    lo.z = pos.z - 1000.0f;
    hi.x = pos.x + radius;
    hi.y = pos.y + radius;
    hi.z = pos.z + 1000.0f;
    GameObject *found[64];
    objectFindInBox(lo, hi, found, 64);
    float top = pos.z + height;
    for (int i = 0; found[i]; i++) {
        GameObject *o = found[i];
        if (!(o->flags & 1) && o != this && o != other) {
            Point3 diff;
            diff.x = pos.x - o->pos.x;
            diff.y = pos.y - o->pos.y;
            float dist = sqrtf(diff.x * diff.x + diff.y * diff.y);
            if (dist + 0.001f < radius + o->radius) {
                if ((o->flags | flags) & 0x10) {
                    if (top < o->pos.z + 3.0f)
                        continue;
                    float oTop = o->pos.z + o->height;
                    if (oTop < pos.z)
                        continue;
                    if (oTop - pos.z < 5.0f && !(o->flags & 0x200) && !(flags & 0x400)) {
                        if (floor < oTop)
                            floor = oTop;
                        continue;
                    }
                }
                if (!(o->flags & 0x200) && !(flags & 0x400) && fabsf(dist) > 0.001f) {
                    float k = (radius + o->radius - dist) / dist;
                    Point3 push;
                    push.x = diff.x * k;
                    push.y = diff.y * k;
                    push.z = 0;
                    objectMoveWithWorldCollision(&pos, push, radius, 1, 0);
                    relinkInGrid(this);
                    result |= 2;
                }
                if (!(flags & 0x20000))
                    o->msg_collision(this);
                msg_collision(o);
            }
        }
    }
    float ground = worldFindStandHeight(world, pos, radius);
    if (ground < floor)
        ground = floor;
    f30 -= 8.999999f;
    pos.z += f30 * 0.016666666f;
    if (pos.z - 0.01f <= ground) {
        pos.z = ground;
        if (f30 < 0.0f) {
            f30 = 0.0f;
            result |= 4;
        }
    }
}
#endif

// objectDoMyActions is in isolated.cpp (its tag lookup is layout-sensitive).

#ifdef NONMATCHING
// matches with tools/match.py but not in the full build (objectActiveProcessing differs in the layout of the file:
// 104/109 aligned there; retail inlines objectAddToSlowRunList and forms the slowRunList address after the cycle update)
// Decides whether the object is within `radius` (flag 0x80000: always 0xABE0) of the view, from the camera centre or
// from any of the visibility points, and moves it between the run list and the slow run lists when that changed.
// Returns the new state (1 = active).
static inline void addToSlowRunList(GameObject *obj)
{
    if (obj->list04.first)
        listRemove(obj->list04.first);
    slowListCycle++;
    if (slowListCycle >= 60)
        slowListCycle = 0;
    listOnewayLink(&slowRunList[slowListCycle], &obj->list04, obj);
}

int objectActiveProcessing(GameObject *obj, int wasActive, int radius)
{
    int active = 0;
    int r = (obj->flags & 0x80000) ? 0xABE0 : radius;
    if (objectVisUseCamCenter) {
        if (distSq(&obj->pos, &worldViewCenter) < (float)(r * r))
            active = 1;
    } else {
        for (int i = 0; i < objectVisCount; i++) {
            if (distSq(&obj->pos, &objectVisPoints[i]) < (float)(r * r)) {
                active = 1;
                break;
            }
        }
    }
    if (active != wasActive) {
        if (active) {
            if (obj->list04.first)
                listRemove(obj->list04.first);
            listOnewayLink(&runList, &obj->list04, obj);
        } else {
            addToSlowRunList(obj);
        }
    }
    return active;
}
#endif

#ifdef NONMATCHING
// 178/231 aligned, same size: with the distance test as an inline taking the Point3 by value (one 16-byte temporary
// in the frame) the frame is retail's 0xC0, but retail has that temporary at sp+0 and the four iterators at sp+0x10,
// 0x30, 0x50, 0x70, ours the first iterator at sp+0 and the temporary after it, so every sp offset (and the
// registers that follow) is shifted. The shape of the code (loops, tests, constants) is retail's.
static inline void runObjectList(ListHead *list)
{
    for (ListSafeIterator it(list, objectIgnoreFlags); it.back; it.next()) {
        GameObject *o = (GameObject *)it.back->object;
        if (!(o->flags & 0x8000))
            o->msg_run();
    }
}

// The per-frame run of the object system: deletes what is queued, sweeps 16 cells of the ghost grid per frame for
// ghosts that are far from the view when memory runs low, then runs the objects (every frame, 1/15 and 1/60 of the
// others).
static inline float viewDistSq(Point3 p)
{
    float dx = p.x - worldViewCenter.x;
    float dy = p.y - worldViewCenter.y;
    float dz = p.z - worldViewCenter.z;
    return dx * dx + dy * dy + dz * dz;
}

#endif

#ifdef NONMATCHING
// Draft of drawObjectsTask (first attempt: 229/463 aligned, 0x73c bytes vs retail's 0x684, frame 656 vs 848: retail's
// region stack is deeper and its leaf paths share more code). Walks the 120x120 object grid as a
// quadtree with an explicit stack of regions: each region is tested against the camera frustum (worldClipCubeToFrustum
// returns the clip state, 0x803F = fully inside, 0 = outside), split along its longer side until it is one cell, and the
// objects of that cell (and of the ghost grid) are drawn through msg_draw, unless the display list is nearly full.
extern "C" char objectDrawEnable;
extern char modelClippingOn;
extern int glistp, gstart, GLISTSIZE;
int worldClipCubeToFrustum(float (*cube)[2], int state);
int worldClipCubeToClipFrustum(float (*cube)[2], int state);
extern ListHead ghostObjectGrid[120][120];

struct DrawRegion {
    int state;
    short x0, y0, x1, y1;
};

static inline int displayListFull() { return GLISTSIZE - ((glistp - gstart) >> 3) < 3000; }

void drawObjectsTask()
{
    DrawRegion stack[32];
    float cube[6];
    int top = 1;
    if (!objectDrawEnable)
        return;
    stack[0].state = 0x8000;
    stack[0].x0 = 0;
    stack[0].y0 = 0;
    stack[0].x1 = 0x77;
    stack[0].y1 = 0x77;
    do {
        DrawRegion *r = &stack[--top];
        int state = r->state;
        int x0 = r->x0, y0 = r->y0, x1 = r->x1, y1 = r->y1;
        if (state != 0x803F) {
            cube[0] = (float)((x0 << 8) - 0x3C60);
            cube[1] = (float)((x1 << 8) - 0x3AA0);
            cube[2] = (float)((y0 << 8) - 0x3C60);
            cube[3] = (float)((y1 << 8) - 0x3AA0);
            cube[4] = worldCameraPos.z - 840.0f;
            cube[5] = worldCameraPos.z;
            state = worldClipCubeToFrustum((float (*)[2])cube, state);
            if (!state)
                continue;
        }
        if (x0 < x1 || y0 < y1) {
            if (y1 - y0 < x1 - x0) {
                int mid = (x0 + x1) >> 1;
                stack[top].state = state;
                stack[top].x0 = x0;
                stack[top].y0 = y0;
                stack[top].x1 = mid;
                stack[top].y1 = y1;
                top++;
                stack[top].state = state;
                stack[top].x0 = mid + 1;
                stack[top].y0 = y0;
                stack[top].x1 = x1;
                stack[top].y1 = y1;
                top++;
            } else {
                int mid = (y0 + y1) >> 1;
                stack[top].state = state;
                stack[top].x0 = x0;
                stack[top].y0 = y0;
                stack[top].x1 = x1;
                stack[top].y1 = mid;
                top++;
                stack[top].state = state;
                stack[top].x0 = x0;
                stack[top].y0 = mid + 1;
                stack[top].x1 = x1;
                stack[top].y1 = y1;
                top++;
            }
        } else if (state != 0x803F) {
            for (ListSafeIterator it(&objectGrid[y0][x0], objectIgnoreFlags); it.back; it.next()) {
                GameObject *o = (GameObject *)it.back->object;
                if (o->flags & 2)
                    continue;
                cube[0] = o->pos.x - (float)o->c28;
                cube[1] = o->pos.x + (float)o->c28;
                cube[2] = o->pos.y - (float)o->c28;
                cube[3] = o->pos.y + (float)o->c28;
                cube[4] = o->pos.z;
                cube[5] = o->pos.z + (float)o->c29;
                int s = worldClipCubeToFrustum((float (*)[2])cube, state);
                if (!s)
                    continue;
                if (displayListFull())
                    return;
                modelClippingOn = worldClipCubeToClipFrustum((float (*)[2])cube, s) != 0x803F;
                o->msg_draw();
            }
            for (ListSafeIterator it(&ghostObjectGrid[y0][x0], objectIgnoreFlags); it.back; it.next()) {
                GameObject *o = (GameObject *)it.back->object;
                if (o->flags & 2)
                    continue;
                cube[0] = o->pos.x - (float)o->c28;
                cube[1] = o->pos.x + (float)o->c28;
                cube[2] = o->pos.y - (float)o->c28;
                cube[3] = o->pos.y + (float)o->c28;
                cube[4] = o->pos.z;
                cube[5] = o->pos.z + (float)o->c29;
                if (!worldClipCubeToFrustum((float (*)[2])cube, state))
                    continue;
                if (displayListFull())
                    return;
                o->msg_draw();
            }
        } else {
            modelClippingOn = 0;
            for (ListSafeIterator it(&objectGrid[y0][x0], objectIgnoreFlags); it.back; it.next()) {
                GameObject *o = (GameObject *)it.back->object;
                if (o->flags & 2)
                    continue;
                if (displayListFull())
                    return;
                o->msg_draw();
            }
            for (ListSafeIterator it(&ghostObjectGrid[y0][x0], objectIgnoreFlags); it.back; it.next()) {
                GameObject *o = (GameObject *)it.back->object;
                if (o->flags & 2)
                    continue;
                if (displayListFull())
                    return;
                o->msg_draw();
            }
        }
    } while (top > 0);
    modelClippingOn = 1;
    for (ListSafeIterator it(&alwaysDrawList, objectIgnoreFlags); it.back; it.next()) {
        if (displayListFull())
            return;
        ((GameObject *)it.back->object)->msg_draw();
    }
    modelClippingOn = 0;
}
#endif

#ifdef NONMATCHING
static inline void deleteQueued()
{
    for (ListSafeIterator it(&deleteList, objectIgnoreFlags); it.back; it.next()) {
        GameObject *obj = (GameObject *)it.back->object;
        if (obj)
            delete obj;
    }
}

void runObjectsTask()
{
    deleteQueued();
    if ((frameNm & 0x3F) == 0)
        lastNmBlocksFree = blockGetNmFree();
    if (lastNmBlocksFree < 50) {
        int cell = (frameNm << 4) & 0xFFFFFFF;
        int x = cell % 120 + 1;
        int y = cell / 120 % 120;
        for (int k = 15; k >= 0; k--, x++) {
            if (x >= 120) {
                x = 0;
                if (++y >= 120)
                    y = 0;
            }
            for (__listNode *n = ghostObjectGrid[y][x].first; n; n = n->next) {
                GameObject *o = (GameObject *)n->object;
                if ((o->flags & 0x1000) && (netNetworkMode || viewDistSq(o->pos) > 230400.0f)) {
                    delete o;
                    break;
                }
            }
        }
    }
    if (gameIsPaused())
        return;
    runObjectList(&runList);
    runObjectList(&mediumRunList[frameNm % 15]);
    runObjectList(&slowRunList[frameNm % 60]);
}
#endif

// The save data of the objects: a header, then one record per object (name offset into the string pool, size,
// heading, position, then the offsets of its "key=value" tag strings, zero-terminated, then the object's own
// msg_load data, 8-aligned).
struct SaveHeader {
    short count;                // 0x00
    unsigned short flags;       // 0x02: 1 objects have their own data, 2 the offsets were already turned into pointers
    int pool;                   // 0x04: offset of the string pool
};

struct SaveRecord {
    int name;                   // 0x00: offset into the string pool, negative when none
    short size;                 // 0x04
    short heading;              // 0x06
    float x, y, z;              // 0x08
    int tags[1];                // 0x14: string offsets (pointers once resolved), 0 at the end
};

#ifdef NONMATCHING
int objGet(GameObject *o, char *buf);   // writes the save record of one object, returns its size

// getDataForAllObjects: 184/282 aligned, 0x2c bytes smaller than retail (0x468). Retail has the loop body three times
// (the grid, the ghost grid and the objects off the grid, a macro here) and keeps size, the two counters, buf, the row
// counter and the row offset in stack slots (sp60..sp7C) where ours uses registers; the cause is not found.
// Writes the save records of the objects that pass `pass` (0 = all, n = every (n+1)th) into buf; returns the bytes used,
// or -1 when the buffer is full (it keeps 0x200 bytes free). *count is the number of records, *lastPass the number of
// objects counted and *extra the number skipped.
#define GET_DATA_FOR_LIST(head)                                                                                       \
    for (ListSafeIterator it(head, 0); it.back; it.next()) {                                                           \
        GameObject *o = (GameObject *)it.back->object;                                                                 \
        if (o->flags & 0x4000)                                                                                         \
            continue;                                                                                                  \
        if (userFilterFunction && userFilterFunction(o->name))                                                         \
            continue;                                                                                                  \
        int f = o->flags & 0x3000;                                                                                     \
        if (f)                                                                                                         \
            counted++;                                                                                                 \
        if (pass == 0 || !f || counted % (pass + 1) == 0 || ((o->flags & 0x2000) && pass == 1)) {                      \
            (*count)++;                                                                                                \
            p += objGet(o, p);                                                                                         \
            if (p - buf >= size - 0x200)                                                                               \
                return -1;                                                                                             \
        } else {                                                                                                       \
            skipped++;                                                                                                 \
        }                                                                                                              \
    }

int getDataForAllObjects(char *buf, int size, int *count, int pass, int *lastPass, int *extra)
{
    char *p = buf;
    int counted = 0;
    int skipped = 0;
    *count = 0;
    for (int y = 0; y < 120; y++) {
        for (int x = 0; x < 120; x++) {
            GET_DATA_FOR_LIST(&objectGrid[y][x])
        }
    }
    for (int y = 0; y < 120; y++) {
        for (int x = 0; x < 120; x++) {
            GET_DATA_FOR_LIST(&ghostObjectGrid[y][x])
        }
    }
    GET_DATA_FOR_LIST(&offTheGrid_00486890)
    *lastPass = counted;
    *extra = skipped;
    return p - buf;
}
#endif

#ifdef NONMATCHING
// 26/124 identical, same size (0x1fc): retail keeps the scratch pointers (pool, data, &extra) and the constants in
// s4..s8 and recomputes `poolEnd - poolStart` after the checks instead of keeping `used` in a register; ours spills the
// data pointer (sq t2) and its frame is 16 bytes larger (0xdf30 vs 0xdf20).
// Collects the save data of all objects (getDataForAllObjects, one pass at a time until everything fits the 51000
// byte scratch buffer) and writes it after an 8-byte header, followed by the string pool. Returns the bytes used
// (4-aligned), -1 when the data needs more passes than reported, -2 when it cannot fit.
int objectGetSaveData(char *buf, int size)
{
    unsigned short count;
    int lastPass;
    int extra;
    char pool[0x1390];
    char data[0xCB20];
    char *body = buf + 8;
    int pass = -1;
    int n;
    int used;

    for (;;) {
        pass++;
        poolStart = poolEnd = pool;
        extra = 0;
        lastPass = 0;
        n = getDataForAllObjects(data, 0xCB20, (int *)&count, pass, &lastPass, &extra);
        if (n == -1)
            continue;
        if (n > 0xCB20)
            return -2;
        used = poolEnd - poolStart;
        if (used >= 5000)
            return -2;
        if (size < n + used + 8 && lastPass >= pass)
            continue;
        if (lastPass != 0 && pass >= lastPass)
            return -1;
        break;
    }
    memcpy(body, data, n);
    memcpy(body + n, pool, used);
    SaveHeader *h = (SaveHeader *)buf;
    h->count = count;
    h->flags = 1;
    h->pool = n + 8;
    poolStart = body + n;
    poolEnd = poolStart + used;
    while ((poolEnd - buf) & 3)
        poolEnd++;
    return poolEnd - buf;
}
#endif

#ifdef NONMATCHING
// 150/158 aligned, same size. What made the difference: objectCreateByName's body inlined (its by-value Point3 gives
// retail's second 16-byte temporary), the `left` copy of the count (its own pseudo, lower priority than buf/next), the
// loop condition reading rec->tags[i] while the body uses tags[i] (two separate induction variables, as retail), and
// lightStart written in field order. Left: the order of the `sh flags` / `swc1` stores in the prologue, the operand
// order of `pool + buf`, and the tag conversion: retail copies the element address to a2 before `bltz` and falls
// through to the add (ours branches over `move v0,zero`); the if/else forms I tried lose the copy.
// Rebuilds the objects of a save: creates each one by name (if the filter lets it through), gives it its tags and
// lets it load its data; then deletes what is queued. Returns the number of bytes used.
// (The real objectCreateByName is out of line too; here an inline copy stands in for it.)
static inline GameObject *createNamed(char *name, Point3 pos, short heading, char **tags)
{
    GameObject *obj = 0;
    if (userCreateByNameFunction) {
        obj = userCreateByNameFunction(name, pos, heading, tags);
        if (obj)
            obj->name = name;
    }
    return obj;
}

int objectPutSaveData(char *buf, int filter)
{
    SaveHeader *h = (SaveHeader *)buf;
    char *next = buf + 8;
    lightStart.a = 0x20;
    lightStart.b = 0x20;
    lightStart.c = 0x20;
    lightStart.d = 0x44;
    lightStart.e = 0x44;
    lightStart.f = 0x44;
    unsigned flags = h->flags;
    lightStart.h = -1.0f;
    int hasData = flags & 1;
    int resolved = flags & 2;
    h->flags = flags | 2;
    lightStart.i = 1.0f;
    poolOffset = h->pool + buf;
    int count = h->count;
    lightStart.g = 0;
    if (count > 0) {
        int left = count;
        do {
            SaveRecord *rec = (SaveRecord *)next;
            char *name = 0;
            next += rec->size;
            if (rec->name >= 0)
                name = poolOffset + rec->name;
            if (filter && (!userFilterFunction || !userFilterFunction(name)))
                continue;
            int *tags = rec->tags;
            int i = 0;
            Point3 pos;
            pos.x = rec->x;
            pos.y = rec->y;
            pos.z = rec->z;
            for (; rec->tags[i]; i++) {
                if (!resolved)
                    tags[i] = tags[i] < 0 ? 0 : (int)(poolOffset + tags[i]);
            }
            GameObject *obj = createNamed(name, pos, rec->heading, (char **)tags);
            if (hasData && obj)
                obj->msg_load((char *)((int)(rec->tags + i) + 0x1F - 0x14 & ~7));
        } while (--left);
    }
    deleteQueued();
    return next - buf;
}
#endif

// Collects (up to max - 1 of) the objects of the run lists whose class is called `name`, zero-terminated.
void objectFindObjectByClass(char *name, GameObject **out, int max)
{
    int n = 0;
    __listNode *nd;
    for (ListSafeIterator it(&runList, objectIgnoreFlags); (nd = it.back); it.next()) {
        GameObject *o = (GameObject *)nd->object;
        if (strcmp(typeid(*o).name, name) == 0) {
            out[n++] = (GameObject *)nd->object;
            if (n == max - 1)
                goto done;
        }
    }
    for (int i = 0; i < 15; i++) {
        for (ListSafeIterator it(&mediumRunList[i], objectIgnoreFlags); (nd = it.back); it.next()) {
            GameObject *o = (GameObject *)nd->object;
            if (strcmp(typeid(*o).name, name) == 0) {
                out[n++] = (GameObject *)nd->object;
                if (n == max - 1)
                    goto done;
            }
        }
    }
    for (int i = 0; i < 60; i++) {
        for (ListSafeIterator it(&slowRunList[i], objectIgnoreFlags); it.back; it.next()) {
            __listNode *b = it.back;
            GameObject *o = (GameObject *)b->object;
            if (strcmp(typeid(*o).name, name) == 0) {
                out[n++] = (GameObject *)b->object;
                if (n == max - 1)
                    goto done;
            }
        }
    }
done:
    out[n] = 0;
}

void objectRemoveQuotations(char *s)
{
    char buf[512];
    if (*s == '"') {
        strcpy(buf, s + 1);
        if (strchr(buf, '"'))
            *strchr(buf, '"') = 0;
        strcpy(s, buf);
    }
}

GameObject *objectCreateByName(char *name, Point3 pos, short heading, char **tags)
{
    GameObject *obj = 0;
    if (userCreateByNameFunction) {
        obj = userCreateByNameFunction(name, pos, heading, tags);
        if (obj)
            obj->name = name;
    }
    return obj;
}

// Debug check that every object's grid node is a plausible pointer (RAM or scratchpad).
#define VALIDPTR(p) (((unsigned)(p) - 0x100000 <= 0x7F00000) || ((unsigned)(p) - 0x70000000 < 0x4001))

void objectCheckObject(GameObject *obj)
{
    if (!obj->list08.first)
        __assert(D_00461E50, 0x676, D_00461E60, ra);
    if (!VALIDPTR(obj->list08.first))
        __assert(D_00461E50, 0x677, D_00461E78, ra);
}

#ifdef NONMATCHING
// 10/15 aligned: retail copies the $ra register straight into `ra` (move v0,ra); __builtin_return_address(0) loads
// the saved copy from the stack instead, and that load is scheduled differently. Reading $ra directly needs inline
// asm, which is not allowed here.
void objectCheck()
{
    ra = (int)__builtin_return_address(0);
    objectIterateGrid(objectCheckObject);
    objectIterateRunLists(objectCheckObject);
}
#endif

void objectAddToDeleteList(GameObject *obj)
{
    if (obj->list04.first)
        listRemove(obj->list04.first);
    listOnewayLink(&deleteList, (ListHead *)obj, obj);
}

void objectAddToRunList(GameObject *obj)
{
    if (obj->list04.first)
        listRemove(obj->list04.first);
    listOnewayLink(&runList, &obj->list04, obj);
}

void objectProcessDeleteList()
{
    for (ListSafeIterator it(&deleteList, objectIgnoreFlags); it.back; it.next()) {
        GameObject *obj = (GameObject *)it.back->object;
        if (obj)
            delete obj;
    }
}

// analCompress's function-local `static short stepChange[2] = {-1, 2}` (retail data, no C++ name; a local static
// here is placed 0x4000 off by tools/place_data.py because its gp-relative reference has a named symbol).
extern short stepChange[2] asm("stepChange.1982");

// 1-bit delta coder (ADPCM-like): quantises each byte against an adaptive step, then run-length codes the
// "nonzero" flags (5-bit zero runs) and the sign bits (3-bit runs).
void CCompress::analCompress(BitBufferWriter *w, analState *s, unsigned char *buf, int n)
{
    static short stepTable[9] = {4, 6, 8, 12, 16, 24, 32, 48, 64};
    unsigned char code[n];
    int i;

    for (i = 0; i < n; i++) {
        int step = s->step;
        int sz = stepTable[step];
        int diff = buf[i] - s->value;
        int neg = 0;
        int q = diff / sz;
        if (q < 0) {
            q = -q;
            neg = 1;
        }
        q = q < 2 ? q : 1;
        if (neg) {
            s->value = netMaxInt(0, s->value - q * sz);
        } else {
            s->value = netMinInt(255, q * sz + s->value);
        }
        s->step = netClampInt(step + stepChange[q], 0, 8);
        code[i] = q | (neg << 1);
    }

    int mode = 0;
    int seen = 0;
    int j = 0;
    int zeros = 0;
    while (j < n) {
        unsigned char bit = code[j++] & 1;
        if (mode != 0) {
            w->put(bit, 1);
            mode++;
            if (bit)
                seen = 1;
            if (mode == 6) {
                if (seen) {
                    mode = 1;
                    seen = 0;
                } else {
                    mode = 0;
                }
            }
        } else if (bit) {
            w->put(zeros, 5);
            zeros = 0;
            mode = 1;
            seen = 0;
        } else {
            zeros++;
            if (zeros == 31) {
                w->put(31, 5);
                zeros = 0;
            }
        }
    }
    if (zeros != 0)
        w->put(zeros, 5);

    int k = 0;
    while (k < n && (unsigned char)(code[k] & 1) == 0)
        k++;
    if (k < n) {
        int cur = (code[k] >> 1) & 1;
        int run = 0;
        w->put(cur, 1);
        do {
            if (!(code[k] & 1)) {
                k++;
                continue;
            }
            int nb = (code[k] >> 1) & 1;
            if (nb != cur) {
                w->put(run, 3);
                cur = nb;
                run = 0;
            }
            run++;
            if (run == 7) {
                w->put(7, 3);
                run = 0;
            }
            k++;
        } while (k < n);
        if (run != 0)
            w->put(run, 3);
    }
}

// analDecompress's function-local `static short stepChange[2] = {-1, 2}` (see stepChange above).
extern short stepChangeD[2] asm("stepChange.1987");

#ifdef NONMATCHING
// Reads the "nonzero" flags (bit 0 of each code) written by analCompress's first pass.
static inline void analReadFlags(BitBufferReader *r, unsigned char *code, int total)
{
    int i = 0;
    int mode = 0;
    int seen = 0;

    while (i < total) {
        if (mode != 0) {
            code[i] = r->get(1);
            mode++;
            if (code[i++])
                seen = 1;
            if (mode == 6) {
                if (seen) {
                    mode = 1;
                    seen = 0;
                } else {
                    mode = 0;
                }
            }
        } else {
            int cnt = r->get(5);
            for (int j = 0; j < cnt; j++)
                code[i++] = 0;
            if (i == total)
                break;
            if (cnt != 31) {
                code[i++] = 1;
                mode = 1;
                seen = 0;
            }
        }
    }

}

// Reads the sign bits (bit 1) of the flagged codes.
static inline void analReadSigns(BitBufferReader *r, unsigned char *code, int total)
{
    int i = 0;
    while (i < total && (unsigned char)(code[i] & 1) == 0)
        i++;
    if (i < total) {
        int cur = r->get(1);
        do {
            int run = r->get(3);
            if (run != 0) {
                do {
                    code[i++] |= cur << 1;
                    while (i < total && (unsigned char)(code[i] & 1) == 0)
                        i++;
                } while (--run);
            }
            if (run != 7)
                cur = !cur;
        } while (i < total);
    }
}

// 65/271 identical (115 aligned), 0x428 vs 0x44c bytes: the three passes have the right shape; retail keeps copies of the
// n + pre bound in registers of their own and numbers the pass-1 locals (mode t4, seen t6, i t2) differently.
// Inverse of analCompress, then a smoothing filter (10 passes per sample) on the reconstructed value.
void CDecompress::analDecompress(BitBufferReader *r, analState *s, unsigned char *out, int n, int pre)
{
    static short stepTable[9] = {4, 6, 8, 12, 16, 24, 32, 48, 64};
    int total = n + pre;
    unsigned char code[total];
    int i;

    analReadFlags(r, code, total);
    analReadSigns(r, code, total);
    unsigned char *dst = out;
    for (i = pre; i < n + pre; i++) {
        unsigned char c = code[i];
        int step = s->step;
        int sz = stepTable[step];
        unsigned char q = c & 1;
        int v;
        if ((c >> 1) & 1)
            v = s->value - q * sz;
        else
            v = s->value + q * sz;
        v = netMaxInt(0, netMinInt(255, v));
        s->value = v;
        s->step = netClampInt(step + stepChangeD[q], 0, 8);
        float target = v;
        for (int k = 0; k < 10; k++) {
            float vel = s->vel;
            s->pos += vel;
            vel += (target - s->pos) * 0.05f;
            s->vel = vel * (1.0f - sqrtf(0.2f));
        }
        *dst++ = netMinInt(netMaxInt((int)s->pos, 0), 255);
    }
}
#endif

#include "netlobby.h"

extern const char D_004608F8[];     // "%d.%d.%d.%d"

// Broadcasts our presence while looking for peers, collects their addresses (sorted by first address byte) and starts
// the game when the host's start message arrives.
int netStartNetworkGameFrame()
{
    if (netBroadCastStart) {
        int port;
        sceInetAddress addr;
        sceInetAddress addr2;
        struct {
            int type;
            char data[0x1FC];
        } pkt;
        sceInetAddress from;
        NetPartnerBlob tmp;

        if ((drawFrameNm & 0x3F) == 0) {
            broadcastConnectionFlags = 0;
            port = 0xBD3D;
            memset(&addr, 0, sizeof(addr));
            addr.ip[3] = 0xC0;
            addr.ip[2] = 0xA8;
            addr.ip[1] = 1;
            addr.ip[0] = 0xFF;
            sceInetSendTo(cd_004F3E90, (int)g_net_buf, broadcastConnection, &port, 4, 0, &addr, 0xBB8, 1000);
        }
        if (nmPartners >= 2 || (pad.buttons & 0x40)) {
            port = 0xBD3E;
            broadcastConnectionFlags = 0;
            memset(&addr2, 0, sizeof(addr2));
            addr2.ip[3] = 0xC0;
            addr2.ip[2] = 0xA8;
            addr2.ip[1] = 1;
            addr2.ip[0] = 0xFF;
            for (int k = 0; k < 8; k++)
                sceInetSendTo(cd_004F3E90, (int)g_net_buf, broadcastConnection, &port, 4, 0, &addr2, 0xBB8, 1000);
        }
        broadcastConnectionFlags = 0;
        if (sceInetRecvFrom(cd_004F3E90, g_net_buf, broadcastConnection, &pkt, 0x200, &broadcastConnectionFlags, &from, &port, 0) >= 0) {
            if (pkt.type == 0xBD3D || pkt.type == 0xBD3E) {
                int n = 0;
                while (n < nmPartners) {
                    if (from.ip[0] == partners[n].ip[0] && from.ip[1] == partners[n].ip[1] &&
                        from.ip[2] == partners[n].ip[2] && from.ip[3] == partners[n].ip[3])
                        break;
                    n++;
                }
                if (n == nmPartners && n < 4) {
                    partners[n].ip[0] = from.ip[0];
                    partners[n].ip[1] = from.ip[1];
                    partners[n].ip[2] = from.ip[2];
                    partners[n].ip[3] = from.ip[3];
                    partners[n].port = port;
                    nmPartners = n + 1;
                    for (int j = n; j > 0; j--) {
                        if (partners[j - 1].ip[0] < partners[j].ip[0]) {
                            tmp = *(NetPartnerBlob *)&partners[j - 1];
                            *(NetPartnerBlob *)&partners[j - 1] = *(NetPartnerBlob *)&partners[j];
                            *(NetPartnerBlob *)&partners[j] = tmp;
                        }
                    }
                }
                if (pkt.type == 0xBD3E) {
                    char *names[4] = {"Toonces", "Edna", "Otis", "Gaylord"};
                    int cls[4] = {1, 1, 1, 1};
                    nmPlayers = nmPartners;
                    for (int i = 0; i < nmPlayers; i++)
                        playerInit(i, cls[i], names[i], -1, 0, -1, 0, 0);
                    strcpy(levelName, "vtest2");
                    return 1;
                }
            }
        }
        fontStart(defaultFont, 6, 0x80808080, -1);
        char buf[0xD0];
        for (int i = 0; i < nmPartners; i++) {
            sprintf(buf, D_004608F8, partners[i].ip[3], partners[i].ip[2], partners[i].ip[1], partners[i].ip[0]);
            fontPrintCentered(320, 50 + i * 20, buf, 10000);
        }
        fontEnd();
    }
    return 0;
}

extern const char D_004609B0[];     // "Net Launch buff"

#ifdef NONMATCHING
// 415/433 aligned, same size: only the schedule of the loads of the per-peer address copy differs (retail loads the
// byte at 0x10A of the launch info before the word at 0x128, we load the word first); the permuter's best is 40.
// Lessons: the PlayerGold locals run an inline InvSlot constructor (the clear loops), `char flags` (not unsigned
// char) avoids a redundant `andi 0xff` on the `flags & 1` tests, and the buttons copy needs a local `int *cfg`.
// Opens the sockets for the launch screen and fills in our own entry of launchPeers (and the other peers' addresses)
// from the launch info.
void netStartNetworkGameInit()
{
    nmPartners = 0;
    if (netBroadCastStart) {
        int cfg[16];

        memset(cfg, 0, 0x40);
        cfg[1] = 0xBB8;
        cfg[0] = 0;
        broadcastConnection = sceInetCreate(cd_004F3E90, g_net_buf, cfg);
        sceInetOpen(cd_004F3E90, g_net_buf, broadcastConnection, 0x3E8);
        partners[0].ip[0] = myaddr[4];
        partners[0].ip[1] = myaddr[5];
        partners[0].ip[2] = myaddr[6];
        partners[0].ip[3] = myaddr[7];
        partners[0].isLocal = 1;
        nmPartners = 1;
        for (int i = 0; i < 4; i++)
            partners[i].peerFrame = 1;
        return;
    }
    if (netGameLaunchInfo.flags & 2)
        MC_BuildPackedPlayer(playerSelectInfo, 0);
    if (netGameLaunchInfo.flags & 6) {
        PlayerGold tmp;
        PlayerGold *storage = MC_GetTempPlayerStorage(0);

        tmp = *storage;
        storage[netGameLaunchInfo.peerIndex] = tmp;
    }
    lnet_buf = (int)memAlloc(0x8000, (char *)D_004609B0);
    int cfg2[16];
    memset(cfg2, 0, 0x40);
    cfg2[1] = 0xBB8;
    cfg2[0] = 0;
    udpLaunchConnection = sceInetCreate(cd_004F3E90, g_net_buf, cfg2);
    sceInetOpen(cd_004F3E90, (void *)lnet_buf, udpLaunchConnection, 0x3E8);
    hostLaunchMask = -1;
    currentTime = 0;
    lastPingTime = 0;
    netNewLaunchMaybeQuit = 0;
    netNewLaunchMaybeLaunch = 0;
    hostForcedLaunch = 0;
    hostStartedWithoutMe = 0;
    netLaunchTimer = 0;
    netLaunchExpirationCount = 0;
    for (int i = 0; i < netGameLaunchInfo.numPeers; i++) {
        memset(&launchPeers[i], 0, sizeof(LaunchPeer));
        if (i != netGameLaunchInfo.peerIndex) {
            if (netGameLaunchInfo.peerIndex == netGameLaunchInfo.hostIndex ||
                (i < netGameLaunchInfo.peerIndex && netGameLaunchInfo.hostIndex != i))
                launchPeers[i].flags |= 1;
            launchPeers[i].state = 0;
        }
        launchPeers[i].addr0.ip[0] = netGameLaunchInfo.addrA[i][3];
        launchPeers[i].word30 = netGameLaunchInfo.word128[i];
        launchPeers[i].addr0.ip[1] = netGameLaunchInfo.addrA[i][2];
        launchPeers[i].addr0.ip[2] = netGameLaunchInfo.addrA[i][1];
        launchPeers[i].addr0.ip[3] = netGameLaunchInfo.addrA[i][0];
        launchPeers[i].addr2.ip[0] = netGameLaunchInfo.addrB[i][3];
        launchPeers[i].addr2.ip[1] = netGameLaunchInfo.addrB[i][2];
        launchPeers[i].addr2.ip[2] = netGameLaunchInfo.addrB[i][1];
        launchPeers[i].addr2.ip[3] = netGameLaunchInfo.addrB[i][0];
        launchPeers[i].word34 = netGameLaunchInfo.word138[i];
        *(AddrBlob *)&launchPeers[i].addr1 = *(AddrBlob *)&launchPeers[i].addr0;
        launchPeers[i].word38 = launchPeers[i].word30;
        launchPeers[i].id = i;
        launchPeers[i].f44 = 0;
        launchPeers[i].f64 = 0;
    }
    LaunchPeer *self = &launchPeers[netGameLaunchInfo.peerIndex];
    PlayerGold me;

    if (netGameLaunchInfo.flags & 1) {
        if (!(netGameLaunchInfo.flags & 6)) {
            PlayerGold *storage = MC_GetTempPlayerStorage(0);

            MC_ByteCopy(storage, MC_GetRamPlayerPtr(0), 0x5DB0);
            MC_GetTempPlayerStorage(0)->creature = 0;
        }
    }
    MC_ConvertTempPlayerToReal(0);
    me = player[0];
    strcpy(self->name, me.name);
    self->texIndex = me.texIndex;
    self->look[0] = me.look0;
    self->look[1] = me.look1;
    self->look[2] = me.look3;
    self->look[3] = me.look2;
    for (int i = 0; i < 4; i++)
        self->color[i] = me.color[i].v;
    self->level = me.level;
    self->gold = me.gold;
    int *cfg = (int *)&MC_GameConfig;
    for (int i = 0; i < 14; i++)
        self->buttons.w[i] = cfg[13 + i];
    if ((netGameLaunchInfo.flags & 1) && (netGameLaunchInfo.flags & 6))
        self->difficulty = gameDifficulty;
    if (isModem)
        self->packetSize = 0x200;
    else
        self->packetSize = 0x514;
    if ((netGameLaunchInfo.flags & 1) && !(netGameLaunchInfo.flags & 6))
        compressSize = MC_NetPack();
    else
        compressSize = -1;
    if ((netGameLaunchInfo.flags & 2))
        self->dataSize = 0x29;
    else if ((netGameLaunchInfo.flags & 4))
        self->dataSize = 0x5DB0;
    else if ((netGameLaunchInfo.flags & 1))
        self->dataSize = compressSize;
}
#endif

extern const char D_00460A60[];     // "b_bm.tex"
extern const char D_00460A70[];     // "b_bf.tex"
extern const char D_00460A80[];     // "b_wem.tex"
extern const char D_00460A90[];     // "b_wef.tex"
extern const char D_00460AA0[];     // "b_hem.tex"
extern const char D_00460AB0[];     // "b_hef.tex"
extern const char D_00460AC0[];     // "b_em.tex"
extern const char D_00460AD0[];     // "b_ef.tex"
extern const char D_00460AE0[];     // "b_dem.tex"
extern const char D_00460AF0[];     // "b_def.tex"
extern const char D_00460B00[];     // "netLaunchStartedWithoutMe"
extern const char D_00460B20[];     // "netLaunchNoHost"
extern const char D_00460B30[];     // "netLaunchHost"
extern const char D_00460B40[];     // "netLaunchOther"
extern const char D_00460B50[];     // "netLaunchLevel"
extern const char D_00460B60[];     // "netLaunchGold"
extern const char D_00460B70[];     // "netLaunchReady"
extern const char D_00460B80[];     // "netLaunchContacting"
extern const char D_00460B98[];     // "netLaunchTransfer"
extern const char D_00460BB0[];     // "netLaunchError"
extern const char D_00460BC0[];     // "dev fail=%d\n"
extern const char D_00460BD0[];     // "netLaunchStarting"
extern const char D_00460BE8[];     // "netLaunchHostPrompt"
extern const char D_00460C00[];     // "MemcardBack"
extern const char D_00460C10[];     // "netLaunchTitle"
extern const char D_00483900[];     // "hud.lmp"
extern const char D_00483908[];     // "..."
extern const char D_00483910[];     // "%d"

#ifdef NONMATCHING
// 468/502 aligned, same size. Left: the loop head schedules `baseX` (spilled to the stack) before the peer address
// (retail computes launchPeers + i * 0xFC first), `ready` lands in a0 instead of a1, and the dev-fail test indexes
// from launchPeers + 0x10 with a 0xD0 offset (retail) instead of launchPeers with 0xE0.
// Draws the launch lobby: one card per peer (name, level, gold, status) and the footer prompt.
void showNetPlayerStatus()
{
    int baseX;
    int ready = 0;
    if (hostStartedWithoutMe) {
        fontStart(smallFont, 6, 0x80425D5F, -1);
        fontPrintWrapCenteredu(320, 200, textGetString((char *)D_00460B00), 400, -100, 580, 21);
        fontEnd();
    } else if (netLaunchExpirationCount >= 0xA8D) {
        fontStart(smallFont, 6, 0x80425D5F, -1);
        fontPrintWrapCenteredu(320, 200, textGetString((char *)D_00460B20), 400, -100, 580, 21);
        fontEnd();
    } else {
        static char *texStrings[10] = {
            (char *)D_00460A60, (char *)D_00460A70, (char *)D_00460A80, (char *)D_00460A90, (char *)D_00460AA0,
            (char *)D_00460AB0, (char *)D_00460AC0, (char *)D_00460AD0, (char *)D_00460AE0, (char *)D_00460AF0};
        baseX = 0x153 - netGameLaunchInfo.numPeers * 74;
        for (int i = 0; i < netGameLaunchInfo.numPeers; i++) {
            char buf[0x80];
            unsigned short ubuf[128];
            LaunchPeer *peer = &launchPeers[i];
            int x = i * 148 + baseX;
            int cx = x + 0x36;
            fontStart(smallFont, 6, 0x80425D5F, -1);
            if (i == 0) {
                fontPrintCenteredu(cx, 0x46, textGetString((char *)D_00460B30), 1000000);
            } else {
                usprintf(ubuf, textGetString((char *)D_00460B40), (float)(i + 1), 0, 0, 0, 0, 0, 0, 0);
                fontPrintCenteredu(cx, 0x46, ubuf, 1000000);
            }
            fontEnd();
            textureDrawBorder(x, 100, 110, 108, 6, 0x80808080, 0, 1, 0);
            if (peer->state != 0 || netGameLaunchInfo.peerIndex == i) {
                _texture *tex = (_texture *)lumpFindResource((char *)D_00483900, texStrings[peer->texIndex]);
                textureDrawColor(tex, x + 4, 0x68, 6, 0x80808080);
                fontStart(smallFont, 6, 0x80808080, -1);
                sprintf(buf, peer->name);
                while ((int)strlen(buf) >= 12)
                    buf[strlen(buf) - 1] = 0;
                if (strlen(buf) != strlen(peer->name))
                    strcat(buf, D_00483908);
                fontColor(0x80425D5F, -1, 0);
                fontPrintCentered(cx, 0xD3, buf, 10000);
                fontPrintCenteredu(cx, 0xF5, textGetString((char *)D_00460B50), 1000000);
                fontColor(0x80404040, -1, 0);
                sprintf(buf, D_00483910, peer->level);
                fontPrintCentered(cx, 0x106, buf, 10000);
                fontColor(0x80425D5F, -1, 0);
                fontPrintCenteredu(cx, 0x117, textGetString((char *)D_00460B60), 1000000);
                fontColor(0x80404040, -1, 0);
                sprintf(buf, D_00483910, peer->gold);
                fontPrintCentered(cx, 0x128, buf, 10000);
                fontEnd();
            }
            fontStart(smallFont, 6, 0x80808080, -1);
            if (netGameLaunchInfo.peerIndex == i) {
                ustrcpy(ubuf, textGetString((char *)D_00460B70));
                fontColor(0x80204020, -1, 0);
            } else {
                fontColor(0x800000FF, -1, 0);
                switch (launchPeers[i].state) {
                case 0:
                    ustrcpy(ubuf, textGetString((char *)D_00460B80));
                    fontColor(0x80202040, -1, 0);
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                    usprintf(ubuf, textGetString((char *)D_00460B98),
                             (float)peer->xferDone / (float)peer->xferTotal * 100.0f, 0, 0, 0, 0, 0, 0, 0);
                    fontColor(0x80004040, -1, 0);
                    break;
                case 7:
                case 8:
                    ustrcpy(ubuf, textGetString((char *)D_00460B70));
                    fontColor(0x80204020, -1, 0);
                    if (netGameLaunchInfo.peerIndex == netGameLaunchInfo.hostIndex)
                        ready++;
                    break;
                case 9:
                    ustrcpy(ubuf, textGetString((char *)D_00460BB0));
                    fontColor(0x800000C4, -1, 0);
                    break;
                }
            }
            fontPrintCenteredu(cx, 0x14A, ubuf, 1000000);
            if (MC_Debug && i != netGameLaunchInfo.peerIndex &&
                (launchPeers[netGameLaunchInfo.peerIndex].devFail[i] || launchPeers[i].devFail[netGameLaunchInfo.peerIndex])) {
                fontColor(0x80000060, -1, 0);
                sprintf(buf, D_00460BC0, launchPeers[netGameLaunchInfo.peerIndex].devFail[i]);
                fontPrintCentered(cx, 0x15B, buf, 10000);
            }
            fontEnd();
        }
    }
    if (netLaunchTimer) {
        usprintf(hudFooterUni, textGetString((char *)D_00460BD0), (float)padBackButtonFontChar, 0, 0, 0, 0, 0, 0, 0);
    } else if (ready) {
        usprintf(hudFooterUni, textGetString((char *)D_00460BE8), (float)padAcceptButtonFontChar,
                 (float)padBackButtonFontChar, 0, 0, 0, 0, 0, 0);
    } else {
        usprintf(hudFooterUni, textGetString((char *)D_00460C00), (float)padBackButtonFontChar, 0, 0, 0, 0, 0, 0, 0);
    }
    hudShowMsg(textGetString((char *)D_00460C10), 0, hudFooterUni, 128, 0x260 - (4 - netGameLaunchInfo.numPeers) * 74, 0x11C);
}
#endif
