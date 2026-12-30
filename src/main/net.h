// Network layer shared declarations (the net* functions of main/GameObject).
#ifndef NET_H
#define NET_H

#include "creature.h"

// One slot of the global `player[]` array (size 0x5DB0); only the fields used so far.
struct InvSlot {                // 0x48 bytes: an inventory item (only the fields its constructor sets)
    item::itemTableEntry *entry;    // 0x00
    short quantity;             // 0x04
    char pad06[0x10 - 6];
    short a[4];                 // 0x10
    short b[4];                 // 0x18
    signed char f20;            // 0x20
    signed char f21;            // 0x21
    char pad22[2];
    struct Mod {
        short v;
        char pad[6];
    } mod[4];                   // 0x24
    char pad44[4];

    InvSlot()
    {
        for (int i = 3; i >= 0; i--)
            mod[i].v = -1;
        f20 = -1;
        f21 = -1;
        for (int i = 0; i < 4; i++) {
            a[i] = 0;
            b[i] = 0;
        }
    }
};

struct questStruct {            // an entry of the quest log: its name, then its text
    char name[0x20];            // 0x00
    char text[0x20];            // 0x20
};

struct PlayerGold {
    char name[0x20];            // 0x00
    unsigned char look0;        // 0x20
    unsigned char look1;        // 0x21
    unsigned char look2;        // 0x22
    unsigned char look3;        // 0x23
    char savedLevel[0x20];      // 0x24: the level the character was saved in (the recall spell returns there)
    Point3 savedPos;            // 0x44: and where in it
    int charClass;              // 0x50: 4 = the class the named-item drops favour (see item::createNamedRandom)
    int texIndex;               // 0x54: which armour texture set the character wears (read as a word)
    char takenLevel;            // 0x58: the level whose points have been given out; behind `level` while a level-up waits (statsInit counts it up)
    signed char level;          // 0x59
    char pad05A[0x5C - 0x5A];
    int experience;             // 0x5C: against experienceTable (StatExperience)
    char pad060[0x78 - 0x60];
    int baseAttr[4];            // 0x78: the attributes before the gear (inventoryAdjustAbility raises them)
    char pad088[0x90 - 0x88];
    int attr[4];                // 0x90: attributes; half of [2] goes into the armour total (recomputePaperDollModifiers)
    char pad0A0[0xA8 - 0xA0];
    char f0A8;                  // 0xA8: playerInit sets it to 0xAA, as 0xE7 and 0x5DAE
    char pad0A9[0xAC - 0xA9];
    float hp;                   // 0xAC
    struct HpPair {
        union {
            float maxHp;        // 0xB0
            int maxHpBits;      // retail reads maxHp behind stores to int fields (0x1A1AA0 behind 0x1A1A90), as for a union
        };
        float healthPool;       // 0xB4: health still to be given back (by a potion), at healthPoolStep per frame
    };
    HpPair hpv __attribute__((aligned(8)));
    float healthPoolStep;       // 0xB8
    float energyPoolStep;       // 0xBC: energy.pool is paid out at this rate per frame
    struct Energy {             // 0xC0
        signed char perLevel;   // 0xC0: the class's energy per level (playerRecomputeAbilityModifiers)
        char pad01[3];
        float current;          // 0xC4: what spells and special attacks cost
        float max;              // 0xC8
        float pool;             // 0xCC: energy still to be given back, at poolStep per frame
    } energy;
    int attack;                 // 0xD0: the attack rating (playerRecomputeDamage)
    int damageMin;              // 0xD4: the damage the player does (playerRecomputeDamage)
    int damageMax;              // 0xD8
    int f0DC;                   // 0xDC
    float stunResistance;       // 0xE0: the gear's attribute 30 ("stunresistance" in item::create) / 100: how much less often a hit stuns him
    char f0E4;                  // 0xE4
    char f0E5;                  // 0xE5
    char f0E6;                  // 0xE6
    char f0E7;                  // 0xE7

