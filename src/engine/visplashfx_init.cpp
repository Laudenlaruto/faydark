// The splash screen's bird: its texture. The classes are partial.

extern "C" unsigned int VIHashResourceID(const char *name);
void VISplashFxReset();

enum VIResourceType { VIResourceType0 };

class VIDictionary {
public:
    int Find(unsigned int id, VIResourceType &type, int &index);
};

class VIRaster {
public:
    int ReleaseSurface(int surface, VIDictionary &dictionary);
};

extern VIRaster *sRaster;
extern VIDictionary *sDictionary;
extern int sBirdTex;

int VISplashFxInit(VIRaster *raster, VIDictionary *dictionary)
{
    VIResourceType type;
    sRaster = raster;
    sDictionary = dictionary;
    sBirdTex = -1;
    if (!dictionary->Find(VIHashResourceID("Bird_Animation.tga"), type, sBirdTex))
        return -1;
    VISplashFxReset();
    return 0;
}

void VISplashFxFree()
{
    if (sBirdTex)
        sRaster->ReleaseSurface(sBirdTex, *sDictionary);
    sBirdTex = -1;
}
