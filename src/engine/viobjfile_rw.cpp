// Typed read and write members of srs/VIObjFile. The classes are partial: only the members
// these functions touch.

extern int VIEndian[];
void VIBufferSwap(int, unsigned char *);

class VIFile {
public:
    int Read(void *, int);
    int Write(const void *, int);

    char padFile[0xC8];
};

struct VIObjChunk {
    unsigned short type;        // 0x00
    unsigned short version;
    int size;                   // 0x04
    int objects;                // 0x08
    long position;              // 0x10
    int remaining;              // 0x18
};

class VIObjFile : public VIFile {
public:
    int Write(char);
    int Write(signed char);
    int Write(unsigned char);
    int Write(short);
    int Write(unsigned short);
    int Write(int);
    int Write(unsigned int);
    int Write(long);
    int Write(unsigned long);
    int Write(float);
    int Write(double);
    int Write(const unsigned char *, int);
    int Read(char &);
    int Read(signed char &);
    int Read(unsigned char &);
    int Read(short &);
    int Read(unsigned short &);
    int Read(int &);
    int Read(unsigned int &);
    int Read(long &);
    int Read(unsigned long &);
    int Read(float &);
    int Read(double &);
    int Read(unsigned char *, int);

    char pad0[0xE8 - 0xC8];
    int current;
    char padEC[0xF0 - 0xEC];
    VIObjChunk chunk[10];
    int f230[5];
    int writing;
    int reading;
};

int VIObjFile::Write(char value)
{
    if (writing) {
        VIFile::Write(&value, 1);
        chunk[current].size += 1;
        return 0;
    }
    return -1;
}

int VIObjFile::Write(signed char value)
{
    if (writing) {
        VIFile::Write(&value, 1);
        chunk[current].size += 1;
        return 0;
    }
    return -1;
}

int VIObjFile::Write(unsigned char value)
{
    if (writing) {
        VIFile::Write(&value, 1);
        chunk[current].size += 1;
        return 0;
    }
    return -1;
}

int VIObjFile::Write(short value)
{
    if (writing) {
        if (VIEndian[0] != 1) {
            VIBufferSwap(2, (unsigned char *)&value);
        }
        VIFile::Write(&value, 2);
        chunk[current].size += 2;
        return 0;
    }
    return -1;
}

int VIObjFile::Write(unsigned short value)
{
    if (writing) {
        if (VIEndian[0] != 1) {
            VIBufferSwap(2, (unsigned char *)&value);
        }
        VIFile::Write(&value, 2);
        chunk[current].size += 2;
        return 0;
    }
    return -1;
}

int VIObjFile::Write(int value)
{
    if (writing) {
        if (VIEndian[0] != 1) {
            VIBufferSwap(4, (unsigned char *)&value);
        }
        VIFile::Write(&value, 4);
        chunk[current].size += 4;
        return 0;
    }
    return -1;
}

int VIObjFile::Write(unsigned int value)
{
    if (writing) {
        if (VIEndian[0] != 1) {
            VIBufferSwap(4, (unsigned char *)&value);
        }
        VIFile::Write(&value, 4);
        chunk[current].size += 4;
        return 0;
    }
    return -1;
}

int VIObjFile::Write(long value)
{
    if (writing) {
        if (VIEndian[0] != 1) {
            VIBufferSwap(8, (unsigned char *)&value);
        }
        VIFile::Write(&value, 8);
        chunk[current].size += 8;
        return 0;
    }
    return -1;
}

int VIObjFile::Write(unsigned long value)
{
    if (writing) {
        if (VIEndian[0] != 1) {
            VIBufferSwap(8, (unsigned char *)&value);
        }
        VIFile::Write(&value, 8);
        chunk[current].size += 8;
        return 0;
    }
    return -1;
}

int VIObjFile::Write(float value)
{
    if (writing) {
        if (VIEndian[0] != 1) {
            VIBufferSwap(4, (unsigned char *)&value);
        }
        VIFile::Write(&value, 4);
        chunk[current].size += 4;
        return 0;
    }
    return -1;
}

