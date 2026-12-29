// VIWndSplash: the network configuration that is chosen. The classes are partial.

struct ezNetCnfCombination { int data[26]; };

class VIWndSplash {
public:
    ezNetCnfCombination NetCnfCombination();

    struct Configuration {
        ezNetCnfCombination combination;
        int unknown68[129];
    };

    char pad0[2332];
    int chosen;                 // 0x091C
    char pad920[6436 - 2336];
    Configuration configurations[8];    // 0x1924
};

ezNetCnfCombination VIWndSplash::NetCnfCombination()
{
    return configurations[chosen].combination;
}
