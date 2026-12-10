// DoorSwing::msg_poke (unit main/Container), on its own: it needs the world's door tables, which container.cpp does not see.
#include "gameobject.h"
#include "texture.h"
#include "net.h"

extern char D_00485368[];     // "key"
extern char D_00485370[];     // the door's kind tag
extern char D_00485378[];     // its value for a stone door
extern char D_00485380[];     // "fx.lmp"
extern char D_004705A0[];     // sound of a locked stone door
extern char D_004705B8[];     // ... of a locked door
extern char D_004705D0[];     // "DoorLocked"
extern char D_004705E0[];     // sound of an opening stone door
extern char D_004705F8[];     // ... of an opening door
extern const float D_0048155C;
void objectAddToRunList(GameObject *o);
void worldSetDoorCollision(_worldHeader *w, int door, int on);
int strcmp(const char *a, const char *b);
void playerPlaySound(int who, int sound);
void hudSetInfoMessage(unsigned short *text, int time, int a, char b);

#ifdef NONMATCHING
// 186/238 aligned, 8 bytes smaller than retail (0x3b0 against 0x3b8): the same code, but retail converts the door's fields to
// float in another order (the sine and cosine after the position) and keeps the hinge in $f registers longer.
// Poked: a door with a "key" script only opens when that script allows it (else it says it is locked); an unlocked one starts
// swinging, away from the poker: f58 is the side (+1 or -1) from which side of the door the player stands.
void DoorSwing::msg_poke(int who)
{
    if (who != -10 && findTagString(D_00485368, 0) && scriptStart(findTagString(D_00485368, 0)) == 0) {
        char *kind = findTagString(D_00485370, 0);
        if (kind) {
            if (strcmp(kind, D_00485378) == 0)
                soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485380, D_004705A0), this, 1.0f);
        } else {
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485380, D_004705B8), this, 1.0f);
        }
        playerPlaySound(who, 7);
        hudSetInfoMessage(textGetString(D_004705D0), 0xB4, -1, 0);
        return;
    }
    flags &= 0xFFEFFFFF;
    objectAddToRunList(this);
    if (f4C >= 0) {
        f54 = 600.0f;
        char *kind = findTagString(D_00485370, 0);
        if (kind) {
            if (strcmp(kind, D_00485378) == 0)
                soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485380, D_004705E0), this, 1.0f);
        } else {
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485380, D_004705F8), this, 1.0f);
        }
        worldSetDoorCollision(world, f4C, 0);
        WorldDoor *d = &world->doors[f4C];
        Point3 dp;
        dp.x = (float)d->x * 0.25f;
        dp.y = (float)d->y * 0.25f;
        dp.z = (float)d->z * 0.25f;
        float dx = dp.x;
        float dy = dp.y;
        float cs = (float)d->cosine * D_0048155C;
        float sn = (float)d->sine * D_0048155C;
        float px, py;
        if (world->entries[d->first].flags & 0x40) {
            py = dx * sn - dy * cs;
            px = dx * cs + dy * sn;
        } else {
            py = dx * sn + dy * cs;
            px = dx * cs - dy * sn;
        }
        Point3 hinge;
        hinge.x = px;
        hinge.y = py;
        hinge.z = 0.0f;
        if (who == -10)
            who = 0;
        Point3 *at = &player[who].creature->pos;
        Point3 rel;
        rel.x = at->x - hinge.x;
        rel.y = at->y - hinge.y;
        rel.z = at->z;
        if (rel.x * cs + rel.y * sn < hinge.z)
            f58 = 1;
        else
            f58 = -1;
        if (world->entries[world->doors[(short)f4C].first].flags & 0x40)
            f58 = -f58;
        flags |= 1;
    }
}
#endif
