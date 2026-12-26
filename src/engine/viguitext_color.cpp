// Small accessors returning points.

struct VIPoint {
    VIPoint(const VIPoint &other) : x(other.x), y(other.y)
    {
    }
    int x;
    int y;
};

class VIWndEdit {
public:
    VIPoint UL() const;

    char pad0[0x38];
    VIPoint mUL;
};

VIPoint VIWndEdit::UL() const
{
    return mUL;
}
