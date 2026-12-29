// VIUITextScroll::TextScroll: a line that moves when it is wider than the window. The classes are partial.
#include "viuiwindow.h"

class VIRaster {
public:
    int GetViewport(int &left, int &top, int &right, int &bottom) const;
    int Viewport(int left, int top, int right, int bottom);
};

struct VIViewport {
    int left, top, right, bottom;

    VIViewport() { left = 0; top = 0; right = 0; bottom = 0; }
};

enum VIScrollStyle { SCROLL_ONE_WAY, SCROLL_BOTH_WAYS };

class VIUITextScroll : public VIUIWindow {
public:
    void Turn(int frames, int to) { direction = to; wait = frames; }
    int TextScroll(const unsigned short *text, const VIColor32F &color, int flags);

    VIScrollStyle style;        // 0x170
    int offset;                 // 0x174
    int direction;              // 0x178
    int wait;                   // 0x17C: frames until it turns
    int visibleWidth;           // 0x180
    int on;                     // 0x184
};

#ifdef NONMATCHING
// 252/261: the order of a few instructions where the viewport is read and where it is set.
int VIUITextScroll::TextScroll(const unsigned short *text, const VIColor32F &color, int flags)
{
    VIVect2I at = Middle();
    int y = at.y - 2;
    if (ui) {
        int width = TextWidth(text);
        VIViewport view;
        ui->raster->GetViewport(view.left, view.top, view.right, view.bottom);
        if (width > visibleWidth) {
            switch (style) {
            case SCROLL_ONE_WAY:
                if (on || offset != visibleWidth)
                    offset -= 2;
                if (offset + width < 0 || offset > visibleWidth)
                    offset = visibleWidth;
                break;
            case SCROLL_BOTH_WAYS: {
                if (offset + width <= visibleWidth) {
                    wait--;
                    if (wait <= 0) {
                        direction = 1;
                        wait = 30;
                    } else {
                        direction = 0;
                    }
                } else if (offset >= 0) {
                    wait--;
                    if (!on) {
                        direction = 0;
                        wait = 30;
                    } else if (wait <= 0) {
                        Turn(30, -1);
                    } else {
                        direction = 0;
                    }
                }
                if (direction > 0)
                    offset += 2;
                else if (direction < 0)
                    offset -= 2;
                int least = visibleWidth - width;
                least = offset < least ? least : offset;
                offset = least > 0 ? 0 : least;
                break;
            }
            }
            ui->raster->Viewport(Corner().x, Corner().y, End().x, End().y);
            int x = 0;
            int parts = VIString::strlen16(text) / 64 + 1;
            for (int i = 0; i < parts; i++) {
                unsigned short part[65];
                VIString::strncpy16(part, sizeof(part), &text[i * 64], 64);
                DrawTextInternal(part, offset + x, 23, color, flags);
                x += TextWidth(part);
            }
            ui->raster->Viewport(view.left, view.top, view.right, view.bottom);
        } else {
            direction = 1;
            wait = 30;
            offset = 0;
            if (flags & 8) {
                int length = TextWidth(text);
                DrawTextInternal(text, Middle().x - (length >> 1), y, color, flags);
            } else if (flags & 16) {
                int length = TextWidth(text);
                DrawTextInternal(text, Corner().x + visibleWidth - length, y, color, flags);
            } else {
                DrawTextInternal(text, Corner().x, y, color, flags);
            }
        }
        return 0;
    }
    return -1;
}
#endif
