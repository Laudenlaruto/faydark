// Small members of srs/VIStaticLighting. The class is partial: only the members these functions touch.

template <class T> class VIArray {
public:
    int Init(int);
};

class VIStaticLighting {
public:
    int Init(int a0);

    char pad0[0x8 - 0x0];
    char f8;
};

int VIStaticLighting::Init(int a0)
{
    return ((VIArray<int> *)&f8)->Init(a0) < 0 ? -1 : 0;
}
