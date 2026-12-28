// The containers of VIHSprite, with the layout of what is in them.
#define VIPOOL_CALL_DESTROYPOOL
#include "vicontainers.h"

// As in vimath.h, but retail calls the members of the matrix here.
class VIVect3 {
public:
    VIVect3() { x = 0.0f; y = 0.0f; z = 0.0f; }
    VIVect3(const VIVect3 &v) { x = v.x; y = v.y; z = v.z; }
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }

    float x, y, z;
};

class VIQuat {
public:
    VIQuat() { x = 0.0f; y = 0.0f; z = 0.0f; w = 0.0f; }
    VIQuat(const VIQuat &q) { x = q.x; y = q.y; z = q.z; w = q.w; }

    float x, y, z, w;
};

class VIMatrix44 {
public:
    VIMatrix44(const VIMatrix44 &matrix);
    ~VIMatrix44();

    float row[4][4];
} __attribute__((aligned(16)));

// A place, a turn and a size.
struct VIHSpriteFrame {
    VIHSpriteFrame() { rotation.x = 0.0f; rotation.y = 0.0f; rotation.z = 0.0f; rotation.w = 1.0f; scale = 1.0f; position.Set(0.0f, 0.0f, 0.0f); }

    VIQuat rotation;            // 0x00
    float scale;                // 0x10
    VIVect3 position;           // 0x14
};

struct VIHSpriteAttachment {
    int sprite;                 // 0x00
    int node;                   // 0x04
};

struct VIHSpritePlay {
    int unknown0[6];
    long f18;                   // 0x18
    int unknown20[8];
    long f40;                   // 0x40
    int unknown48[6];
};

struct VIHSpritePlayNode {
    int f0;
    int f4;
    int f8;
    VIHSpriteFrame frame;       // 0x0C
};

struct VIHSpriteTrigger {
    VIHSpriteTrigger() { f0 = 0; f4 = 0; f8 = 0; }

    int f0;
    int f4;
    long f8;
};

struct VIHSpriteNode {
    int parent;                 // 0x00
    int child;                  // 0x04
    int next;                   // 0x08
    int fC;
    VIHSpriteFrame f10;
    VIMatrix44 f30;
    VIVect3 f70;
    VIHSpriteFrame f7C;
    VIMatrix44 fA0;
    VIHSpriteFrame fE0;
};

// In the order that expands in each what retail has expanded there.
template int VIPool<VIHSpritePlayNode>::Add();
template int VIPool<VIHSpritePlayNode>::LinkFreeChain(int);
template int VIPool<VIHSpriteAttachment>::Erase(int);
template int VIPool<VIHSpriteAttachment>::Allocate();
template int VIPool<VIHSpritePlay>::Allocate();
template int VIPool<VIHSpritePlayNode>::Next(int) const;
template int VIPool<VIHSpritePlayNode>::Clear();
#ifdef NONMATCHING
// 100/128: retail copies the first number of a node after all others.
template int VIPool<VIHSpritePlayNode>::Init(const VIPool<VIHSpritePlayNode> &);
#endif
template int VIPool<VIHSpritePlayNode>::DestroyPool();
#ifdef NONMATCHING
// 78/114: the same.
template int VIPool<VIHSpritePlayNode>::Allocate();
#endif
template int VIPool<VIHSpritePlayNode>::End() const;
template int VIPool<VIHSpritePlayNode>::Begin() const;
template int VIArray<VIHSpriteTrigger>::Clear();
template int VIArray<VIHSpriteTrigger>::Init(const VIArray<VIHSpriteTrigger> &);
template int VIVector<VIMatrix44>::Clear();
template int VIVector<VIMatrix44>::Init(const VIVector<VIMatrix44> &);
template int VIVector<VIHSpriteNode>::Clear();
template int VIVector<VIHSpriteNode>::Init(const VIVector<VIHSpriteNode> &);
template int VIVector<VIMatrix44>::DestroyPool();
template int VIVector<VIMatrix44>::Allocate();
template int VIVector<VIHSpriteNode>::Allocate();
template int VIPool<VIHSpriteAttachment>::End() const;
template int VIPool<VIHSpriteAttachment>::Begin() const;
template int VIPool<VIHSpriteAttachment>::Next(int) const;
template int VIPool<VIHSpriteAttachment>::Clear();
template int VIPool<VIHSpriteAttachment>::Init(const VIPool<VIHSpriteAttachment> &);
template int VIPool<VIHSpritePlay>::End() const;
template int VIPool<VIHSpritePlay>::Begin() const;
template int VIPool<VIHSpritePlay>::Next(int) const;
template int VIPool<VIHSpritePlay>::Clear();
template int VIPool<VIHSpritePlay>::Init(const VIPool<VIHSpritePlay> &);