    int gold;                   // 0xE8
    int skillPoints;            // 0xEC: points left to spend on feats and skills
    unsigned char abilityPoints;    // 0xF0: points left to spend on the attributes
    signed char statsPlayer;    // 0xF1: whose stats screen he sees (his own number), -1 for none
    char pointsSpent;           // 0xF2: 0 while points of a level-up are to be given out (stats screen), 1 when the last is spent
    signed char featRank[64];   // 0xF3: the rank of each feat of the class's skill tree (negative = not learned)
    char pad133;
    struct Carry {              // 0x134
        float weight;           // 0x134: carried weight
        float maxWeight;        // 0x138: what can be carried
    } carry;
    char pad13C[0x140 - 0x13C];
    long long learnedFeats;     // 0x140: the feats whose one-off bonus was given (givePlayerFeat)
    struct InventoryPage {      // 0x1208 bytes each: the items, then how many are in use
#ifdef PLAYER_ITEMS                     // convertpointerstoindiciesfn.cpp, convertindiciestopointers.cpp: 8-byte aligned, as in retail
        item::description slots[64];
#else
        InvSlot slots[64];
#endif
        int used;
        int pad;
    } pages[3];                 // 0x148

    // playerGetPotionsLeft reads a slot through a view that starts 8 bytes before the item (0x140 + 0x1208 * page,
    // 0x48 bytes each), which keeps the +8 in the load offsets instead of folding it into the base register.
    struct InvEntry {
        char pad00[8];
        item::itemTableEntry *entry;    // 0x08
        short quantity;                 // 0x0C
        char pad0E[0x3A];
    };
    InvEntry *invEntries(int page) { return (InvEntry *)((char *)this + 0x140 + page * 0x1208); }
    char pad3760[0x4560 - 0x3760];
    float f4560;                // 0x4560: not an int: playerInit clears it before the pointer behind it (0x1A1990)
    char pad4564[0x4568 - 0x4564];
    questStruct quests[64];     // 0x4568: the quest log of the character
    int questCount;             // 0x5568: how many quests are in the log
    int f556C;                  // 0x556C: playerInit sets it to -1
    Creature *creature;         // 0x5570
    int f5574[5];               // 0x5574: cleared when the player's object is destroyed
    item::description *equipped[16];    // 0x5588: the worn and held items; [2] is the weapon (a bow, weaponKind 4, stops blocking),
                                        // footFallSound reads the flags of [4], else of [10]
    item::description *weaponSets[4];   // 0x55C8: the held items of each weapon set, indexed by weaponSet
    struct SkillSlot {          // 0x68 bytes each: a special attack the player has learned
        char name[0x20];        // 0x00: "newstyle"
        short skill;            // 0x20: index into skills[], -1 = free
        short cooldown;         // 0x22: frames before the next cast (Player::castDelay)
        char active;            // 0x24
#ifdef PLAYER_RUN
        signed char kind;       // 0x25: the low byte of the skill's f08
#else
        unsigned char kind;     // 0x25: the low byte of the skill's f08
#endif
        short damageMin;        // 0x26: of the shot it gives
        short damageMax;        // 0x28
        char pad2A[2];
        float energyCost;       // 0x2C: what a cast takes; 999: it can only be cast with full energy
        short haloColor[4];     // 0x30: of the halo round the caster
        short lightColor[4];    // 0x38: of the light he gives while he casts
        float lightInc;         // 0x40: how fast that light grows
        char pad44[4];
        long long feat;         // 0x48: the feat that gives the slot (the rows of givePlayerFeat's table)
        int f50[4];             // 0x50
        int f60;                // 0x60
        char pad64[4];
    } skillSlots[15];           // 0x55D8
    int figureYaw;              // 0x5BF0: how far his figure on the inventory screen is turned (right stick)
#ifdef PLAYER_RUN
    float blockTime;            // 0x5BF4: seconds, counted down while the player blocks
#else
    float f5BF4;                // 0x5BF4
#endif
#ifdef PLAYER_RUN                        // playerrun.cpp
    short spellHand;            // 0x5BF8: which of the two quick spells was asked for last
    char pad5BFA[2];
#else
    char pad5BF8[0x5BFC - 0x5BF8];
#endif
    int quickSpellStep;         // 0x5BFC: -1 / 1 when a quick-spell button asked for the previous / next spell
    int f5C00;                  // 0x5C00
    int f5C04;                  // 0x5C04
    int quickSpellScroll;       // 0x5C08: how far the quick spell menu has been scrolled
    float quickSpellShown;      // 0x5C0C: frames the quick spell menu stays up
    int quickSpellFade;         // 0x5C10: what the menu's alpha changes by, in fours: 4 fading in, -1 fading out
    signed char weaponSet;      // 0x5C14: which weapon set is active
    signed char weaponToggle;   // 0x5C15: the weapon set is to be changed (set by the toggle button, cleared in states 8 and 11)
    char f5C16;                 // 0x5C16
    char pad5C17;
    int spellButtons;           // 0x5C18: the pad buttons that hold a special attack
    union {
        struct {
            char f5C1C;         // 0x5C1C
            char f5C1D;         // 0x5C1D
        };
        signed char quickSpell[2];  // 0x5C1C: the two quick spells
    };
    signed char animSet;        // 0x5C1E: which group of 13 animations the player uses (the weapon style)
    char pad5C1F;
    struct WeaponEffect {       // the weapon effect state of a hand (0x40 bytes)
        char pad00[0x3D];
        signed char hitKind;    // 0x3D: how the last hit landed (0 normal, 1-3 on a stunned, frozen or held enemy)
        signed char phase;      // 0x3E: 5 after an attack
        char pad3F;
    } weaponEffect[2];          // 0x5C20: the main hand, then the off hand
    struct SkillRank {          // the learned skills end with an id of -1
        short id;
        short rank;
    } skills[64];               // 0x5CA0
#ifdef PLAYER_RUN
    struct Blank {              // 0x5DA0: frames left
        unsigned char f00;      // when it ends, the bit 0x400000 of the player's flags goes
        unsigned char f01;
        unsigned short f02;
        char pad04[12];
    } blank;
#else
    unsigned char busyCountdown; // 0x5DA0: frames the controls stay blanked after he left a menu; the name is that of retail's debug text ("Set player %d to busy=%d, countdown=%d")
    char f5DA1[0x5DB0 - 0x5DA1];    // 0x5DA1: playerInit sets the byte at 0x5DAE to 0xAA
#endif
};

