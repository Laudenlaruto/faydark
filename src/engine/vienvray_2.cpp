// Small accessors of srs/VIEnvRay_2. The classes are partial: only the members these functions touch.

class VIEnvRay {
public:
    int IsFirstCollide() const;

    char pad0[0x34 - 0x0];
    int f34;
};

int VIEnvRay::IsFirstCollide() const
{
    return f34;
}
