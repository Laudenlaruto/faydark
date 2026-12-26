// srs/VIQueryTriList.

class VIQueryTriList {
public:
    int Clear();
    int f0;
    int f4;
    char *data;
};

int VIQueryTriList::Clear()
{
    if (data) {
        delete[] data;
        data = 0;
    }
    f0 = 0;
    f4 = 0;
    return 0;
}