extern "C" void *memset(void *dst, int c, unsigned int n);

// Compression state of a control packet (0x4C bytes): four channels with a scale of 128, then three words.
// (the constructor clears 16 bytes at 0x40, as retail does)
inline int netMinInt(int a, int b) { return a < b ? a : b; }
inline int netMaxInt(int a, int b) { return a > b ? a : b; }
inline int netClampInt(int v, int lo, int hi) { return netMinInt(hi, netMaxInt(lo, v)); }

// Bit stream read from big-endian 16-bit words (position in bits).
class BitBufferReader {
public:
    unsigned short *data;       // 0x0
    int pos;                    // 0x4: bit position

    // The next n bits (n >= 1).
    inline unsigned get(int n)
    {
        int idx = pos >> 4;
        int sh = pos & 15;
        pos += n;
        unsigned w = (data[idx] << 16) | data[idx + 1];
#ifdef NETPARTNER_HISTORY
        w <<= sh;
        w >>= 32 - n;
        return w;
#else
        return (w << sh) >> (32 - n);
#endif
    }
#ifdef NETPARTNER_HISTORY
    // The same with a sign.
    inline int getSigned(int n)
    {
        int idx = pos >> 4;
        int sh = pos & 15;
        pos += n;
        unsigned w = (data[idx] << 16) | data[idx + 1];
        return (int)(w << sh) >> (32 - n);
    }
#endif
};

