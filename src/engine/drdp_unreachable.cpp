// srs/drdp: telling the sender that a port or a protocol is not served here; and the head of a segment. The structures are partial.

struct route_t;

struct buffer_t {
    char *data;                 // 0x00
    int size;                   // 0x04
    int pos;                    // 0x08
    int error;                  // 0x0C
    int readOnly;               // 0x10
    int swap;                   // 0x14
};

struct ipaddr4_t {
    unsigned char ip[4];
};

struct ipaddress_t {
    ipaddr4_t ip;
    unsigned short port;
};

struct drdp_addr_t {
    ipaddr4_t ip;
    unsigned short port;
};

struct segment_header_t {
    unsigned int flags;         // 0x00
    int size;                   // 0x04
    unsigned int dst_instance;  // 0x08
    unsigned int src_instance;  // 0x0C
    unsigned long route;        // 0x10
    unsigned long src;          // 0x18
    unsigned long dst;          // 0x20
};

struct bandwidth_t;
struct usocket_t;

struct drdp_t {
    int f0;
    usocket_t *sockets[2];      // 0x004
    char padC[376 - 12];
    char bandwidth[48];         // 0x178
    unsigned int now;           // 0x1A8
    char pad1AC[436 - 428];
    int bytes_sent;             // 0x1B4
    char pad1B8[532 - 440];
    int simulated;              // 0x214
};

void buffer_init(buffer_t *buffer, void *data, int size, int flags);
void buffer_append_uns16(buffer_t *buffer, unsigned short value);
void buffer_append_uns32(buffer_t *buffer, unsigned int value);
void buffer_append_uns64(buffer_t *buffer, unsigned long value);
void buffer_append_packed_uns32(buffer_t *buffer, unsigned int value);
void buffer_append_packed_uns64(buffer_t *buffer, unsigned long value);
void buffer_read_uns32(buffer_t *buffer, unsigned int *value);
void buffer_read_uns64(buffer_t *buffer, unsigned long *value);
void buffer_read_packed_uns32(buffer_t *buffer, unsigned int *value);
void buffer_read_packed_uns64(buffer_t *buffer, unsigned long *value);
void buffer_skip(buffer_t *buffer, int size);
unsigned int drdp_crc_table_get(int version);
unsigned int drdp_crc(unsigned int crc, const char *data, unsigned int size);
int drdp_remap_address_to_route(drdp_t *drdp, const drdp_addr_t *from, drdp_addr_t *to);
int usocket_sendto_addr(usocket_t *socket, const ipaddress_t *address, const void *data, int size, int a, int b, int c);
void bandwidth_send(bandwidth_t *bandwidth, unsigned int now, int size);
int drdp_is_local_hardware_endpoint(unsigned long id);
int drdp_is_hardware_endpoint(unsigned long id);
int drdp_is_software_endpoint(unsigned long id);
int drdp_is_leader_endpoint(drdp_t *drdp, unsigned long id);
unsigned long drdp_get_route_endpoint(drdp_t *drdp, unsigned long id);
int drdp_get_route(drdp_t *drdp, unsigned long id, route_t **route);
void drdp_send_reset_endpoint(drdp_t *drdp, const segment_header_t *header);

// Everything goes out through here, with a checksum behind it.
void drdp_crc_send(drdp_t *drdp, const drdp_addr_t *to, buffer_t *buffer, int a, int b, int c)
{
    unsigned int crc = drdp_crc_table_get(2);
    buffer_append_uns32(buffer, crc ^ drdp_crc(0, buffer->data, buffer->pos));
    ipaddress_t address;
    address.ip = to->ip;
    address.port = to->port;
    drdp->bytes_sent += buffer->pos;
    if (!drdp->simulated)
        usocket_sendto_addr(drdp->sockets[0], &address, buffer->data, buffer->pos, a, b, c);
    bandwidth_send((bandwidth_t *)drdp->bandwidth, drdp->now, buffer->pos + 28);
}

void drdp_send_drdp_port_unreachable(drdp_t *drdp, const drdp_addr_t *address, unsigned short port)
{
    buffer_t buffer;
    char data[32];
    drdp_addr_t to;
    drdp_remap_address_to_route(drdp, address, &to);
    buffer_init(&buffer, data, sizeof(data), 1);
    buffer_append_uns16(&buffer, port);
    drdp_crc_send(drdp, &to, &buffer, 0, 0, 0);
}

void drdp_send_drdp_proto_unreachable(drdp_t *drdp, const drdp_addr_t *address)
{
    buffer_t buffer;
    char data[32];
    drdp_addr_t to;
    drdp_remap_address_to_route(drdp, address, &to);
    buffer_init(&buffer, data, sizeof(data), 1);
    buffer_append_uns16(&buffer, 0xFFFD);
    drdp_crc_send(drdp, &to, &buffer, 0, 0, 0);
}

// Only what the flags say is there.
void buffer_append_segment_header(buffer_t *buffer, segment_header_t *header)
{
    if (drdp_is_local_hardware_endpoint(header->src))
        header->flags |= 0x1000;
    if (drdp_is_software_endpoint(header->dst))
        header->flags |= 0x800;
    buffer_append_packed_uns32(buffer, header->flags | header->size);
    if (header->flags & 0x2000)
        buffer_append_uns32(buffer, header->dst_instance);
    if (header->flags & 0x40000)
        buffer_append_uns32(buffer, header->src_instance);
    if (header->flags & 0x8000)
        buffer_append_uns64(buffer, header->route);
    if (~header->flags & 0x1000)
        buffer_append_packed_uns64(buffer, header->src);
    if (header->flags & 0x800)
        buffer_append_packed_uns64(buffer, header->dst);
}

void buffer_read_segment_header(buffer_t *buffer, segment_header_t *header, unsigned long route, unsigned long dst)
{
    buffer_read_packed_uns32(buffer, &header->flags);
    header->size = header->flags & 0x7FF;
    header->flags &= ~0x7FF;
    if (header->flags & 0x2000)
        buffer_read_uns32(buffer, &header->dst_instance);
    if (header->flags & 0x40000)
        buffer_read_uns32(buffer, &header->src_instance);
    if (header->flags & 0x8000)
        buffer_read_uns64(buffer, &header->route);
    else
        header->route = route;
    if (header->flags & 0x1000)
        header->src = header->route;
    else
        buffer_read_packed_uns64(buffer, &header->src);
    if (header->flags & 0x800)
        buffer_read_packed_uns64(buffer, &header->dst);
    else
        header->dst = dst;
}
