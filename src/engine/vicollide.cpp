// Small accessors of srs/VICollide. The classes are partial: only the members these functions touch.

struct VICollBuffer {
    int f0;
    int refCount;
};
struct VICollBufferEntry {
    VICollBuffer *buffer;
    int f4;
    int f8;
};

struct VICollBufferPool {
    int f0;
    int f4;
    VICollBufferEntry *data;
    VICollBuffer *&operator[](int i) { return data[i].buffer; }
};
#include "vimath.h"

extern "C" void sceVu0CopyMatrix(void *, const void *);


extern "C" void *memcpy(void *, const void *, unsigned int);

class VICollide {
public:
    const char *GetWorld() const;
    int Close();
    int Clear();
    VICollBuffer *CollBuffer(int a0);
    int ShareCollBuffer(int a0);
    int Init();
    int Reset();
    int SetWorld(const VIMatrix44 &a0);
    int SetPreTranslations(int a0, VIVect3 *a1);

    char pad0[0x10 - 0x0];
    char f10;
    char pad11[0x50 - 0x11];
    char f50;
    char pad51[0x90 - 0x51];
    VIVect3 f90;
    char pad9C[0x210 - 0x9C];
    VICollBufferPool f210;
};

const char *VICollide::GetWorld() const
{
    return &f10;
}

int VICollide::Close()
{
    return Clear() < 0 ? -1 : 0;
}

VICollBuffer *VICollide::CollBuffer(int a0)
{
    return f210[a0];
}

int VICollide::ShareCollBuffer(int a0)
{
    f210[a0]->refCount++;
    return 0;
}

int VICollide::Init()
{
    ((VIMatrix44 *)&f10)->Identity();
    ((VIMatrix44 *)&f50)->Identity();
    return 0;
}

int VICollide::SetPreTranslations(int a0, VIVect3 *a1)
{
    memcpy(&f90, a1, a0 * sizeof(VIVect3));
    return 0;
}

int VICollide::Reset()
{
    if (Clear() < 0)
        return -1;
    ((VIMatrix44 *)&f10)->Identity();
    ((VIMatrix44 *)&f50)->Identity();
    return 0;
}

int VICollide::SetWorld(const VIMatrix44 &a0)
{
    sceVu0CopyMatrix((VIMatrix44 *)&f10, &a0);
    ((VIMatrix44 *)&f50)->InvertAffine(*(VIMatrix44 *)&f10);
    return 0;
}
