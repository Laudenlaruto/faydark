// Small accessors of srs/VISoundSprite_2. The classes are partial: only the members these functions touch.

class VISoundSprite {
public:
    float Volume() const;

    char pad0[0x54 - 0x0];
    float f54;
};

float VISoundSprite::Volume() const
{
    return f54;
}
