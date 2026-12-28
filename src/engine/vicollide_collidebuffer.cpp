// VICollide: a sphere or a ray against the triangles of a packed collision buffer (positions with a group each). The classes are partial.
#define VIBBOX_CTOR
#include "vimath.h"

struct VIVect3S16 {
    short x, y, z;
};

class VICollSphere {
public:
    char pad0[0x30];
    float speed;                // 0x30
};

class VICollRay {
public:
    char pad0[0x30];
    float speed;                // 0x30
};

class VICollBuffer {
public:
    struct Face {
        int strips;             // 0x00
        int vertices;           // 0x04
        VIBBox box;             // 0x08
    };

    struct Strip {
        short material;         // 0x00
        short count;            // 0x02
        VIBBox box;             // 0x04
    };

    struct VertexPackVGF {
        VIVect3S16 at;          // 0x00
        signed char group;      // 0x06
        signed char material;     // 0x07
    };

    char pad0[8];
    int type;                   // 0x08
    int fC;
    float scale;                // 0x10
    VIBBox box;                 // 0x14
    int numFaces;               // 0x2C
    int stripsMax;              // 0x30
    int numStrips;              // 0x34
    int verticesMax;            // 0x38
    int numVertices;            // 0x3C
    int facesMax;               // 0x40
    Face *faces;                // 0x44
    Strip *strips;              // 0x48
    void *vertices;             // 0x4C
};

class VICollide {
public:
    int Cull(VICollSphere &sphere, VIBBox &box);
    int Cull(VICollRay &ray, VIBBox &box);
    int Collide(VICollSphere &sphere, int material, VIVect3 &a, VIVect3 &b, VIVect3 &c);
    int Collide(VICollRay &ray, int material, VIVect3 &a, VIVect3 &b, VIVect3 &c);
    int CollideBufferPackVGF(VICollSphere &sphere, VICollBuffer &buffer);
    int CollideBufferPackVGF(VICollRay &ray, VICollBuffer &buffer);

    int numBuffers;             // 0x00: tested so far
    char pad4[0x10 - 4];
    VIMatrix44 matrix;          // 0x10
    char pad50[0x90 - 0x50];
    VIVect3 groups[32];         // 0x90
};

int VICollide::CollideBufferPackVGF(VICollSphere &sphere, VICollBuffer &buffer)
{
    VIVect3 a, b, c;
    int strip, vertex, f, left, count, flip, material;
    VICollBuffer::VertexPackVGF *vertices;
    int hit = 0;

    if (Cull(sphere, buffer.box))
        return 0;
    if (sphere.speed == 0.0f)
        return 0;
    numBuffers++;
    vertices = (VICollBuffer::VertexPackVGF *)buffer.vertices;
    vertex = 0;
    strip = 0;
    for (f = 0; f < buffer.numFaces; f++) {
        if (!Cull(sphere, buffer.faces[f].box)) {
            left = buffer.faces[f].strips;
            while (left) {
                if (!Cull(sphere, buffer.strips[strip].box)) {
                    VICollBuffer::VertexPackVGF *first = &vertices[vertex];
                    vertex++;
                    VICollBuffer::VertexPackVGF *second = &vertices[vertex];
                    vertex++;
                    flip = 0;
                    material = buffer.strips[strip].material;
                    count = buffer.strips[strip].count;
                    count -= 2;
                    b.Set(first->at.x * buffer.scale, first->at.y * buffer.scale, first->at.z * buffer.scale);
                    b += groups[first->group];
                    c.Set(second->at.x * buffer.scale, second->at.y * buffer.scale, second->at.z * buffer.scale);
                    c += groups[second->group];
                    while (count) {
                        VICollBuffer::VertexPackVGF *from = &vertices[vertex];
                        vertex++;
                        a = b;
                        b = c;
                        c.Set(from->at.x * buffer.scale, from->at.y * buffer.scale, from->at.z * buffer.scale);
                        c += groups[from->group];
                        if (!flip) {
                            if (Collide(sphere, material, a, b, c))
                                hit = 1;
                        } else {
                            if (Collide(sphere, material, b, a, c))
                                hit = 1;
                        }
                        flip = 1 - flip;
                        count--;
                    }
                } else {
                    vertex += buffer.strips[strip].count;
                }
                strip++;
                left--;
            }
        } else {
            strip += buffer.faces[f].strips;
            vertex += buffer.faces[f].vertices;
        }
    }
    return hit;
}

int VICollide::CollideBufferPackVGF(VICollRay &ray, VICollBuffer &buffer)
{
    VIVect3 a, b, c;
    int strip, vertex, f, left, count, flip, material;
    VICollBuffer::VertexPackVGF *vertices;
    int hit = 0;

    if (Cull(ray, buffer.box))
        return 0;
    if (ray.speed == 0.0f)
        return 0;
    numBuffers++;
    vertices = (VICollBuffer::VertexPackVGF *)buffer.vertices;
    vertex = 0;
    strip = 0;
    for (f = 0; f < buffer.numFaces; f++) {
        if (!Cull(ray, buffer.faces[f].box)) {
            left = buffer.faces[f].strips;
            while (left) {
                if (!Cull(ray, buffer.strips[strip].box)) {
                    VICollBuffer::VertexPackVGF *first = &vertices[vertex];
                    vertex++;
                    VICollBuffer::VertexPackVGF *second = &vertices[vertex];
                    vertex++;
                    flip = 0;
                    material = buffer.strips[strip].material;
                    count = buffer.strips[strip].count;
                    count -= 2;
                    b.Set(first->at.x * buffer.scale, first->at.y * buffer.scale, first->at.z * buffer.scale);
                    b += groups[first->group];
                    c.Set(second->at.x * buffer.scale, second->at.y * buffer.scale, second->at.z * buffer.scale);
                    c += groups[second->group];
                    while (count) {
                        VICollBuffer::VertexPackVGF *from = &vertices[vertex];
                        vertex++;
                        a = b;
                        b = c;
                        c.Set(from->at.x * buffer.scale, from->at.y * buffer.scale, from->at.z * buffer.scale);
                        c += groups[from->group];
                        if (!flip) {
                            if (Collide(ray, material, a, b, c))
                                hit = 1;
                        } else {
                            if (Collide(ray, material, b, a, c))
                                hit = 1;
                        }
                        flip = 1 - flip;
                        count--;
                    }
                } else {
                    vertex += buffer.strips[strip].count;
                }
                strip++;
                left--;
            }
        } else {
            strip += buffer.faces[f].strips;
            vertex += buffer.faces[f].vertices;
        }
    }
    return hit;
}
