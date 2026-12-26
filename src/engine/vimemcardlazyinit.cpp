// srs/VIMemCardLazyInit.

extern "C" int sceMcFormat(int port, int slot);
extern "C" int sceMcSync(int mode, int *command, int *result);

int VIMemCardFormat()
{
    int command;
    int result;
    sceMcFormat(0, 0);
    sceMcSync(0, &command, &result);
    return result ? -1 : 0;
}