// Big-endian-style bit stream written as 16-bit words (position in bits).
class BitBufferWriter {
public:
    unsigned short *data;       // 0x0
    int pos;                    // 0x4: bit position

    // Append the low n bits of v (n <= 16).
    inline void put(unsigned v, int n)
    {
        v &= (1 << n) - 1;
        v <<= 16 - n;
        int idx = pos >> 4;
        int sh = pos & 15;
        data[idx] |= v >> sh;
        data[idx + 1] = v << (16 - sh);
        pos += n;
    }
};

class CCompress {
public:
    // Adaptive 1-bit delta coder state.
    struct analState {
        int step;               // 0x0: index into the step table
        int value;              // 0x4: predicted sample
    };
    void analCompress(BitBufferWriter *w, analState *s, unsigned char *buf, int n);
    struct Channel {
        int a, b;
        float scale;
        int c;
    };
    Channel ch[4];              // 0x00
#ifdef NETPARTNER_HISTORY                // sendcontrol.cpp
    short f40;                  // the camera's direction in the last frame
    short yaw;                  // 0x42: what the other side takes it for
    short yawStep;              // 0x44
    int f48;                    // 0x48: how many frames so far
    void compress(BitBufferWriter *w, struct PadFrame *in, int n);
#else
    int f40, f44;
    int f48;                    // 0x48: how many frames so far
#endif
    CCompress();
};

#ifdef NETPARTNER_HISTORY                // receivecontrol.cpp
// The controller of a player in one frame.
struct PadFrame {
    unsigned short buttons;     // 0x0
    unsigned char leftX;        // 0x2
    unsigned char leftY;        // 0x3
    unsigned char rightX;       // 0x4
    unsigned char rightY;       // 0x5
    int yaw;                    // 0x8: of the camera; bit 0 is a flag of its own
};

// A summary of a frame, to see whether the computers still agree.
struct statePacket {
    int active;                 // 0x0: the frame
    int pad04;
    int frame;                  // 0x8
};

// The decompressor of the controllers.
class CDecompress {
public:
    struct analState {
        int step;               // 0x0
        int value;              // 0x4
        float pos;              // 0x8
        float vel;              // 0xC
    };
    analState state[4];         // 0x00
    short f40;
    short yaw;                  // 0x42
    short yawStep;              // 0x44
    int frames;                 // 0x48
    void analDecompress(BitBufferReader *r, analState *s, unsigned char *out, int n, int pre);
    void decompress(BitBufferReader *r, PadFrame *out, int n, int skip);
};
#endif

