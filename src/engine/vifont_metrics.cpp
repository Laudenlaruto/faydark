// srs/VIFont: measuring text in the engine's own font. The classes are partial.

extern "C" unsigned int VIHashResourceID(const char *name);

enum VIResourceType { VIResourceType0, VIResourceFont = 12 };

class VIDictionary {
public:
    int FindTyped(unsigned int id, VIResourceType type, int &index);
};

class VIRaster {
public:
    int GetPointSize(int font);
    int GetStringWidth(int font, const char *text);
    int GetStringWidth(int font, const unsigned short *text);
    int GetWidth(int font, unsigned short character);
};

class VIFont {
public:
    int GetHeight(VIRaster *raster, VIDictionary *dictionary);
    int GetStringWidth(VIRaster *raster, VIDictionary *dictionary, const char *text);
    int GetStringWidth(VIRaster *raster, VIDictionary *dictionary, const unsigned short *text);
    int GetCharacterWidth(VIRaster *raster, VIDictionary *dictionary, unsigned short character);

    static char sm_FontName[];
};

int VIFont::GetHeight(VIRaster *raster, VIDictionary *dictionary)
{
    int height = 0;
    if (dictionary) {
        static unsigned int ResourceID;
        int font;
        ResourceID = VIHashResourceID(sm_FontName);
        if (dictionary->FindTyped(ResourceID, VIResourceFont, font))
            height = raster->GetPointSize(font);
    }
    return height;
}

int VIFont::GetStringWidth(VIRaster *raster, VIDictionary *dictionary, const char *text)
{
    int width = 0;
    if (dictionary) {
        static unsigned int ResourceID;
        int font;
        ResourceID = VIHashResourceID(sm_FontName);
        if (dictionary->FindTyped(ResourceID, VIResourceFont, font))
            width = raster->GetStringWidth(font, text);
    }
    return width;
}

int VIFont::GetStringWidth(VIRaster *raster, VIDictionary *dictionary, const unsigned short *text)
{
    int width = 0;
    if (dictionary) {
        static unsigned int ResourceID;
        int font;
        ResourceID = VIHashResourceID(sm_FontName);
        if (dictionary->FindTyped(ResourceID, VIResourceFont, font))
            width = raster->GetStringWidth(font, text);
    }
    return width;
}

int VIFont::GetCharacterWidth(VIRaster *raster, VIDictionary *dictionary, unsigned short character)
{
    int width = 0;
    if (dictionary) {
        static unsigned int ResourceID;
        int font;
        ResourceID = VIHashResourceID(sm_FontName);
        if (dictionary->FindTyped(ResourceID, VIResourceFont, font))
            width = raster->GetWidth(font, character);
    }
    return width;
}
