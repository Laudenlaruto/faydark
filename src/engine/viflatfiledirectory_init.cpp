// VIFlatFileDirectory::Initialize.

extern "C" {
void free(void *ptr);
char *__wrap_strdup(const char *str);
}

class VIFlatFileDirectory {
public:
    void Initialize(VIFlatFileDirectory *parent, const char *name);

    char *mName;
    char pad4[0x14 - 4];
    VIFlatFileDirectory *mParent;
};

void VIFlatFileDirectory::Initialize(VIFlatFileDirectory *parent, const char *name)
{
    if (name) {
        mParent = parent;
        if (mName) {
            free(mName);
        }
        mName = __wrap_strdup(name);
    }
}
