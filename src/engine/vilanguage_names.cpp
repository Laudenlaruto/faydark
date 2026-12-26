// VILanguage name tables.

extern "C" void _VIAssert(const char *expr, const char *file, int line);

enum VILanguageID { VILANGUAGEID_0, VILANGUAGEID_MAX = 8 };

class VILanguage {
public:
    static const char *IsoCode[];
    static const char *Name[];
    static const char *GetIsoCode(VILanguageID id);
    static const char *GetName(VILanguageID id);
};

const char *VILanguage::GetName(VILanguageID id)
{
    if ((unsigned int)id >= VILANGUAGEID_MAX) {
        _VIAssert("0 <= LanguageId && LanguageId < VILANGUAGEID_MAX", "../core/vilanguage.cpp", 0x3B);
    }
    return Name[id];
}

const char *VILanguage::GetIsoCode(VILanguageID id)
{
    if ((unsigned int)id >= VILANGUAGEID_MAX) {
        _VIAssert("0 <= LanguageId && LanguageId < VILANGUAGEID_MAX", "../core/vilanguage.cpp", 0x45);
    }
    return IsoCode[id];
}
