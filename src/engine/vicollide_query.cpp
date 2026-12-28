// VICollide: Query, by the kind of buffer. The classes are partial.

class VIBBox;
class VIQueryTriList;

class VICollBuffer {
public:
    int pad0[2];
    int type;                   // 0x08
};

class VICollide {
public:
    int Query(const VIBBox &a, const VIBBox &b, VIQueryTriList &list, VICollBuffer &buffer);
    int QueryBufferV(const VIBBox &a, const VIBBox &b, VIQueryTriList &list, VICollBuffer &buffer);
    int QueryBufferPackV(const VIBBox &a, const VIBBox &b, VIQueryTriList &list, VICollBuffer &buffer);
    int QueryBufferPackVGF(const VIBBox &a, const VIBBox &b, VIQueryTriList &list, VICollBuffer &buffer);
};

int VICollide::Query(const VIBBox &a, const VIBBox &b, VIQueryTriList &list, VICollBuffer &buffer)
{
    switch (buffer.type) {
    case 0:
        return QueryBufferV(a, b, list, buffer);
    case 1:
        return QueryBufferPackV(a, b, list, buffer);
    case 3:
        return QueryBufferPackVGF(a, b, list, buffer);
    default:
        return -1;
    }
}
