// srs/VIWndMcErr.

extern "C" int scePrintf(const char *format, ...);

class VIWndMcErr {
public:
    void Free();
};

void VIWndMcErr::Free()
{
    scePrintf("VIWndMcErr::Free()\n");
}

int VIIsMcSameSession()
{
    scePrintf("VIIsMcSameSessionId()\n");
    return 1;
}
