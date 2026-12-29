// srs/VIFont.
#include "vidictionary.h"

extern "C" unsigned int VIHashResourceID(const char *name);


class VIFont {
public:
    int FontLoaded(VIDictionary *dictionary);
    static char sm_FontName[];
};

int VIFont::FontLoaded(VIDictionary *dictionary)
{
    int index;
    return dictionary->FindTyped(VIHashResourceID(sm_FontName), VIRESOURCE_FONT, index) != 0;
}