struct NetPartner {
    unsigned char ip[4];        // 0x0000: address bytes
    int port;                   // 0x0004
    char pad008[8];
#ifdef NETPARTNER_HISTORY
    CDecompress decompressor;   // 0x0010
#else
    CCompress comp0;            // 0x0010
#endif
#ifdef NETPARTNER_HISTORY
    int compressedFrame;        // 0x005C: how far his compressor has come
#else
    char pad05C[4];
#endif
    CCompress comp1;            // 0x0060
#ifdef NETPARTNER_HISTORY
    struct Frame {
        int frame;
        PadFrame state;
        int offset;             // where in sendBuf the messages of the frame are
        int length;
    } history[256];             // 0x00AC
    statePacket states[256];    // 0x18AC
#else
    char pad0AC[0x24AC - 0xAC];
#endif
    unsigned char sendBuf[0x2000];  // 0x24AC: ring buffer of outgoing messages (id, length, bytes)
    int sendHead;               // 0x44AC: write position in sendBuf
#ifdef NETPARTNER_HISTORY
    int messageHead;            // 0x44B0: how far his messages have been read
    struct { int buttons, heldFrames; } padState;   // 0x44B4: padStateData of his controller
#else
    char pad44B0[0x44BC - 0x44B0];
#endif
    int lastFrame;              // 0x44BC: up to which frame his controller is known
    int peerFrame;              // 0x44C0: last frame the partner reported
#ifdef NETPARTNER_HISTORY
    int lead;                   // 0x44C4: how far he runs ahead of his true frame
    int trueFrame;              // 0x44C8: his trueNetFrameNm, as his last packet told
    int silentFrames;           // 0x44CC: steps since he was heard; above 900 he is thrown out
#else
    char pad44C4[0x44D0 - 0x44C4];
#endif
#ifdef NETPARTNER_LINK                   // netsendpacket.cpp and receivepackets.cpp: how the partner is reached, a part of its own
    struct Link {
        int contact;            // 0x44D0
        char isLocal;           // 0x44D4
        char disconnected;      // 0x44D5
        char kicked;            // 0x44D6: 1 he is being thrown out, 2 all others know
        char outOfSync;         // 0x44D7: a state of his did not agree with ours; nothing more is taken from him
        int kickFrame;          // 0x44D8: the frame in which he leaves the game, -1 not known yet
        int kickNotice;         // 0x44DC: counts the 120 steps in which he is told so (packet 0xBD43)
    } link;
#else
    int contact;                // 0x44D0
    char isLocal;               // 0x44D4
    char disconnected;          // 0x44D5
    char kicked;                // 0x44D6: 1 he is being thrown out, 2 all others know
    char outOfSync;             // 0x44D7: a state of his did not agree with ours; nothing more is taken from him
    int kickFrame;              // 0x44D8: the frame in which he leaves the game, -1 not known yet
    int kickNotice;             // 0x44DC: counts the 120 steps in which he is told so (packet 0xBD43)
#endif
};

struct KickState {
    int active;
#ifdef NETPARTNER_HISTORY
    char confirmed[4];          // 0x4: per player
#else
    int pad04;
#endif
};

enum PadBlankMode {
    BLANK_BUTTONS,
    BLANK_ALL                   // the sticks too
};

struct PadBlank {
    int maxValue;               // 0x0
    int buttons;                // 0x4
    PadBlankMode blank;         // 0x8
};

// A Creature that is a player character (flags & 0x40); the subclass adds its slot number.
class PlayerCreature : public Creature {
public:
    int playerIndex;            // 0x3C0
};

class Camera {
public:
    char pad00[0x34];
    int f34;                    // 0x34: 1 = the camera follows the players
    Camera();
    short GetYaw();
    short GetPitch();
    void Update();
    void Pop();
    void Push();
    int GetSaveFootPrint();     // the size of the camera's part of a saved game
    void SetMode(int mode);
    void SetCutWasActive();
    void ChangeNetCam(int toggle);
    int GetTargetNum();         // the player the camera is following
#ifdef CAMERA_METHODS
    // Only for the files that call them (loadramslot, updateramslot, movecamera): seen by every file, these names shift
    // playerGetPotionsLeft in player.cpp by 8 bytes (header fragility, docs/matching-notes.md).
    int Save(char *);           // writes the camera's part of a saved game, returns its size
    int Load(char *);
    void SetYaw(int);
    float GetZoomDistance();
    void SetZoomDistance(float);
    int GetToggle();
    void SetNoTargetUpdates(int);
    void SetPitch(int);
    void BuildMatrix(float, float, float, Point3 *);
    void StartDialogSwoop(GameObject *, int);
#endif
#ifdef CAMERA_SWOOP                     // playsoundfordlg.cpp
    int AdvanceDialogSwoop(int step, float *progress);
#endif
#ifdef CAMERA_RESET                     // gameloop.cpp
    void Reset(int a, int b);
#endif
#ifdef CAMERA_MODE                      // playerselectiontask.cpp
    int GetMode();
#endif
};

typedef void (*NetHandler)(unsigned char *, int);

extern KickState kickState;


