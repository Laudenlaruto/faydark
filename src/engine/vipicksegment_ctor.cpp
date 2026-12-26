// VIPickSegment constructor.

class VIPickVector {
public:
    float x;
    float y;
    float z;

    void Clear()
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
};

class VIPickPlane {
public:
    float x;
    float y;
    float z;
    float w;

    void Clear()
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        w = 0.0f;
    }
};

class VIPickSegment {
public:
    VIPickSegment();

    VIPickVector mStart;
    VIPickVector mEnd;
    VIPickVector mDirection;
    VIPickVector mHit;
    char pad30[0x3C - 0x30];
    int f3C;
    VIPickVector mNormal;
    VIPickPlane mPlane;
};

VIPickSegment::VIPickSegment()
{
    mStart.Clear();
    f3C = -1;
    mEnd.Clear();
    mDirection.Clear();
    mHit.Clear();
    mNormal.Clear();
    mPlane.Clear();
}
