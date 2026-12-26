// Ordering of two DRDP addresses: by the four address bytes, then by port.

extern "C" int memcmp(const void *, const void *, unsigned int);

struct drdp_addr_t {
    unsigned char ip[4];
    unsigned short port;
};

int drdp_addr_t_cmp(const drdp_addr_t *a, const drdp_addr_t *b)
{
    int order = memcmp(a, b, 4);
    if (order > 0)
        return 1;
    if (order < 0)
        return -1;
    if (a->port > b->port)
        return 1;
    return a->port < b->port ? -1 : 0;
}
