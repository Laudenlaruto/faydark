// VILanguage::GetID.

extern "C" int strcmp(const char *a, const char *b);

class VILanguage {
public:
    static const char *Name[];
    static int GetID(const char *name);
};

int VILanguage::GetID(const char *name)
{
    for (int i = 0; i < 8; i++) {
        if (!strcmp(Name[i], name))
            return i;
    }
    return -1;
}