extern PlayerGold player[];
struct playerStruct : PlayerGold {};    // PlayerGold under the name retail's mangled functions give it
extern int nmPlayers;
extern char netNetworkMode;
extern int nmPartners;
extern NetPartner partners[];
extern PadBlank padBlank[];
extern char totallyDisconnected;
extern Camera *gameCam;
extern short netCameraYaw[4];
extern Creature *localPredictedPlayer;
extern NetHandler msgHandler[16];
extern NetHandler pktHandler[4];

inline CCompress::CCompress()
{
    memset(&ch[0], 0, sizeof(Channel));
    memset(&ch[1], 0, sizeof(Channel));
    memset(&ch[2], 0, sizeof(Channel));
    memset(&ch[3], 0, sizeof(Channel));
    memset(&f40, 0, 16);
    f48 = 0;
    ch[0].scale = 128.0f;
    ch[1].scale = 128.0f;
    ch[2].scale = 128.0f;
    ch[3].scale = 128.0f;
}

#ifndef NETPARTNER_HISTORY
struct statePacket {
    int active;                 // 0x0
    int pad04;
    int frame;                  // 0x8
};
#endif

struct sceInetAddress {
    int family;                 // 0x00
    unsigned char ip[4];        // 0x04
    char pad08[8];
};
struct LaunchInfo {
    char flags;        // 0x00: 1 = host, 2/4 = joining
    char pad001[3];
    signed char numPeers;       // 0x04
    signed char hostIndex;      // 0x05
    signed char peerIndex;      // 0x06
    char pad007[0x107 - 7];
    unsigned char addrA[4][4];  // 0x107: per peer, the address bytes in reverse order
    unsigned char addrB[4][4];  // 0x117
    char pad127;
    int word128[4];             // 0x128
    int word138[4];             // 0x138
    char pad148[0x200 - 0x148];
};
struct AddrBlob {
    char b[16];
};
struct ButtonBlock {            // the controller configuration a peer announces
    int w[14];
};
struct LaunchPeer {
#ifdef LAUNCHPEER_ALL
    AddrBlob addr0;             // 0x00: the address bytes from 4 on
#else
    sceInetAddress addr0;       // 0x00
#endif
#ifdef LAUNCHPEER_INFO                   // shownetplayerstatus.cpp: all the rest is a part of its own
    struct Info {
#endif
    sceInetAddress addr1;       // 0x10
    sceInetAddress addr2;       // 0x20
    int word30;                 // 0x30
    int word34;                 // 0x34
    int word38;                 // 0x38
#ifdef LAUNCHPEER_ALL                    // netdonewlaunch.cpp
    int left;                   // 0x3C: how much of the character is still to come or to go
    int id;                     // 0x40
    int f44;                    // 0x44
    int sentTag;                // 0x48: checksum and number of the part that was sent last
    int sentLength;             // 0x4C
    int unheard;                // 0x50: pings without an answer
    int f54;                    // 0x54
    float since;                // 0x58: when the state was last changed
#else
    char pad03C[4];
    int id;                     // 0x40
    int f44;                    // 0x44
    char pad048[0x5C - 0x48];
#endif
    signed char state;          // 0x5C: 0 = contacting, 1..6 = transfer, 7/8 = ready, 9 = error
#ifdef LAUNCHPEER_ALL
    signed char flags;          // 0x5D: bit 0 set for the peers that join before us
#else
    unsigned char flags;        // 0x5D: bit 0 set for the peers that join before us
#endif
#ifdef LAUNCHPEER_ALL
    char pad05E[2];
    char *data;                 // 0x60: where the character comes to or from
#else
    char pad05E[0x64 - 0x5E];
#endif
    char f64;                   // 0x64
    char pad065[0x68 - 0x65];
#ifdef LAUNCHPEER_ALL                    // the part that each computer tells the others
    struct About {
#endif
    char name[0x20];            // 0x68
    signed char texIndex;       // 0x88
    unsigned char look[4];      // 0x89
    unsigned char color[4];     // 0x8D
    char pad091[0x94 - 0x91];
    int gold;                   // 0x94
    int level;                  // 0x98
    int difficulty;             // 0x9C
    int dataSize;               // 0xA0
    ButtonBlock buttons;        // 0xA4
    int packetSize;             // 0xDC
    int devFail[4];             // 0xE0
#ifdef LAUNCHPEER_ALL
    } about;
#endif
#ifdef LAUNCHPEER_ALL
    short part;                 // 0xF0: the number of the next part
    short padF2;
#else
    int padF0;
#endif
    int xferDone;               // 0xF4
    int xferTotal;              // 0xF8
#ifdef LAUNCHPEER_INFO
    } info;
#endif
};
struct PeerPacket {
    int peer;
    int word1;
    int word2;
    char data[500];
};

