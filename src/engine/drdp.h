// DRDP, the game's reliable datagram protocol. The layouts are partial: only the members the
// decompiled functions touch.
#ifndef ENGINE_DRDP_H
#define ENGINE_DRDP_H

class endpoint_t;
class connection_t;

struct drdp_addr_t {
    unsigned char ip[4];
    unsigned short port;
};
struct ipaddress_t {
    unsigned char ip[4];
    unsigned short port;
};
struct ipaddr4_t {
    unsigned char ip[4];
};

class drdp_t {
public:
    char magic[4];
    class usocket_t *sockets[2];    // 0x4
    char padC[0x14 - 0xC];
    char endpoints[0x38 - 0x14];
    char routeTimes[0x5C - 0x38]; // vtree of routes by desired flush time
    char routeList[0x80 - 0x5C];
    char arrivals[0x98 - 0x80];
    char leaders[0xBC - 0x98];
    char connections[0xE0 - 0xBC];
    char routes[0x118 - 0xE0];
    char routeCache[0x178 - 0x118];
    char bandwidth[0x1A8 - 0x178];
    unsigned int f1A8;
    int f1AC;
    int f1B0;
    int f1B4;
    int f1B8;
    unsigned int f1BC;
    int f1C0;
    unsigned int f1C4;
    int f1C8;
    unsigned short f1CC;
    struct {
        unsigned long next;
        unsigned long remaining;
    } endpoint_block[2]; // 0x1D0: the one in use, the next one
    endpoint_t *f1F0;
    void *f1F4;
    void (*leaderSetCallback)(class drdp_t *, connection_t *); // 0x1F8
    void (*leaderRemoveCallback)(class drdp_t *, connection_t *); // 0x1FC
    void (*endpointRemoveCallback)(class drdp_t *, unsigned long); // 0x200
    connection_t *f204;
    void *f208;
    int f20C;
    void *f210;
    int simulated; // 0x214
};

#endif
