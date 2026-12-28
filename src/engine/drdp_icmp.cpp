// srs/drdp: what an ICMP message says about a route.

extern "C" int memcmp(const void *a, const void *b, unsigned int size);

struct drdp_t;

struct ipaddress_t {
    unsigned char ip[4];
    unsigned short port;
};

struct drdp_addr_t {
    int f0, f4, f8, fC;
};

struct icmp_info_t {
    unsigned char type;         // 0x00
    unsigned char code;         // 0x01
    ipaddress_t from;           // 0x02
    ipaddress_t to;             // 0x08
};

const ipaddress_t *drdp_get_bind_address(const drdp_t *drdp);
int icmp_parse(const void *data, int size, icmp_info_t *info);
int ipaddress_to_drdp_addr(const ipaddress_t *address, drdp_addr_t *to);
int drdp_route_terminate(drdp_t *drdp, drdp_addr_t *address, unsigned char reason);

#ifdef NONMATCHING
// Exact with the result of icmp_parse() put into a bool first; that variable would have no other purpose.
int drdp_process_icmp(drdp_t *drdp, const void *data, int size)
{
    icmp_info_t info;
    const ipaddress_t *bound = drdp_get_bind_address(drdp);
    if (size < 6)
        return -1;
    bool failed = icmp_parse((const char *)data + 6, size - 6, &info);
    if (failed)
        return -1;
    switch (info.type) {
    case 3:                     // destination unreachable
    case 4:                     // source quench
    case 11:                    // time exceeded
        break;
    default:
        return 0;
    }
    if (bound->ip[0] != 0 && memcmp(info.from.ip, bound->ip, 4) != 0)
        return -1;
    if (info.from.port != bound->port)
        return -1;
    if (info.type == 3) {
        if (info.code == 3 || info.code == 1) {
            drdp_addr_t address;
            ipaddress_to_drdp_addr(&info.to, &address);
            drdp_route_terminate(drdp, &address, 1);
        }
    }
    return 0;
}
#endif
