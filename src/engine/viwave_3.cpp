// srs/VIWave.

class VIWave {
public:
    int Destroy();
    int Deallocate();
};

int VIWave::Destroy()
{
    return Deallocate() < 0 ? -1 : 0;
}
