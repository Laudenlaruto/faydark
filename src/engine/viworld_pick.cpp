// VIWorld::Pick.

class VIScenePickVars {
public:
    int mFrame;
};

class VIWorld {
public:
    int Pick(VIScenePickVars &vars);
    int Pick(int flags, VIScenePickVars &vars);

    char pad0[0x34];
    int f34;
    char pad38[0x44 - 0x38];
    int mFrame;
};

int VIWorld::Pick(VIScenePickVars &vars)
{
    int result = 0;
    vars.mFrame = mFrame;
    if (f34) {
        if (Pick(0, vars))
            result = 1;
    } else {
        result = Pick(0x40000000, vars) != 0;
    }
    mFrame++;
    return result;
}
