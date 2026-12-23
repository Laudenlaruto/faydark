// Small accessors of srs/VISound. The classes are partial: only the members these functions touch.

class VISound {
public:
    int Type() const;

    char pad0[0x8 - 0x0];
    int f8;
};

int VISound::Type() const
{
    return f8;
}
