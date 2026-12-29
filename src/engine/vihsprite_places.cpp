// VIHSprite: the places of its nodes, and what is done for the sprites that are attached to them. The classes are partial.
#define VIMATRIX44_CTOR
#include "vimath.h"
#include "vicontainers.h"

class VIPickSegment;
class VICamera;
class VICollSphere;
class VICollRay;
class VIQueryTriList;
class VIScene;

struct VISceneFilter {
    int unknown0[3];
    int attachment;             // 0x0C: the one that was hit
};

struct VIEmitterQuery {
    int unknown0[3];
    int sprite;                 // 0x0C
};

class VIRaster {
public:
    const VIMatrix44 &GetModelView() const;
    int SetModelView(const VIMatrix44 &matrix);
    void SetObjectBlends(int count, VIMatrix44 *matrices);
};

class VICollide {
public:
    const VIMatrix44 &GetWorld() const;
    int SetWorld(const VIMatrix44 &matrix);
};

class VISprite {
public:
    VISprite();

    int unknown0[15];

    virtual ~VISprite();        // the table is at 0x3C
    virtual int NeedsCopy(VIScene &scene);
    virtual int Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags);
    virtual int Collide(VICollSphere &sphere, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    virtual int Collide(VICollRay &ray, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    virtual int Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster);
    virtual int QueryEmitters(VIScene &scene, const VIMatrix44 &world, VIEmitterQuery &query);
    virtual int QueryIntersection(const VIBBox &box, VIQueryTriList &triangles, const VIMatrix44 &world, VIScene &scene);
};

class VIScene {
public:
    VISprite *Sprite(int index);
    int RasterSprite(VICamera &camera, int sprite, unsigned int flags);
    long GetTime();
};

// A place, a turn and a size.
struct VIHSpriteFrame {
    VIHSpriteFrame() { rotation.x = 0.0f; rotation.y = 0.0f; rotation.z = 0.0f; rotation.w = 1.0f; scale = 1.0f; position.Set(0.0f, 0.0f, 0.0f); }

    VIQuat rotation;            // 0x00
    float scale;                // 0x10
    VIVect3 position;           // 0x14
};

struct VIHSpriteNode {
    int parent;                 // 0x00
    int child;                  // 0x04: the first one
    int next;                   // 0x08: of the same parent
    int level;
    VIHSpriteFrame frame;       // 0x10: as it moves, in its parent
    VIMatrix44 place __attribute__((aligned(16)));      // 0x30: in the sprite
    VIVect3 size;               // 0x70
    VIHSpriteFrame bindPlace;   // 0x7C: in the sprite, as it was modelled
    VIMatrix44 fromBind __attribute__((aligned(16)));   // 0xA0
    VIHSpriteFrame bind;        // 0xE0: in its parent
};

struct VIHSpriteAttachment {
    int sprite;                 // 0x00
    int node;                   // 0x04: -1: the sprite itself has the weights of the nodes
};

struct VIHSpritePlay {
    int unknown0[24];
};

class VIHSprite : public VISprite {
public:
    virtual ~VIHSprite();
    int SetNodeBindPose(int node, const VIQuat &rotation, float scale, const VIVect3 &position);
    int CalcNodeTransform(int node, VIMatrix44 &world, VIScene &scene, VIMatrix44 &result);
    int Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags);
    int Collide(VICollSphere &sphere, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    int Collide(VICollRay &ray, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    int Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster);
    int QueryEmitters(VIScene &scene, const VIMatrix44 &world, VIEmitterQuery &query);
    int QueryIntersection(const VIBBox &box, VIQueryTriList &triangles, const VIMatrix44 &world, VIScene &scene);
    int UpdateCenterTransform(VIScene &scene);
    int ProcessHierarchy(int node, VIMatrix44 &parent);
    int ProcessUpHierarchy(int node);
    int SetBlendMatrices(VIRaster &raster);
    int ProcessHierarchy();

    int CalcLODLevelIndex(const VIMatrix44 &world);
    int CalcLODLevelIndex(VIPickSegment &segment, VIRaster &raster);
    int CalcTransAboutCenter(const VIMatrix44 &world, VIScene &scene, VIMatrix44 &result);
    int InterpTransAboutCenter(VIScene &scene, VIVect3 &at, VIHSpriteFrame &frame);
    int Process(int level, VIScene &scene);
    int ProcessPlayList(int level, VIScene &scene);
    int SetBindPose();

    VIVector<VIHSpriteNode> nodes;      // 0x040
    VIVector<VIMatrix44> blends;        // 0x04C
    int unknown58[2];
    VIPool<VIHSpriteAttachment> attachments;    // 0x060
    VIPool<VIHSpritePlay> plays;        // 0x078
    int unknown90[12];
    long centerTime;                    // 0x0C0
    long processTime;                   // 0x0C8
    float centerScale;                  // 0x0D0
    int unknownD4[27];
    VIMatrix44 center __attribute__((aligned(16)));     // 0x140
};

