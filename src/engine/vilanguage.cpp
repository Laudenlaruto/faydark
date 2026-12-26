// srs/VILanguage.

enum VILanguageID { kVILanguageEnglish };

class VILanguage {
public:
    static VILanguageID GetDefault();
    static void SetDefault(VILanguageID id);

    static VILanguageID Default;
};

VILanguageID VILanguage::GetDefault()
{
    return Default;
}

void VILanguage::SetDefault(VILanguageID id)
{
    Default = id;
}
