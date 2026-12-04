// Unit main/keyboardGetNextKey (the keyboard and the text chat built on it).
#include "keyboard.h"

void keyboardFree() { vik.Free(); }

void keyboardRestart() { vik.Init(); }

// Starts the outgoing message as an empty one with room for 32 characters.
void initOutMsg()
{
    outMsg.type = 1;
    outMsg.length = 32;
    outMsg.b01 = 0;
    outMsg.b04 = 0;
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
