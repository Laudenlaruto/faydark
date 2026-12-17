// InitialiseIopDriver (unit main/setup_kbd_device), on its own: the IOP buffer and client structs are typed here only.
struct IopClient {
    char pad0[0x28];
    int sema;                   // 0x28
    char pad2C[0x14];
    unsigned short f40;
    unsigned short pad42;
    unsigned short f44;
};

struct IopBuf {
    char pad[0x2C0];
    unsigned short a;
    unsigned short b;
    union {
        short c;
        signed char cb[2];
    } c;
    union {
        short d;
        unsigned char db[2];
    } d;
    int e;
};

extern IopClient D_008EBDD8;
extern IopBuf D_008E8C80;
extern const char D_0047C038[];
extern char func_002E9068[];

int printf(const char *, ...);
int WaitSema(int);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

extern "C" void InitialiseIopDriver(void)
{
    D_008E8C80.a = D_008EBDD8.f40;
    D_008E8C80.b = D_008EBDD8.f44;
    D_008E8C80.c.c = 0x106;
    D_008E8C80.d.d = 0;
    D_008E8C80.e = 0;
    if (sceSifCallRpc(&D_008EBDD8, 3, 1, &D_008E8C80.a, 0x10, &D_008E8C80.a, 0x10, func_002E9068, &D_008E8C80.a) >= 0)
        WaitSema(D_008EBDD8.sema);
    if (D_008E8C80.e != 0)
        while (1)
            ;
    printf(D_0047C038, D_008E8C80.c.cb[1], D_008E8C80.d.db[0]);
    if (D_008E8C80.c.c != D_008E8C80.d.d)
        while (1)
            ;
}
