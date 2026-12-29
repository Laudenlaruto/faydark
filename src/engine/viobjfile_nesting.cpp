// VIObjFile: the objects of a file, one inside the other. The classes are partial.

void VIBufferSwap(int size, unsigned char *data);
extern const int VIEndian;

class VIFile {
public:
    enum SeekOrigin { SEEK_CURRENT, SEEK_BEGIN, SEEK_END };

    int Seek(long at, SeekOrigin origin);
    long Tell();
    int Read(void *to, int size);
    int Write(const void *from, int size);
    int Eof();

    long unknown[24];
};

class VIObjFile : public VIFile {
public:
    enum FileMode { READ, WRITE, APPEND };

    struct Head {
        unsigned short type;    // 0x00
        unsigned short version; // 0x02
        unsigned int size;      // 0x04
        unsigned int children;  // 0x08
    };

    struct Object {
        unsigned short type;    // 0x00
        unsigned short version; // 0x02
        unsigned int size;      // 0x04
        unsigned int children;  // 0x08
        long at;                // 0x10
        int left;               // 0x18: of a block that is read
    };

    int WriteBegin(unsigned short type, unsigned short version, unsigned long &at);
    int WriteEnd(unsigned int &size);
    int Copy(VIObjFile &from, unsigned long &at, unsigned int &size);
    int Copy(VIObjFile &from, unsigned long position, unsigned long &at, unsigned int &size);
    int ReadBegin(unsigned short &type, unsigned short &version, unsigned long &at, unsigned int &size);

    FileMode mode;              // 0x0C0
    int unknown0C4[2];
    int numObjects;             // 0x0CC
    int unknown0D0[6];
    int depth;                  // 0x0E8: -1 outside of all
    Object objects[10];         // 0x0F0
    int open;                   // 0x230
    int f234;                   // 0x234
    int f238;                   // 0x238
    int writing;                // 0x23C
    int reading;                // 0x240
    int f244;                   // 0x244
    int f248;                   // 0x248
    int inDirectory;            // 0x24C
};

#ifdef NONMATCHING
// Only registers and one constant that retail loads again.
int VIObjFile::WriteBegin(unsigned short type, unsigned short version, unsigned long &at)
{
    if (f234 && !reading) {
        if (depth == 9)
            return -1;
        if (depth != -1 && objects[depth].size && !objects[depth].children)
            return -1;
        if (!(mode == WRITE || mode == APPEND))
            Seek(0, SEEK_END);
        depth++;
        objects[depth].version = version;
        objects[depth].type = type;
        objects[depth].size = 0;
        objects[depth].children = 0;
        objects[depth].at = Tell();
        at = objects[depth].at;
        if (VIEndian != 1) {
            VIBufferSwap(2, (unsigned char *)&objects[depth].type);
            VIBufferSwap(2, (unsigned char *)&objects[depth].version);
            VIBufferSwap(4, (unsigned char *)&objects[depth].size);
            VIBufferSwap(4, (unsigned char *)&objects[depth].children);
        }
        Write(&objects[depth], 12);
        if (VIEndian != 1) {
            VIBufferSwap(2, (unsigned char *)&objects[depth].type);
            VIBufferSwap(2, (unsigned char *)&objects[depth].version);
            VIBufferSwap(4, (unsigned char *)&objects[depth].size);
            VIBufferSwap(4, (unsigned char *)&objects[depth].children);
        }
        f244 = 1;
        if (depth == 0)
            inDirectory = 1;
        writing = 1;
        return 0;
    }
    return -1;
}
#endif

int VIObjFile::WriteEnd(unsigned int &size)
{
    if (writing) {
        long end = Tell();
        Seek(objects[depth].at + 4, SEEK_BEGIN);
        size = objects[depth].size + 12;
        if (VIEndian != 1) {
            VIBufferSwap(4, (unsigned char *)&objects[depth].size);
            VIBufferSwap(4, (unsigned char *)&objects[depth].children);
        }
        Write(&objects[depth].size, 8);
        if (VIEndian != 1) {
            VIBufferSwap(4, (unsigned char *)&objects[depth].size);
            VIBufferSwap(4, (unsigned char *)&objects[depth].children);
        }
        Seek(end, SEEK_BEGIN);
        depth--;
        if (depth == -1) {
            writing = 0;
            numObjects++;
        } else {
            objects[depth].size += objects[depth + 1].size;
            objects[depth].size += 12;
            objects[depth].children++;
        }
        f244 = 0;
        return 0;
    }
    return -1;
}

