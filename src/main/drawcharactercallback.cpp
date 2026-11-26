// Unit main/drawCharacterCallBack.
#include "player.h"
#include "netlobby.h"
#include "world.h"

void playerRecallSpell();
void playerCheckRecallHotKey();
extern "C" int sprintf(char *dst, const char *fmt, ...);

// levelName as its parts: the level's file name, then the world's and the area's name for display.
struct LevelNames {
    char file[0x51];            // 0x00
    char world[0x50];           // 0x51
    char area[0x30];            // 0xA1
};
extern const char D_00484F10[];     // "%s_%s"
// The rest of the player skills' virtual table (SkillHead stops at getEnergyCost, 0x38). Kept out of player.h: adding
// to that header shifts the name hashing of hudAssignSpellBookSpell, which includes it (tools/fragile.py).
class SkillWithRamps : public SkillHead {
public:
    virtual void vfn7();                // 0x40
    virtual void vfn8();                // 0x48
    virtual void initRamps();           // 0x50: builds the skill's tables per rank
};
extern int nmPlayersAlive;
extern int playersAlive[4];
extern int gameNoDraw;
extern char hudNoDraw;
extern char coreLoadingScreenRunning;
void drawAutoMap();
void drawDome();
void gameLineDebugDraw();
void worldDrawWorld(_worldHeader *world);
extern int gameDifficulty;
extern float worldDifficulty;

void gameMiscTaskSync()
{
    playerRecallSpell();
    playerCheckRecallHotKey();
}

// The scale of the item treasure: the world's difficulty times 3, 4 or 5 (by game difficulty).
float gameItemTreasureRamp()
{
    float scale = 3.0f;
    if (gameDifficulty == 2)
        scale = 4.0f;
    else if (gameDifficulty == 3)
        scale = 5.0f;
    return worldDifficulty * scale;
}

// The name of the level for display: the world's name, and the area's after an underscore when there is one.
void gameGetFullLevelName(char *dst)
{
    LevelNames *n = (LevelNames *)levelName;
    if (n->area[0])
        sprintf(dst, D_00484F10, n->world, n->area);
    else
        strcpy(dst, n->world);
}

// Whether `p` is within 480 units (on the ground plane) of the world's view center.
int gameCloseToCamera(Point3 *p)
{
    float range = 480.0f;
    int close = 0;
    if (p->x <= worldViewCenter.x + range && worldViewCenter.x - range <= p->x && p->y <= worldViewCenter.y + range &&
        worldViewCenter.y - range <= p->y)
        close = 1;
    return close;
}

// Whether a player of a network game has a shop open (the creature's flag 0x800000).
int gameSomeoneInShop()
{
    if (netNetworkMode) {
        for (int i = 0; i < nmPlayersAlive; i++) {
            if (player[playersAlive[i]].creature->flags & 0x800000)
                return 1;
        }
    }
    return 0;
}

// Draws the world: the auto map (when the HUD is shown), the world itself and the sky dome.
void gameDrawWorld()
{
    if (!gameNoDraw) {
        worldSetViewCenter();
        if (!coreLoadingScreenRunning && !hudNoDraw && world)
            drawAutoMap();
        worldDrawWorld(world);
        if (!coreLoadingScreenRunning)
            drawDome();
        gameLineDebugDraw();
    }
}

// Lets every player skill build its tables of values per rank.
void gameInitSkillRamps()
{
    for (int i = 1; skills[i]; i++)
        ((SkillWithRamps *)skills[i])->initRamps();
}

// The sound of the camera's own footsteps (-2 is the "camera" player).
void specialSoundHandler(int who, Point3 pos)
{
    if (who == -2)
        gameFootstepSound(pos, 0, 0, 0);
}
