// srs/segment: the header of a packet as text.

struct segment_header_t {
    char pad0[16];
    unsigned long route;        // 0x10
    unsigned long src;          // 0x18
    unsigned long dst;          // 0x20
};

char *drdp_format_endpoint1(unsigned long id);
char *drdp_format_endpoint2(unsigned long id);
char *drdp_format_endpoint4(unsigned long id);

// The text itself is not in the game: only its arguments are left.
void segment_header_print(segment_header_t *header)
{
    drdp_format_endpoint1(header->src);
    drdp_format_endpoint2(header->dst);
    drdp_format_endpoint4(header->route);
}