int VIHSprite::SetNodeBindPose(int node, const VIQuat &rotation, float scale, const VIVect3 &position)
{
    VIMatrix44 place;
    VIMatrix44 inParent;
    nodes[node].bindPlace.rotation = rotation;
    nodes[node].bindPlace.scale = scale;
    nodes[node].bindPlace.position = position;
    place.Transform(rotation, scale, position);
    nodes[node].fromBind.Invert(place);
    if (nodes[node].parent != -1) {
        inParent.Mul(place, nodes[nodes[node].parent].fromBind);
        inParent.ConvertTo(nodes[node].bind.rotation, nodes[node].bind.scale, nodes[node].bind.position);
    } else {
        nodes[node].bind.rotation = rotation;
        nodes[node].bind.scale = scale;
        nodes[node].bind.position = position;
    }
    return 0;
}

int VIHSprite::CalcNodeTransform(int node, VIMatrix44 &world, VIScene &scene, VIMatrix44 &result)
{
    VIMatrix44 place;
    VIMatrix44 unused;
    CalcTransAboutCenter(world, scene, place);
    if (scene.GetTime() != processTime) {
        if (plays.Size() > 0) {
            if (ProcessPlayList(CalcLODLevelIndex(world), scene) < 0)
                return -1;
            if (ProcessUpHierarchy(node) < 0)
                return -1;
        } else {
            if (SetBindPose() < 0)
                return -1;
        }
    }
    result.Mul(nodes[node].place, place);
    return 0;
}

int VIHSprite::Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags)
{
    int result = 0;
    VIMatrix44 world;
    VIMatrix44 place;
    if (Process(CalcLODLevelIndex(raster.GetModelView()), scene) < 0)
        return -1;
    CalcTransAboutCenter(raster.GetModelView(), scene, world);
    if (SetBlendMatrices(raster) < 0)
        return -1;
    for (int i = attachments.Begin(); i != attachments.End(); i = attachments.Next(i)) {
        if (attachments[i].node != -1) {
            place.Mul(nodes[attachments[i].node].place, world);
            raster.SetModelView(place);
            if (scene.RasterSprite(camera, attachments[i].sprite, flags))
                result = 1;
        } else {
            raster.SetModelView(world);
            if (scene.RasterSprite(camera, attachments[i].sprite, flags))
                result = 1;
        }
    }
    return result;
}

int VIHSprite::Collide(VICollSphere &sphere, VISceneFilter &filter, VIScene &scene, VICollide &collide)
{
    VIMatrix44 world;
    VIMatrix44 place;
    int result = 0;
    if (Process(-1, scene) < 0)
        return -1;
    CalcTransAboutCenter(collide.GetWorld(), scene, world);
    for (int i = attachments.Begin(); i != attachments.End(); i = attachments.Next(i)) {
        if (attachments[i].node != -1) {
            place.Mul(nodes[attachments[i].node].place, world);
            collide.SetWorld(place);
            if (scene.Sprite(attachments[i].sprite)->Collide(sphere, filter, scene, collide)) {
                result = 1;
                filter.attachment = i;
            }
        }
    }
    return result;
}

int VIHSprite::Collide(VICollRay &ray, VISceneFilter &filter, VIScene &scene, VICollide &collide)
{
    VIMatrix44 world;
    VIMatrix44 place;
    int result = 0;
    if (Process(-1, scene) < 0)
        return -1;
    CalcTransAboutCenter(collide.GetWorld(), scene, world);
    for (int i = attachments.Begin(); i != attachments.End(); i = attachments.Next(i)) {
        if (attachments[i].node != -1) {
            place.Mul(nodes[attachments[i].node].place, world);
            collide.SetWorld(place);
            if (scene.Sprite(attachments[i].sprite)->Collide(ray, filter, scene, collide)) {
                result = 1;
                filter.attachment = i;
            }
        }
    }
    return result;
}

