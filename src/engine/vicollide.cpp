// Small accessors of srs/VICollide. The classes are partial: only the members these functions touch.

class VICollide {
public:
    const char *GetWorld() const;

    char pad0[0x10 - 0x0];
    char f10;
};

const char *VICollide::GetWorld() const
{
    return &f10;
}
