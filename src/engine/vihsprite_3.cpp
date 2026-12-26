// srs/VIHSprite.

class VIHSpriteAttachment;

template <class T> class VIPool {
public:
    int Size() const;
    int Begin() const;
};

class VIHSprite {
public:
    int GetFirstAttach() const;
    char unknown0[0x60];
    VIPool<VIHSpriteAttachment> attachments;
};

int VIHSprite::GetFirstAttach() const
{
    if (!attachments.Size())
        return -1;
    return attachments.Begin();
}
