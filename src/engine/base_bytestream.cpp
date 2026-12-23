// Small accessors of srs/Base_ByteStream. The classes are partial: only the members these functions touch.

class Base {
public:

    class AutoByteStream {
    public:
    };

    class AutoVariableBase {
    public:
    };

    class ByteStream {
    public:

        class ReadIterator {
        public:
            ReadIterator();

            int f0;
            int f4;
        };
    };
};

Base::ByteStream::ReadIterator::ReadIterator()
{
    f0 = 0;
    f4 = 0;
}
