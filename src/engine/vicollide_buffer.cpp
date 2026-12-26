// srs/VICollide: sweeping a sphere against a collision buffer, by buffer type.

class VICollSphere;

class VICollBuffer {
public:
    int unknown0[2];
    int type;                       // 0x08
};

class VICollide {
public:
    int Collide(VICollSphere &sphere, VICollBuffer &buffer);
    int CollideBufferV(VICollSphere &sphere, VICollBuffer &buffer);
    int CollideBufferPackV(VICollSphere &sphere, VICollBuffer &buffer);
    int CollideBufferPackVGF(VICollSphere &sphere, VICollBuffer &buffer);
};

int VICollide::Collide(VICollSphere &sphere, VICollBuffer &buffer)
{
    switch (buffer.type) {
    case 0:
        return CollideBufferV(sphere, buffer);
    case 1:
        return CollideBufferPackV(sphere, buffer);
    case 3:
        return CollideBufferPackVGF(sphere, buffer);
    }
    return -1;
}
