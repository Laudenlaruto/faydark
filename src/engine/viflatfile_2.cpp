// srs/VIFlatFileStructure.

class VIFlatFile;

class VIFlatFileDirectory {
public:
    VIFlatFile *FindFile(const char *name);
};

class VIFlatFileStructure : public VIFlatFileDirectory {
public:
    VIFlatFile *FindFile(const char *path);
};

VIFlatFile *VIFlatFileStructure::FindFile(const char *path)
{
    if (!path)
        return 0;
    if (path[0] == '/')
        path++;
    return VIFlatFileDirectory::FindFile(path);
}