int VIObjFile::ReadBegin(unsigned short &type, unsigned short &version, unsigned long &at, unsigned int &size)
{
    if (f238 && !writing) {
        if (depth == 9)
            return -1;
        if (Eof())
            return -1;
        if (depth >= 0 && (!objects[depth].children || !objects[depth].left))
            return -1;
        objects[depth + 1].at = Tell();
        at = objects[depth + 1].at;
        if (Read(&objects[depth + 1], 12) < 0)
            return -1;
        depth++;
        if (VIEndian != 1) {
            VIBufferSwap(2, (unsigned char *)&objects[depth].type);
            VIBufferSwap(2, (unsigned char *)&objects[depth].version);
            VIBufferSwap(4, (unsigned char *)&objects[depth].size);
            VIBufferSwap(4, (unsigned char *)&objects[depth].children);
        }
        size = objects[depth].size + 12;
        objects[depth].left = objects[depth].size;
        if (Eof())
            return -1;
        reading = 1;
        f248 = objects[depth].children == 0;
        type = objects[depth].type;
        version = objects[depth].version;
        return 0;
    }
    return -1;
}

int VIObjFile::Copy(VIObjFile &from, unsigned long &at, unsigned int &size)
{
    if (!f234 || reading)
        return -1;
    if (!from.f238 || from.writing)
        return -1;
    if (depth != -1 && objects[depth].size && !objects[depth].children)
        return -1;
    unsigned char *buffer = new unsigned char[4096];
    if (!buffer)
        return -1;
    if (!(mode == WRITE || mode == APPEND))
        Seek(0, SEEK_END);
    at = Tell();
    Head head;
    if (from.Read(&head, sizeof(head)) < 0)
        return -1;
    Write(&head, sizeof(head));
    if (depth == -1)
        inDirectory = 1;
    if (VIEndian != 1) {
        VIBufferSwap(2, (unsigned char *)&head.type);
        VIBufferSwap(2, (unsigned char *)&head.version);
        VIBufferSwap(4, (unsigned char *)&head.size);
        VIBufferSwap(4, (unsigned char *)&head.children);
    }
    size = head.size + sizeof(head);
    unsigned long left = head.size;
    while (left >= 4096) {
        left -= 4096;
        from.Read(buffer, 4096);
        Write(buffer, 4096);
    }
    if (left) {
        from.Read(buffer, left);
        Write(buffer, left);
    }
    if (from.depth >= 0) {
        from.objects[from.depth].left -= head.size;
        from.objects[from.depth].left -= sizeof(head);
    }
    if (depth == -1) {
        numObjects++;
    } else {
        objects[depth].size += head.size;
        objects[depth].size += sizeof(head);
        objects[depth].children++;
    }
    delete[] buffer;
    return 0;
}

int VIObjFile::Copy(VIObjFile &from, unsigned long position, unsigned long &at, unsigned int &size)
{
    if (!f234 || reading)
        return -1;
    if (!from.f238 || from.writing)
        return -1;
    if (depth != -1 && objects[depth].size && !objects[depth].children)
        return -1;
    unsigned char *buffer = new unsigned char[4096];
    if (!buffer)
        return -1;
    from.depth = -1;
    if (from.Seek(position, SEEK_BEGIN) < 0)
        return -1;
    if (!(mode == WRITE || mode == APPEND))
        Seek(0, SEEK_END);
    at = Tell();
    Head head;
    if (from.Read(&head, sizeof(head)) < 0)
        return -1;
    Write(&head, sizeof(head));
    if (depth == -1)
        inDirectory = 1;
    if (VIEndian != 1) {
        VIBufferSwap(2, (unsigned char *)&head.type);
        VIBufferSwap(2, (unsigned char *)&head.version);
        VIBufferSwap(4, (unsigned char *)&head.size);
        VIBufferSwap(4, (unsigned char *)&head.children);
    }
    unsigned long left = head.size;
    while (left >= 4096) {
        left -= 4096;
        from.Read(buffer, 4096);
        Write(buffer, 4096);
    }
    if (left) {
        from.Read(buffer, left);
        Write(buffer, left);
    }
    if (depth == -1) {
        numObjects++;
    } else {
        objects[depth].size += head.size;
        objects[depth].size += sizeof(head);
        objects[depth].children++;
    }
    delete[] buffer;
    return 0;
}
