// Small accessors of srs/Base_ByteStream_2. The classes are partial: only the members these functions touch.

class Base {
public:

    class ByteStream {
    public:
        const char *begin() const;
        void clear();
        int getSize() const;

        char pad0[0x4 - 0x0];
        char f4;
        char pad5[0x10 - 0x5];
        int f10;
    };
};

const char *Base::ByteStream::begin() const
{
    return &f4;
}

void Base::ByteStream::clear()
{
    f10 = 0;
}

int Base::ByteStream::getSize() const
{
    return f10;
}
