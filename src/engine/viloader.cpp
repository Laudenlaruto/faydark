// Small members of srs/VILoader. The classes are partial: only the members these functions touch.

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
    int AllComplete();
    int IsResourceAvailable(int a0, unsigned int a1);
    int Find(int a0, unsigned int a1, unsigned long &a2, unsigned int &a3);
    int Load(int a0, unsigned int a1, unsigned long a2, unsigned int a3);
    int Load(int a0, unsigned long a1, unsigned int a2, int a3);
    int Load(int a0, unsigned int a1, unsigned long a2, unsigned int a3, int a4);
    int IsComplete(int a0);

    char pad0[0x680];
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
