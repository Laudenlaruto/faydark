// The network configuration library of the IOP: its lists, and the calls to eznetctl.

struct sceSifClientData { int unknown[10]; };

extern "C" {
extern int m_rpcRunning_01192C68;
extern int m_rpcRunning_01192C6C;
int printf(const char *format, ...) throw();
int sceSifCallRpc(sceSifClientData *client, unsigned int function, unsigned int mode, void *send, int send_size, void *receive, int receive_size, void (*end)(void *), void *end_parameter);

struct ezNetCnfCombination { char data[104]; };

struct ezNetCnfCombinationList {
    int listLength;             // 0x00
    int defaultNumber;          // 0x04
    char pad8[40];
    ezNetCnfCombination list[1];    // 0x30
};

int exitEzNetCnf()
{
    m_rpcRunning_01192C68 = 0;
    return 0;
}

#ifdef NONMATCHING
// 30/31 aligned: one beqz for our beqzl.
ezNetCnfCombination *ezNetCnfGetCombination(ezNetCnfCombinationList *pList, int number)
{
    if (!pList || pList->listLength == 0) {
        printf("ezNetCnfGetCombination: pList is empty\n");
        return 0;
    }
    if (number <= 0 || number > pList->listLength) {
        printf("ezNetCnfGetCombination: invalid Combination number (%d)\n", number);
        return 0;
    }
    return &pList->list[number - 1];
}
#endif

ezNetCnfCombination *ezNetCnfGetDefault(ezNetCnfCombinationList *pList)
{
    if (!pList || pList->listLength == 0) {
        printf("ezNetCnfGetDefault: pList is empty\n");
        return 0;
    }
    if ((unsigned int)pList->defaultNumber > (unsigned int)pList->listLength) {
        printf("ezNetCnfGetDefault: defaultNumber exceeds listLength (%d)\n", pList->defaultNumber);
        return 0;
    }
    return &pList->list[pList->defaultNumber - 1];
}

int exitEzNetCtl()
{
    m_rpcRunning_01192C6C = 0;
    return 0;
}
}
