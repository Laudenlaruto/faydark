// Small members of srs/VILoader. The classes are partial: only the members these functions touch.
#include "vifile.h"

struct VILoaderTrans;

template <class T> class VIPool {
public:
    int End() const;
};

struct VILoaderRequest {
    int state;
    char pad4[0x38 - 0x4];
};

class VILoader {
public:
    // an archive that is open: the file, and where each resource stands in it
    struct Archive {
        VIFile file;            // 0x00
        int dir[2];             // 0xC0: VIArray<VIResourceElem>
    };

    int Open(int a0, const char *a1);
    int Close(int a0);
    int AllComplete();
    int IsResourceAvailable(int a0, unsigned int a1);
    int Find(int a0, unsigned int a1, unsigned long &a2, unsigned int &a3);
    int Load(int a0, unsigned int a1, unsigned long a2, unsigned int a3);
    int Load(int a0, unsigned long a1, unsigned int a2, int a3);
    int Load(int a0, unsigned int a1, unsigned long a2, unsigned int a3, int a4);
    int IsComplete(int a0);

    int f0;
    Archive *archives;
    char pad8[0x680 - 0x8];
    int f680;
    char f684[0x8];
    VILoaderRequest *requests;  // 0x68C
};

int VILoader::AllComplete()
{
    return f680 == ((const VIPool<VILoaderTrans> *)f684)->End();
}

int VILoader::IsResourceAvailable(int a0, unsigned int a1)
{
    unsigned long r0;
    unsigned int r1;
    return Find(a0, a1, r0, r1) != 0;
}

int VILoader::Load(int a0, unsigned int a1, unsigned long a2, unsigned int a3)
{
    return Load(a0, a1, a2, a3, -1);
}

int VILoader::Load(int a0, unsigned long a1, unsigned int a2, int a3)
{
    return Load(a0, 0, a1, a2, a3);
}

int VILoader::IsComplete(int a0)
{
    VILoaderRequest *r = &requests[a0];
    return r->state == 3;
}

int VILoader::Open(int a0, const char *a1)
{
    return archives[a0].file.Open(a1, 0x61) < 0 ? -1 : 0;
}

int VILoader::Close(int a0)
{
    return archives[a0].file.Close() < 0 ? -1 : 0;
}
