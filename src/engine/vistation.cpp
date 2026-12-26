// Small members of srs/VIStation. The class is partial: only the members these functions touch.

class VISoundDevice {
public:
    int IsPlaying(int a0);
};

class VIStation {
public:
    int CheckSound(int a0);

    char pad0[0x56A8];
    VISoundDevice f56A8;
};

int VIStation::CheckSound(int a0)
{
    return f56A8.IsPlaying(a0) != 0;
}
