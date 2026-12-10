// Vehicle::msg_getPokeName (unit main/Vehicle), on its own: the shared Vehicle header does not carry these fields.
// NONMATCHING draft, 49/51 aligned: retail sets s2=a1 before the saved-ra store and fills the first branch delay slot with `move v0,zero`;
// the permuter (about 10 min) found nothing better.
#ifdef NONMATCHING
extern int frameNm;
extern char D_00475F80[];
extern char D_00475F90[];
char *textGetString(char *key);
void ustrcpy(unsigned short *dst, unsigned short *src);

class Vehicle {
public:
    char pad000[0x190];
    int lastMsgFrame;           // 0x190
    char pad194[0x3BC - 0x194];
    int driver;                 // 0x3BC
    char pad3C0[0x400 - 0x3C0];
    int hold;                   // 0x400
    char pad404[0x864 - 0x404];
    int locked;                 // 0x864

    int haveRoom();
    int isPassenger(int key);
    int msg_getPokeName(unsigned short *out, int key);
};

int Vehicle::msg_getPokeName(unsigned short *out, int key)
{
    lastMsgFrame = frameNm;
    if (hold == 0 && haveRoom() && !isPassenger(key)) {
        if (locked == 0 && driver == -1)
            ustrcpy(out, (unsigned short *)textGetString(D_00475F80));
        else
            ustrcpy(out, (unsigned short *)textGetString(D_00475F90));
        return 2;
    }
    return 0;
}
#endif
