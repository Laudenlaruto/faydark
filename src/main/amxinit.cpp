// amx_Init (unit main/amx_BrowseRelocate).
struct AmxHeader {
    int size;                   // 0x00
    unsigned short magic;       // 0x04
    unsigned char f6;
    signed char version;        // 0x07
    unsigned short flags;       // 0x08
    unsigned short headerSize;  // 0x0A
    int relocStart;             // 0x0C
    int f10;
    int relocOff;               // 0x14
    int end;                    // 0x18
};

struct __amx {
    AmxHeader *hdr;
    void *callback;             // 0x04
    void *debug;                // 0x08
    int fC;
    int f10;
    int start;                  // 0x14
    int end;                    // 0x18
    int data;                   // 0x1C
    int flags;                  // 0x20
    int f24;
    int f28;
};

extern int amx_LittleEndian;
extern "C" void amx_Callback();
extern "C" void amx_Debug();
void amx_BrowseRelocate(__amx *amx);

extern "C" int amx_Init(__amx *amx, AmxHeader *hdr)
{
    if (hdr->magic != 0xF1E0 || hdr->headerSize != 0x18)
        return 0x11;
    if (hdr->version >= 4)
        return 0x12;
    if ((unsigned int)(hdr->end - 1) > 0x7FFFFFFD)
        return 0x11;
    int flags = hdr->flags;
    if (flags & 1)
        return 0x11;
    if (flags & 4) {
        int base = (int)hdr + hdr->relocStart;
        int n = hdr->size - hdr->relocStart;
        int off = hdr->relocOff - hdr->relocStart;
        unsigned char *p;
        unsigned int val;
        unsigned int c;
        int shift;
        while (n > 0) {
            val = 0;
            shift = 0;
            p = (unsigned char *)(n + base);
            do {
                p--;
                n--;
                c = *p;
                val |= (c & 0x7F) << shift;
                shift += 7;
            } while (n > 0 && (p[-1] & 0x80));
            if (c & 0x40) {
                for (; shift < 32; shift += 8)
                    val |= 0xFF << shift;
            }
            off -= 4;
            *(unsigned int *)(base + off) = val;
        }
    }
    if (amx->flags & 0x2000)
        return 0;
    amx->flags |= 0x2000;
    amx->hdr = hdr;
    hdr->end -= 4;
    *(int *)((unsigned char *)hdr + hdr->end) = 0;
    amx->start = hdr->relocOff - hdr->f10;
    amx->end = amx->data = hdr->end - hdr->f10;
    if (amx->callback == 0)
        amx->callback = (void *)amx_Callback;
    if (amx->debug == 0)
        amx->debug = (void *)amx_Debug;
    amx->f24 = 0;
    amx->f28 = 0;
    unsigned short t = 0xFF;
    amx_LittleEndian = *(unsigned char *)&t == 0xFF;
    amx_BrowseRelocate(amx);
    return 0;
}
