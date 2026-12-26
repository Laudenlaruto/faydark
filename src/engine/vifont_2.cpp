// srs/VIFont.

extern "C" unsigned int VIHashResourceID(const char *name);

enum VIResourceType { VIResourceFont = 0xC };
class VIResource;

class VIDictionary {
public:
    VIResource *FindTyped(unsigned int id, VIResourceType type, int &index);
};

class VIFont {
public:
    int FontLoaded(VIDictionary *dictionary);
    static char sm_FontName[];
};

int VIFont::FontLoaded(VIDictionary *dictionary)
{
    int index;
    return dictionary->FindTyped(VIHashResourceID(sm_FontName), VIResourceFont, index) != 0;
}
