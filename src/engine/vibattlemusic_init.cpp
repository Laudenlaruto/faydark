// srs/VIBattleMusic: Init. The class is partial.

class VIScene;

class VIBattleMusic {
public:
    int Init(VIScene *newScene);

    VIScene *scene;             // 0x00
    int f4;
    int playing;                // 0x08
    int fC;
    float step;                 // 0x10
    int f14;
    int f18;
    int handle;                 // 0x1C
};

int VIBattleMusic::Init(VIScene *newScene)
{
    scene = newScene;
    playing = 0;
    fC = 0;
    f18 = f4 = -1;
    handle = -1;
    step = 0.01f;
    return 0;
}
