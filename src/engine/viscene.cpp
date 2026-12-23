// Small accessors of srs/VIScene. The classes are partial: only the members these functions touch.

class VIScene {
public:
    long long GetTime();
    void ClearShadowQueue();
    int GetNullSprite();
    int GetLightUISprite();
    int GetSoundUISprite();
    int GetParticleUISprite();
    int GetPointUISprite();
    int GetStreamAudioUISprite();
    int GetRadialFloraMode() const;
    int GetWorldGridNumRows();
    int GetWorldGridNumCols();
    float GetWorldGridSize();
    char *GetWorldBBox();
    int GetActorBBoxDrawStyle() const;

    char pad0[0x4 - 0x0];
    char f4;
    char pad5[0x1C - 0x5];
    int f1C;
    int f20;
    float f24;
    char pad28[0x464 - 0x28];
    int f464;
    int f468;
    int f46C;
    int f470;
    int f474;
    int f478;
    char pad47C[0x480 - 0x47C];
    long long f480;
    char pad488[0x1A88 - 0x488];
    int f1A88;
    char pad1A8C[0x2A78 - 0x1A8C];
    int f2A78;
    char pad2A7C[0x4B94 - 0x2A7C];
    int f4B94;
};

long long VIScene::GetTime()
{
    return f480;
}

void VIScene::ClearShadowQueue()
{
    f1A88 = 0;
}

int VIScene::GetNullSprite()
{
    return f464;
}

int VIScene::GetLightUISprite()
{
    return f46C;
}

int VIScene::GetSoundUISprite()
{
    return f468;
}

int VIScene::GetParticleUISprite()
{
    return f470;
}

int VIScene::GetPointUISprite()
{
    return f474;
}

int VIScene::GetStreamAudioUISprite()
{
    return f478;
}

int VIScene::GetRadialFloraMode() const
{
    return f4B94;
}

int VIScene::GetWorldGridNumRows()
{
    return f1C;
}

int VIScene::GetWorldGridNumCols()
{
    return f20;
}

float VIScene::GetWorldGridSize()
{
    return f24;
}

char *VIScene::GetWorldBBox()
{
    return &f4;
}

int VIScene::GetActorBBoxDrawStyle() const
{
    return f2A78;
}
