// srs/VIScene: the queued shadows.

class VIScene {
public:
    int RenderShadows();
    int RenderShadow(int i);

    char pad0[0x1888];
    int shadows[128];               // 0x1888
    int numShadows;                 // 0x1A88
};

int VIScene::RenderShadows()
{
    for (int i = 0; i < numShadows; i++)
        RenderShadow(shadows[i]);
    return 0;
}
