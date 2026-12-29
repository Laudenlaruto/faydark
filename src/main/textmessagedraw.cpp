// textMessageDraw (unit main/keyboardGetNextKey), on its own: it draws the chat lines.
#include "keyboard.h"

struct Font;
extern int drawFrameNm;
void fontStart(Font *font, int a, unsigned int color, int b);
void fontEnd();

extern char netNetworkMode;
extern int chatOn;
extern int frontEndRunning;
extern Font *smallFont;
extern char player[];
int DLG_Active(void);
unsigned playerGetMarkerColor(int p, int alpha);
int drawUpFrom(int x, int y, const unsigned char *text, const unsigned char *name, int width, unsigned int color);

#ifdef NONMATCHING
// 154 of 168 (172 with ours; retail has one call of drawUpFrom for the received messages, ours two). Left: that call (0x002CB148 to 0x002CB188), and the 600 of
// the fading, which retail loads before it asks for the age (0x002CB0CC).
// The colour at half brightness.
static inline unsigned int dim(unsigned int c)
{
    return ((c & 0xFF) >> 1) | ((((c >> 16 & 0xFF) >> 1) << 16) | (c >> 1 & 0x7F00)) | ((c >> 24) << 24);
}

// Draws a message, with its cursor blinking once a second, so that it ends at `y`. Returns where it begins.
inline int drawMessage(msg &m, int y, char *who, unsigned int color)
{
    if (m.b01 != 0xFF) {
        int off = drawFrameNm % 60 / 30 == 0;
        m.data[m.b01] = off + 0x8C;
    }
    if (!who && m.type == 1)
        return drawUpFrom(20, y, 0, 0, 600, color);
    return drawUpFrom(20, y, (unsigned char *)m.data, (unsigned char *)who, 600, color);
}

// The same for one that has come in, as long as it is not too old; it fades out in its last two seconds.
inline int drawReceived(msg &m, int y, char *who, int age)
{
    if (age >= 601)
        return y;
    int alpha = 127;
    if (age >= 480)
        alpha = (600 - age) * 127 / 120;
    return drawMessage(m, y, who, playerGetMarkerColor(m.b02, alpha));
}

// The message being typed is drawn at the bottom in its player's colour (darker while it waits to come back), with a blinking cursor, and those received above
// it; they fade out in their last two seconds.
void textMessageDraw()
{
    if (!netNetworkMode) {
        while (keyboardGetNextKey() != -1)
            ;
        return;
    }
    if (frontEndRunning || DLG_Active() || !chatOn)
        return;
    fontStart(smallFont, 6, 0x7F808080, -1);
    int wait = waiting;
    unsigned int color = playerGetMarkerColor(outMsg.b02, 127);
    if (wait)
        color = dim(color);
    int y = drawMessage(outMsg, 390, 0, color);
    for (int i = 0; i < 8; i++) {
        if (inMsg[i].b02 != -2)
            y = drawReceived(inMsg[i], y, player + inMsg[i].b02 * 0x5DB0, msgTimeout[i]);
    }
    fontEnd();
}
#endif
