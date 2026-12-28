// VIMovie: gives back what playing took.

struct VIMovieResources {
    void *f0;
    int f4;
    void *f8;
    void *fC;
    void *f10;
    int f14;
    void *f18;
    int f1C;
    void *iopBuffer;            // 0x20
    int f24;
    void *f28;
    void *iopAudio;             // 0x2C
};

extern VIMovieResources sResources;

extern "C" {
void free(void *p);
int sceSifFreeIopHeap(void *p);
}

void VIMovieShutdown()
{
    if (sResources.f0)
        free(sResources.f0);
    if (sResources.f8)
        free(sResources.f8);
    if (sResources.fC)
        free(sResources.fC);
    if (sResources.f10)
        free(sResources.f10);
    if (sResources.f18)
        free(sResources.f18);
    if (sResources.iopBuffer)
        sceSifFreeIopHeap(sResources.iopBuffer);
    if (sResources.f28)
        free(sResources.f28);
    if (sResources.iopAudio)
        sceSifFreeIopHeap(sResources.iopAudio);
}
