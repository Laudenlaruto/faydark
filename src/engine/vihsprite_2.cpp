// Small accessors of srs/VIHSprite_2. The classes are partial: only the members these functions touch.

#include "vimath.h"
#include "vicontainers.h"
#include "vielements.h"

class VIHSprite {
public:
    int GetDefaultAnim();
    float GetDefaultScale() const;
    int Clear();
    int Init();
    int Root();
    int End();
    int First(int i);
    int Next(int i);
    int Prev(int i);
    int Parent(int i);
    int IsLeaf(int i);
    int SetNodeFixScale(int i, const VIVect3 &scale);
    int GetNodeFixScale(int i, VIVect3 &scale);
    int HasTripped(int i);
    int ResetTrigger(int i);
    int GetAttachSprite(int i) const;
    int GetAttachNode(int i) const;
    int IsPlaybackStopped(int i);
    int GetPlayAnimation(int i);
    float GetPlaySpeed(int i);
    float GetPlayRate(int i);
    int GetNumAttach() const;
    int SetPlayRate(int i, float rate);
    int PrecalcPlayback(int i);

    char pad0[0x40];
    VIVector<VIHSpriteNode> nodes;              // 0x40
    int unknown4C[3];
    VIArray<VIHSpriteTrigger> triggers;         // 0x58
    VIPool<VIHSpriteAttachment> attachments;    // 0x60
    VIPool<VIHSpritePlay> playbacks;            // 0x78
    char pad90[0xD0 - 0x78 - sizeof(VIPool<VIHSpritePlay>)];
    float fD0;
    char padD4[0x184 - 0xD4];
    int f184;
};

int VIHSprite::GetDefaultAnim()
{
    return f184;
}

float VIHSprite::GetDefaultScale() const
{
    return fD0;
}

int VIHSprite::Init()
{
    return Clear() < 0 ? -1 : 0;
}

int VIHSprite::Root()
{
    return nodes.size ? 0 : End();
}

int VIHSprite::End()
{
    return 0x7FFFFFFF;
}

int VIHSprite::First(int i)
{
    int n = nodes[i].firstChild;
    return n != -1 ? n : 0x7FFFFFFF;
}

int VIHSprite::Next(int i)
{
    int n = nodes[i].nextSibling;
    return n != -1 ? n : 0x7FFFFFFF;
}

int VIHSprite::Parent(int i)
{
    if (i)
        return 0x7FFFFFFF;
    return nodes[0].parent;
}

int VIHSprite::IsLeaf(int i)
{
    return nodes[i].firstChild == -1;
}

int VIHSprite::SetNodeFixScale(int i, const VIVect3 &scale)
{
    nodes[i].fixScale = scale;
    return 0;
}

int VIHSprite::GetNodeFixScale(int i, VIVect3 &scale)
{
    scale = nodes[i].fixScale;
    return 0;
}

int VIHSprite::HasTripped(int i)
{
    return triggers[i].second;
}

int VIHSprite::ResetTrigger(int i)
{
    triggers[i].second = 0;
    return 0;
}

int VIHSprite::GetAttachSprite(int i) const
{
    return attachments[i].sprite;
}

int VIHSprite::GetAttachNode(int i) const
{
    return attachments[i].node;
}

int VIHSprite::GetNumAttach() const
{
    return attachments.Size();
}

int VIHSprite::IsPlaybackStopped(int i)
{
    return playbacks[i].state == 3;
}

int VIHSprite::GetPlayAnimation(int i)
{
    return playbacks[i].anim;
}

float VIHSprite::GetPlaySpeed(int i)
{
    return playbacks[i].speed;
}

float VIHSprite::GetPlayRate(int i)
{
    return playbacks[i].rate;
}

int VIHSprite::SetPlayRate(int i, float rate)
{
    playbacks[i].rate = rate;
    return PrecalcPlayback(i) < 0 ? -1 : 0;
}


template VIArray<VIHSpriteTrigger>::VIArray();
template VIPool<VIHSpriteAttachment>::VIPool();
template VIPool<VIHSpritePlay>::VIPool();
template VIPool<VIHSpritePlayNode>::VIPool();
template int VIPool<VIHSpritePlay>::Size() const;
template int VIPool<VIHSpriteAttachment>::Begin() const;


template int VIPool<VIHSpriteAttachment>::Clear();
template int VIPool<VIHSpritePlay>::Clear();
template int VIPool<VIHSpritePlayNode>::Clear();

int VIHSprite::Prev(int i)
{
    int p = 0x7FFFFFFF;
    if (!i)
        return p;
    else {
        int n = nodes[i].firstChild;
        if (n != i) {
            p = n;
            while ((n = nodes[p].nextSibling) != i)
                p = n;
        }
        return n < 0 ? -1 : p;
    }
}
