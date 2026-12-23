// Small accessors of srs/bandwidth_process. The classes are partial: only the members these functions touch.

class bandwidth_t {
public:

    char pad0[0x10 - 0x0];
    int f10;
    int f14;
};

int bandwidth_get_bps_sent(bandwidth_t * a0)
{
    return a0->f10;
}

int bandwidth_get_bps_recv(bandwidth_t * a0)
{
    return a0->f14;
}
