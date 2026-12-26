// srs/bandwidth_process: a token bucket that limits and measures network throughput.

struct bandwidth_t {
    float bps_limit;          // 0x00
    float queue_size;         // 0x04
    float queue_size_max;     // 0x08
    int fC;                   // 0x0C
    int bps_sent;             // 0x10
    int bps_recv;             // 0x14
    int f18;                  // 0x18
    long bytes_sent;          // 0x20
    long bytes_recv;          // 0x28
};

void bandwidth_process(bandwidth_t *bw, unsigned int now);

void bandwidth_init(bandwidth_t *bw, int bps_limit, int queue_size_max)
{
    bw->bps_limit = bps_limit;
    bw->queue_size = 0.0f;
    bw->queue_size_max = queue_size_max;
    bw->fC = 0;
    bw->f18 = 0;
    bw->bps_sent = 0;
    bw->bps_recv = 0;
    bw->bytes_sent = 0;
    bw->bytes_recv = 0;
}

void bandwidth_send(bandwidth_t *bw, unsigned int now, int bytes)
{
    bandwidth_process(bw, now);
    bw->queue_size += bytes;
    bw->bytes_sent += bytes;
}

void bandwidth_recv(bandwidth_t *bw, unsigned int now, int bytes)
{
    bandwidth_process(bw, now);
    bw->bytes_recv += bytes;
}

unsigned int bandwidth_get_flush_time(bandwidth_t *bw, unsigned int now)
{
    bandwidth_process(bw, now);
    float excess = bw->queue_size - bw->queue_size_max;
    if (excess < 0.0f)
        excess = 0.0f;
    return now + (unsigned int)(excess * 1000.0f / bw->bps_limit);
}

void bandwidth_set_queue_size_max(bandwidth_t *bw, int size)
{
    bw->queue_size_max = size;
}

int bandwidth_get_queue_size_max(bandwidth_t *bw)
{
    return (int)bw->queue_size_max;
}

float bandwidth_get_process_interval_max(bandwidth_t *bw)
{
    return bw->queue_size_max / bw->bps_limit;
}

void bandwidth_set_bps_limit(bandwidth_t *bw, unsigned int now, int bps_limit)
{
    bandwidth_process(bw, now);
    bw->bps_limit = bps_limit;
}

int bandwidth_get_bps_limit(bandwidth_t *bw)
{
    return (int)bw->bps_limit;
}

int bandwidth_get_bps_sent(bandwidth_t *bw)
{
    return bw->bps_sent;
}

int bandwidth_get_bps_recv(bandwidth_t *bw)
{
    return bw->bps_recv;
}
