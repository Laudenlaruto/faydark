// Typed read and write members of srs/VIObjFile. The classes are partial: only the members
// these functions touch.

// NONMATCHING: all 24 differ only in the order of `addiu a0,0xF0/0x100` and `addu a0,s0,a0`
// before the position update; the rest of each function is identical to retail.
#ifdef NONMATCHING
extern int VIEndian[];
void VIBufferSwap(int, unsigned char *);

class VIFile {
public:
    int Read(void *, int);
    int Write(const void *, int);

    char padFile[0xC8];
};

struct VIObjWriteState {
    int f0;
    int written;
    int pad8[2];

    void Add(int n) { written += n; }
};

struct VIObjReadState {
    int f0;
    int f4;
    int remaining;
    int fC;

    void Consume(int n) { remaining -= n; }
};

struct VIObjChunk {
    VIObjWriteState write;
    VIObjReadState read;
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
        chunk[current].write.Add(1);
        return 0;
    }
    return -1;
}

int VIObjFile::Write(signed char value)
{
    if (writing) {
        VIFile::Write(&value, 1);
        chunk[current].write.Add(1);
        return 0;
    }
    return -1;
}

int VIObjFile::Write(unsigned char value)
{
    if (writing) {
        VIFile::Write(&value, 1);
        chunk[current].write.Add(1);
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
        chunk[current].write.Add(2);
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
        chunk[current].write.Add(2);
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
        chunk[current].write.Add(4);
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
        chunk[current].write.Add(4);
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
        chunk[current].write.Add(8);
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
        chunk[current].write.Add(8);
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
        chunk[current].write.Add(4);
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
        chunk[current].write.Add(8);
        return 0;
    }
    return -1;
}

int VIObjFile::Write(const unsigned char *buffer, int size)
{
    if (writing) {
        VIFile::Write(buffer, size);
        chunk[current].write.Add(size);
        return 0;
    }
    return -1;
}

int VIObjFile::Read(char &value)
{
    if (reading && chunk[current].read.remaining >= 1) {
        VIFile::Read(&value, 1);
        chunk[current].read.Consume(1);
        return 0;
    }
    return -1;
}

int VIObjFile::Read(signed char &value)
{
    if (reading && chunk[current].read.remaining >= 1) {
        VIFile::Read(&value, 1);
        chunk[current].read.Consume(1);
        return 0;
    }
    return -1;
}

int VIObjFile::Read(unsigned char &value)
{
    if (reading && chunk[current].read.remaining >= 1) {
        VIFile::Read(&value, 1);
        chunk[current].read.Consume(1);
        return 0;
    }
    return -1;
}

int VIObjFile::Read(short &value)
{
    if (reading && chunk[current].read.remaining >= 2) {
        VIFile::Read(&value, 2);
        if (VIEndian[0] != 1) {
            VIBufferSwap(2, (unsigned char *)&value);
        }
        chunk[current].read.Consume(2);
        return 0;
    }
    return -1;
}

int VIObjFile::Read(unsigned short &value)
{
    if (reading && chunk[current].read.remaining >= 2) {
        VIFile::Read(&value, 2);
        if (VIEndian[0] != 1) {
            VIBufferSwap(2, (unsigned char *)&value);
        }
        chunk[current].read.Consume(2);
        return 0;
    }
    return -1;
}

int VIObjFile::Read(int &value)
{
    if (reading && chunk[current].read.remaining >= 4) {
        VIFile::Read(&value, 4);
        if (VIEndian[0] != 1) {
            VIBufferSwap(4, (unsigned char *)&value);
        }
        chunk[current].read.Consume(4);
        return 0;
    }
    return -1;
}

int VIObjFile::Read(unsigned int &value)
{
    if (reading && chunk[current].read.remaining >= 4) {
        VIFile::Read(&value, 4);
        if (VIEndian[0] != 1) {
            VIBufferSwap(4, (unsigned char *)&value);
        }
        chunk[current].read.Consume(4);
        return 0;
    }
    return -1;
}

int VIObjFile::Read(long &value)
{
    if (reading && chunk[current].read.remaining >= 8) {
        VIFile::Read(&value, 8);
        if (VIEndian[0] != 1) {
            VIBufferSwap(8, (unsigned char *)&value);
        }
        chunk[current].read.Consume(8);
        return 0;
    }
    return -1;
}

int VIObjFile::Read(unsigned long &value)
{
    if (reading && chunk[current].read.remaining >= 8) {
        VIFile::Read(&value, 8);
        if (VIEndian[0] != 1) {
            VIBufferSwap(8, (unsigned char *)&value);
        }
        chunk[current].read.Consume(8);
        return 0;
    }
    return -1;
}

int VIObjFile::Read(float &value)
{
    if (reading && chunk[current].read.remaining >= 4) {
        VIFile::Read(&value, 4);
        if (VIEndian[0] != 1) {
            VIBufferSwap(4, (unsigned char *)&value);
        }
        chunk[current].read.Consume(4);
        return 0;
    }
    return -1;
}

int VIObjFile::Read(double &value)
{
    if (reading && chunk[current].read.remaining >= 8) {
        VIFile::Read(&value, 8);
        if (VIEndian[0] != 1) {
            VIBufferSwap(8, (unsigned char *)&value);
        }
        chunk[current].read.Consume(8);
        return 0;
    }
    return -1;
}

int VIObjFile::Read(unsigned char *buffer, int size)
{
    if (reading && chunk[current].read.remaining >= size) {
        VIFile::Read(buffer, size);
        chunk[current].read.Consume(size);
        return 0;
    }
    return -1;
}
#endif
