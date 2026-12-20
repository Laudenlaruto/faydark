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

// The colour at half brightness.
static unsigned int dim(unsigned int c)
{
    return ((c & 0xFF) >> 1) | ((c >> 24) << 24) | ((((c >> 16) & 0xFF) >> 1) << 16) | ((c >> 1) & 0x7F00);
}

#ifdef NONMATCHING
// NONMATCHING: 87/168 aligned, size 0x25c vs 0x2a0 (the cursor blink and the fade arithmetic are laid out differently). The message being typed is drawn at the bottom in its player's colour (dimmed
// while it waits to be echoed back), with a blinking cursor, and the received ones above it, fading out in their last 120 frames.
void textMessageDraw()
{
    if (netNetworkMode == 0) {
        while (keyboardGetNextKey() != -1) {
        }
        return;
    }
    if (frontEndRunning != 0 || DLG_Active() != 0 || chatOn == 0)
        return;
    fontStart(smallFont, 6, 0x7F808080, -1);
    unsigned int color = playerGetMarkerColor(outMsg.b02, 0x7F);
    if (waiting != 0)
        color = dim(color);
    if (outMsg.b01 != 0xFF)
        outMsg.data[outMsg.b01] = (drawFrameNm % 60 / 30 == 0) - 0x74;
    int y = drawUpFrom(0x14, 0x186, outMsg.type == 1 ? 0 : (unsigned char *)outMsg.data, 0, 0x258, color);
    for (int i = 0; i < 8; i++) {
        msg *m = &inMsg[i];
        if (m->b02 != -2) {
            int t = msgTimeout[i];
            char *p = player + m->b02 * 0x5DB0;
            if (t < 0x259) {
                int alpha = 0x7F;
                if (t >= 0x1E0)
                    alpha = (0x258 - t) * 0x7F / 120;
                unsigned int c = playerGetMarkerColor(m->b02, alpha);
                if (m->b01 != 0xFF)
                    m->data[m->b01] = (drawFrameNm % 60 / 30 == 0) - 0x74;
                y = drawUpFrom(0x14, y, (p == 0 && m->type == 1) ? 0 : (unsigned char *)m->data, (unsigned char *)p, 0x258, c);
            }
        }
    }
    fontEnd();
}
#endif