int VIHSprite::Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster)
{
    VIMatrix44 world;
    VIMatrix44 place;
    int result = 0;
    if (Process(CalcLODLevelIndex(segment, raster), scene) < 0)
        return -1;
    CalcTransAboutCenter(raster.GetModelView(), scene, world);
    if (SetBlendMatrices(raster) < 0)
        return -1;
    for (int i = attachments.Begin(); i != attachments.End(); i = attachments.Next(i)) {
        if (attachments[i].node != -1) {
            place.Mul(nodes[attachments[i].node].place, world);
            raster.SetModelView(place);
            if (scene.Sprite(attachments[i].sprite)->Pick(segment, filter, scene, raster)) {
                result = 1;
                filter.attachment = i;
            }
        } else {
            raster.SetModelView(world);
            if (scene.Sprite(attachments[i].sprite)->Pick(segment, filter, scene, raster)) {
                result = 1;
                filter.attachment = i;
            }
        }
    }
    return result;
}

int VIHSprite::QueryEmitters(VIScene &scene, const VIMatrix44 &world, VIEmitterQuery &query)
{
    VIMatrix44 place;
    VIMatrix44 centered;
    if (Process(CalcLODLevelIndex(world), scene) < 0)
        return -1;
    CalcTransAboutCenter(world, scene, centered);
    for (int i = attachments.Begin(); i != attachments.End(); i = attachments.Next(i)) {
        if (attachments[i].node != -1) {
            place.Mul(nodes[attachments[i].node].place, centered);
            int sprite = attachments[i].sprite;
            query.sprite = sprite;
            if (scene.Sprite(sprite)->QueryEmitters(scene, place, query) < 0)
                return -1;
        }
    }
    return 0;
}

int VIHSprite::QueryIntersection(const VIBBox &box, VIQueryTriList &triangles, const VIMatrix44 &world, VIScene &scene)
{
    VIMatrix44 place;
    VIMatrix44 centered;
    if (Process(-1, scene) < 0)
        return -1;
    CalcTransAboutCenter(world, scene, centered);
    for (int i = attachments.Begin(); i != attachments.End(); i = attachments.Next(i)) {
        if (attachments[i].node != -1) {
            place.Mul(nodes[attachments[i].node].place, centered);
            if (scene.Sprite(attachments[i].sprite)->QueryIntersection(box, triangles, place, scene) < 0)
                return -1;
        }
    }
    return 0;
}

int VIHSprite::UpdateCenterTransform(VIScene &scene)
{
    VIVect3 at;
    VIMatrix44 a;
    VIMatrix44 b;
    VIHSpriteFrame frame;
    if (InterpTransAboutCenter(scene, at, frame) < 0)
        return -1;
    center.Scale(centerScale);
    a.Translate(VIVect3(-at.x, -at.y, -at.z));
    b.Mul(center, a);
    center.Transform(frame.rotation, frame.scale, frame.position);
    a.Mul(b, center);
    b.Translate(at);
    center.Mul(a, b);
    centerTime = scene.GetTime();
    return 0;
}

int VIHSprite::ProcessHierarchy(int node, VIMatrix44 &parent)
{
    VIMatrix44 inParent;
    VIVect3 size;
    VIHSpriteNode &n = nodes[node];
    size = n.size;
    size *= n.frame.scale;
    inParent.Transform(n.frame.rotation, size, n.frame.position);
    n.place.Mul(inParent, parent);
    for (int child = nodes[node].child; child != -1; child = nodes[child].next)
        if (ProcessHierarchy(child, n.place) < 0)
            return -1;
    return 0;
}

int VIHSprite::ProcessUpHierarchy(int index)
{
    VIMatrix44 inParent;
    VIVect3 size;
    VIHSpriteNode &node = nodes[index];
    if (node.parent == -1) {
        size = node.size;
        size *= node.frame.scale;
        node.place.Transform(node.frame.rotation, size, node.frame.position);
    } else {
        VIHSpriteNode &parent = nodes[node.parent];
        ProcessUpHierarchy(node.parent);
        size = node.size;
        size *= node.frame.scale;
        inParent.Transform(node.frame.rotation, size, node.frame.position);
        node.place.Mul(inParent, parent.place);
    }
    return 0;
}

int VIHSprite::SetBlendMatrices(VIRaster &raster)
{
    VIMatrix44 unused;
    int skinned = 0;
    int i;
    for (i = attachments.Begin(); i != attachments.End(); i = attachments.Next(i)) {
        if (attachments[i].node == -1) {
            skinned = 1;
            break;
        }
    }
    if (skinned) {
        for (i = 0; i < nodes.Size(); i++)
            blends[i].Mul(nodes[i].fromBind, nodes[i].place);
        raster.SetObjectBlends(nodes.Size(), &blends[0]);
    }
    return 0;
}

int VIHSprite::ProcessHierarchy()
{
    VIMatrix44 identity;
    identity.Identity();
    if (ProcessHierarchy(0, identity) < 0)
        return -1;
    return 0;
}
