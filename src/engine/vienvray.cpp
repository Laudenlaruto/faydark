// Small accessors of srs/VIEnvRay. The classes are partial: only the members these functions touch.

class VIEnvRay {
public:
    float GetHitTime() const;

    char pad0[0x38 - 0x0];
    float f38;
};

float VIEnvRay::GetHitTime() const
{
    return f38;
}
