// Unit main/keyboardGetNextKey (the keyboard and the text chat built on it).
#include "keyboard.h"

void keyboardFree() { vik.Free(); }

void keyboardRestart() { vik.Init(); }

// Starts the outgoing message as an empty one with room for 32 characters.
void initOutMsg()
{
    outMsg.type = 1;
    outMsg.data[0] = 32;
    outMsg.b01 = 0;
    outMsg.data[1] = 0;
}

// Files a received message as the newest one; if it is the one being typed, the typing starts over.
void textHandler(unsigned char *src, int n)
{
    int i;
    int same;
    for (i = 7; i > 0; i--) {
        inMsg[i] = inMsg[i - 1];
        msgTimeout[i] = msgTimeout[i - 1];
    }
    memcpy(inMsg, src, n);
    same = 0;
    if (inMsg[0].b02 == outMsg.b02 && inMsg[0].type == outMsg.type && inMsg[0].b01 == outMsg.b01) {
        same = memcmp(inMsg[0].data, outMsg.data, inMsg[0].type + 1) == 0;
    }
    if (same) {
        waiting = 0;
        outMsg.b01 = 0;
        outMsg.type = 1;
        outMsg.data[0] = 32;
        outMsg.data[1] = 0;
    }
    msgTimeout[0] = 0;
}

void textInitNet() { dataHandle = netRegisterMessageHandler(textHandler); }

// Maps a key code to the code its glyph has in the font; -1 for keys that have none.
int translate(int c)
{
    switch (c) {
    case 0x7B:
        c = 0x5B;
        break;
    case 0x7D:
        c = 0x5D;
        break;
    case 0x5B:
        c = 0x8A;
        break;
    case 0x5D:
        c = 0x8B;
        break;
    case 0x7E:
        c = 0x60;
        break;
    case 0x60:
        c = 0x27;
        break;
    case 0x7C:
        c = 0x8C;
        break;
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
        c = -1;
        break;
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x5C:
    case 0x5E:
    case 0x5F:
    case 0x61:
    case 0x62:
        break;
    }
    return c;
}

// Reads the next key; after an escape, the key that follows is turned into the code of the command it stands for.
int keyboardGetNextTranslatedKey()
{
    int c;
    if (inesc == 0) {
        c = keyboardGetNextKey();
        if (c == -1)
            return c;
        if (c == 27)
            inesc = 1;
        if (inesc == 0)
            return c;
    }
again:
    c = keyboardGetNextKey();
    if (c == -1)
        return c;
    if (c == 27)
        goto again;
    switch (c) {
    case 49:
        c = 131;
        break;
    case 50:
        c = 132;
        break;
    case 48:
        c = 133;
        break;
    case 57:
        c = 134;
        break;
    case 87:
    case 119:
        c = 129;
        break;
    case 65:
    case 97:
        c = 127;
        break;
    case 83:
    case 115:
        c = 128;
        break;
    case 90:
    case 122:
        c = 130;
        break;
    case 73:
    case 105:
        c = 124;
        break;
    case 74:
    case 106:
        c = 125;
        break;
    case 75:
    case 107:
        c = 123;
        break;
    case 77:
    case 109:
        c = 126;
        break;
    case 67:
    case 99:
        c = 136;
        break;
    case 66:
    case 98:
        c = 135;
        break;
    }
    inesc = 0;
    return c;
}

#ifdef NONMATCHING
// 7/10 aligned, size 0x24 vs 0x28: retail loads the byte unsigned (lbu) and then sign-extends it (sll/sra 24) before the
// 16-bit mask, a form no plain `char` read compiles to here (lb).
// Widens a C string into a UTF-16 buffer, terminator included.
void strcpy(unsigned short *dst, const char *src)
{
    int c;
    do {
        c = (signed char)*src++;
        *dst++ = c & 0xFFFF;
    } while ((c & 0xFFFF) != 0);
}
#endif