int VIObjFile::Write(double value)
{
    if (writing) {
        if (VIEndian[0] != 1) {
            VIBufferSwap(8, (unsigned char *)&value);
        }
        VIFile::Write(&value, 8);
        chunk[current].size += 8;
        return 0;
    }
    return -1;
}

int VIObjFile::Write(const unsigned char *buffer, int size)
{
    if (writing) {
        VIFile::Write(buffer, size);
        chunk[current].size += size;
        return 0;
    }
    return -1;
}

int VIObjFile::Read(char &value)
{
    if (reading && chunk[current].remaining >= 1) {
        VIFile::Read(&value, 1);
        chunk[current].remaining -= 1;
        return 0;
    }
    return -1;
}

int VIObjFile::Read(signed char &value)
{
    if (reading && chunk[current].remaining >= 1) {
        VIFile::Read(&value, 1);
        chunk[current].remaining -= 1;
        return 0;
    }
    return -1;
}

int VIObjFile::Read(unsigned char &value)
{
    if (reading && chunk[current].remaining >= 1) {
        VIFile::Read(&value, 1);
        chunk[current].remaining -= 1;
        return 0;
    }
    return -1;
}

int VIObjFile::Read(short &value)
{
    if (reading && chunk[current].remaining >= 2) {
        VIFile::Read(&value, 2);
        if (VIEndian[0] != 1) {
            VIBufferSwap(2, (unsigned char *)&value);
        }
        chunk[current].remaining -= 2;
        return 0;
    }
    return -1;
}

int VIObjFile::Read(unsigned short &value)
{
    if (reading && chunk[current].remaining >= 2) {
        VIFile::Read(&value, 2);
        if (VIEndian[0] != 1) {
            VIBufferSwap(2, (unsigned char *)&value);
        }
        chunk[current].remaining -= 2;
        return 0;
    }
    return -1;
}

int VIObjFile::Read(int &value)
{
    if (reading && chunk[current].remaining >= 4) {
        VIFile::Read(&value, 4);
        if (VIEndian[0] != 1) {
            VIBufferSwap(4, (unsigned char *)&value);
        }
        chunk[current].remaining -= 4;
        return 0;
    }
    return -1;
}

int VIObjFile::Read(unsigned int &value)
{
    if (reading && chunk[current].remaining >= 4) {
        VIFile::Read(&value, 4);
        if (VIEndian[0] != 1) {
            VIBufferSwap(4, (unsigned char *)&value);
        }
        chunk[current].remaining -= 4;
        return 0;
    }
    return -1;
}

int VIObjFile::Read(long &value)
{
    if (reading && chunk[current].remaining >= 8) {
        VIFile::Read(&value, 8);
        if (VIEndian[0] != 1) {
            VIBufferSwap(8, (unsigned char *)&value);
        }
        chunk[current].remaining -= 8;
        return 0;
    }
    return -1;
}

int VIObjFile::Read(unsigned long &value)
{
    if (reading && chunk[current].remaining >= 8) {
        VIFile::Read(&value, 8);
        if (VIEndian[0] != 1) {
            VIBufferSwap(8, (unsigned char *)&value);
        }
        chunk[current].remaining -= 8;
        return 0;
    }
    return -1;
}

int VIObjFile::Read(float &value)
{
    if (reading && chunk[current].remaining >= 4) {
        VIFile::Read(&value, 4);
        if (VIEndian[0] != 1) {
            VIBufferSwap(4, (unsigned char *)&value);
        }
        chunk[current].remaining -= 4;
        return 0;
    }
    return -1;
}

int VIObjFile::Read(double &value)
{
    if (reading && chunk[current].remaining >= 8) {
        VIFile::Read(&value, 8);
        if (VIEndian[0] != 1) {
            VIBufferSwap(8, (unsigned char *)&value);
        }
        chunk[current].remaining -= 8;
        return 0;
    }
    return -1;
}

int VIObjFile::Read(unsigned char *buffer, int size)
{
    if (reading && chunk[current].remaining >= size) {
        VIFile::Read(buffer, size);
        chunk[current].remaining -= size;
        return 0;
    }
    return -1;
}
