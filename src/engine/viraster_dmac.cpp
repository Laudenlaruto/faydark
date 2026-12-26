// VIRaster::InitDMACHandler.

extern "C" int AddDmacHandler(int cause, int (*handler)(int), int next);
extern "C" int EnableDmac(int cause);

int VIEERasterDMACHandler(int cause);

extern int VIEERasterDMACHandlerID[];

class VIRaster {
public:
    static int InitDMACHandler();
};

int VIRaster::InitDMACHandler()
{
    *(volatile int *)0x1000E010 = 1;
    int id = AddDmacHandler(1, VIEERasterDMACHandler, 0);
    VIEERasterDMACHandlerID[0] = id;
    if (id < 0)
        return -1;
    EnableDmac(1);
    return 0;
}
