// Small members of srs/VIFlatFileDirectory. The classes are partial: only the members these functions touch.

class VIFlatFile;

template <class T> class VIList {
public:
    void Add(const T &item);
};

class VIFlatFileDirectory {
public:
    void AddFile(VIFlatFile *a0);

    char pad0[0x18];
    char files[0x4];            // 0x18: VIList<VIFlatFile *>
};

void VIFlatFileDirectory::AddFile(VIFlatFile *a0)
{
    if (a0)
        ((VIList<VIFlatFile *> *)files)->Add(a0);
}
