// Attachment members of srs/VIHSprite. The classes are partial: only the members these
// functions touch.

class VIScene {
public:
    int ShareSprite(int);
    int ReleaseSprite(int);
};

struct VIHSpriteAttachment {
    int sprite;
    int node;
    int pad8[2];
};

template <class T> class VIPool {
public:
    int Add(const T &);
    int Erase(int);
    int Begin() const;
    int End() const;
    int Next(int) const;
    int Prev(int) const;
    int Size() const;
    T &operator[](int i) { return data[i]; }

    int pad0[2];
    T *data;
    int padC[3];
};

class VIHSprite {
public:
    int AttachSkin(int, VIScene &);
    int Attach(int, int, VIScene &);
    int Detach(int, VIScene &);
    int GetNextAttach(int) const;
    int GetPrevAttach(int) const;
    int GetLastAttach() const;

    char pad0[0x60];
    VIPool<VIHSpriteAttachment> attachments;
};

int VIHSprite::AttachSkin(int sprite, VIScene &scene)
{
    if (scene.ShareSprite(sprite) < 0)
        return -1;
    VIHSpriteAttachment attachment;
    attachment.sprite = sprite;
    attachment.node = -1;
    return attachments.Add(attachment);
}

int VIHSprite::Attach(int sprite, int node, VIScene &scene)
{
    if (scene.ShareSprite(sprite) < 0)
        return -1;
    VIHSpriteAttachment attachment;
    attachment.node = node;
    attachment.sprite = sprite;
    return attachments.Add(attachment);
}

int VIHSprite::Detach(int index, VIScene &scene)
{
    if (scene.ReleaseSprite(attachments[index].sprite) < 0)
        return -1;
    return attachments.Erase(index);
}

int VIHSprite::GetNextAttach(int index) const
{
    if (attachments.Next(index) == attachments.End())
        return -1;
    return attachments.Next(index);
}

int VIHSprite::GetPrevAttach(int index) const
{
    if (index == attachments.Begin())
        return -1;
    return attachments.Prev(index);
}

int VIHSprite::GetLastAttach() const
{
    if (!attachments.Size())
        return -1;
    return attachments.Prev(attachments.End());
}