extern int trueNetFrameNm;
extern int sentStatePacketFrameNm;
extern int localNetFrameNm;
extern unsigned int syncRandState;
extern int noAdvanceTime;
extern int derivedFrameNm;
extern unsigned char myaddr[];
extern char MC_Debug;
extern int megatileSeed;
extern int megatileRot;
extern unsigned int eRandState;
extern LaunchInfo netGameLaunchInfo;
extern LaunchPeer launchPeers[];
extern char cd_004F3E90[];
extern int lnet_buf;
extern int udpLaunchConnection;
extern char g_net_buf[];
extern int broadcastConnection;
extern int broadcastConnectionFlags;

extern char netKickedOut;

void sendControlPacket(int, int, int, int, int, CCompress &, bool);
void receiveControlPacket(int *, int, bool);
extern "C" int sceInetRecvFrom(char *, char *, int, void *, int, int *, void *, void *, int);
void receivePackets();
void netFree(bool downInterface);
void netInit();

#ifndef NETPARTNER_HISTORY
// The decompressor keeps the same state as the compressor.
class CDecompress : public CCompress {
#ifdef NONMATCHING
public:
    // Decoder state: the delta coder's (step, value) plus a smoothing filter's position and velocity.
    struct analState {
        int step;               // 0x0
        int value;              // 0x4
        float pos;              // 0x8
        float vel;              // 0xC
    };
    void analDecompress(BitBufferReader *r, analState *s, unsigned char *out, int n, int pre);
#endif
};
#endif

extern CCompress compImmediateCompressor;
extern CDecompress compImmediateDecompressor;
extern CCompress compLocalCompressor;
extern CDecompress compLocalDecompressor;
extern int localNetSentFrameNm;
extern int netTrouble;
extern int logChecksum;
extern int msgBufferSent;
#ifdef LAUNCHPEER_ALL
extern float currentTime;
extern float lastPingTime;
#else
extern int currentTime;
extern int lastPingTime;
#endif
extern char isModem;
extern char netLocalPadState[0x20];
extern char localPlayerPadState[8];
extern "C" void sceSifMInitRpc(int);
extern "C" int sceSifSearchModuleByName(const char *);
extern "C" int sceLibnetInitialize(char *, int, int, int);
extern "C" int sceInetGetInterfaceList(char *, char *, int *, int);
extern "C" int sceInetInterfaceControl(char *, char *, int, int, unsigned char *, int);
extern char netInitState;
extern char netInterfaceIsUp;
extern char netNmPartners;
extern "C" int sceInetClose(char *, char *, int, int);
extern "C" int sceInetCtlDownInterface(char *, char *, int);
extern "C" int sceLibnetTerminate(char *);

extern "C" void *memcpy(void *dst, const void *src, unsigned int n);
extern "C" unsigned int strlen(const char *s);
extern "C" int sprintf(char *dst, const char *fmt, ...);
extern "C" int sceInetSendTo(char *, int, int, void *, int, int *, sceInetAddress *, int, int);

void worldPlotRouteSetEnable(int on);
void hudSetInfoMessage(unsigned short *text, int time, int a, char b);
void engineSetScreenColor(int r, int g, int b, int a);

int netPlayerIsLocal(int player);
int getChecksum(char *buf, int len);

#endif
