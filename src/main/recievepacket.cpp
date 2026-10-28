// Unit main/recievePacket: voice/comm system.
int netGetLocalPlayerNmSafe(int n);
int netSendMessage(int handle, unsigned char *buf, int len);

extern int commPV;
extern int commSendmask;
extern int commStatusHandle;
extern int commNameMask;

void commSystemEnable()
{
    unsigned char mask = (1 << netGetLocalPlayerNmSafe(0)) | 0x80;
    netSendMessage(commStatusHandle, &mask, 1);
    commNameMask = 0;
}

void commSystemDisable()
{
    unsigned char mask = 1 << netGetLocalPlayerNmSafe(0);
    netSendMessage(commStatusHandle, &mask, 1);
    commNameMask = 0;
}

void commSetPlaybackVolume(int v) { commPV = v; }

void commSetLocalEcho(int on)
{
    if (on != 0) {
        int playerNum = netGetLocalPlayerNmSafe(0);
        commSendmask |= 1 << playerNum;
    } else {
        int playerNum = netGetLocalPlayerNmSafe(0);
        commSendmask &= ~(1 << playerNum);
    }
}
