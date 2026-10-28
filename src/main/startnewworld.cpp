// Unit main/startNewWorld: game startup and core loop helpers.
extern float coreInterfaceBrightness[4];
extern char cutMode;
void worldPlotRouteProcess(int);

void coreInterfaceFlare(int n)
{
    coreInterfaceBrightness[n] = 2.0f;
}

void plotRouteTask()
{
    if (cutMode != 0) {
        return;
    }
    worldPlotRouteProcess(0);
}
