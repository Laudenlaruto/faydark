// textMessageProcess (unit main/keyboardGetNextKey), on its own: it reads the chat keys and edits the outgoing message.
#include "keyboard.h"

extern char netNetworkMode;
extern int chatOn;
extern int frontEndRunning;
signed char netGetLocalPlayerNmSafe(int n);
void textSend();
void *memmove(void *dst, const void *src, unsigned int n);

#ifdef NONMATCHING
// NONMATCHING: 95/163 aligned, size 0x28c vs 0x278 (the switch and the cursor updates are scheduled differently). Without a network game or chat the keys are thrown away; otherwise the
// received messages age, and the typed keys edit the outgoing one: backspace, enter (sends it), the cursor keys, delete.
void textMessageProcess()
{
    if (netNetworkMode == 0 || chatOn == 0) {
        while (keyboardGetNextKey() != -1) {
        }
        return;
    }
    if (frontEndRunning != 0)
        return;
    outMsg.b02 = netGetLocalPlayerNmSafe(0);
    for (int i = 0; i < 8; i++) {
        if (inMsg[i].b02 != -2)
            msgTimeout[i]++;
    }
    if (waiting != 0)
        return;
    int key;
    while ((key = keyboardGetNextTranslatedKey()) != -1) {
        switch (key) {
        case 8:
            if (outMsg.b01 != 0) {
                memmove(&outMsg.data[outMsg.b01 - 1], &outMsg.data[outMsg.b01], outMsg.type - outMsg.b01 + 1);
                outMsg.b01--;
                outMsg.type--;
            }
            break;
        case 13:
            if (outMsg.b02 != -1) {
                textSend();
                return;
            }
            break;
        case 17:
            if (outMsg.b01 != 0) {
                outMsg.data[outMsg.b01] = outMsg.data[outMsg.b01 - 1];
                outMsg.b01--;
            }
            break;
        case 18:
            if (outMsg.b01 != outMsg.type - 1) {
                outMsg.data[outMsg.b01] = outMsg.data[outMsg.b01 + 1];
                outMsg.b01++;
            }
            break;
        case 26:
            if (outMsg.b01 != outMsg.type - 1) {
                memmove(&outMsg.data[outMsg.b01 + 1], &outMsg.data[outMsg.b01 + 2], outMsg.type - outMsg.b01);
                outMsg.type--;
            }
            break;
        default:
            if (outMsg.type < 0x7A) {
                memmove(&outMsg.data[outMsg.b01 + 1], &outMsg.data[outMsg.b01], outMsg.type - outMsg.b01 + 1);
                outMsg.data[outMsg.b01++] = key;
                outMsg.type++;
            }
            break;
        }
    }
}
#endif
