// VIGUIComboBox::Render: the choice, and the list of all when it is open. The classes are partial.
#include "viuiwindow.h"
#include "vicontainers.h"

extern "C" {
void *memset(void *to, int value, unsigned int size);
unsigned int strlen(const char *text);
void free(void *memory);
}

class VIStation {
public:
    char unknown0[0xB3F0];
    VIUI ui;                    // 0xB3F0
};

class VIGUIText {
public:
    void Render(float time);
    char *GetFittedString(const char *text, int width);

    char name[36];              // 0x000
    VIWnd *renderer;            // 0x024
    int unknown28[2];
    short x, y;                 // 0x030
    short unknown34[3];
    short width, height;        // 0x03A
    int unknown40[11];
    short imageX, imageY;       // 0x06C
    float alpha;                // 0x070
    int unknown74[9];
    VIColor32F color;           // 0x098
    VIColor32F rollColor;       // 0x0A8
    int unknownB8[19];
};

class VIGUIComboBox : public VIGUIText {
public:
    void Render(float time);

    VIList<char *> options;     // 0x104
    int selection;              // 0x110
    int top;                    // 0x114
    int open;                   // 0x118
    int popupWidth;             // 0x11C: -1: as wide as the box
    int popupHeight;            // 0x120
    int rows;                   // 0x124
    int hideChoice;             // 0x128
};

void VIGUIComboBox::Render(float time)
{
    if (!renderer)
        return;
    VIStation *station = (VIStation *)renderer->GetAppPtr();
    if (!station)
        return;
    VIUI *ui = &station->ui;
    rows = popupHeight / ui->TextHeight();
    if (!hideChoice)
        VIGUIText::Render(time);
    if (!open)
        return;
    int atX = x + imageX;
    int atY = y + imageY;
    int popup;
    int right;
    int n = 0;
    VIList<char *> *list = &options;
    VIUIFrameParam frame;
    memset(&frame, 0, sizeof(frame));
    popup = width;
    if (popupWidth != -1)
        popup = popupWidth;
    frame.leftTop.texture = (VIUITexId)0x65;
    frame.top.texture = (VIUITexId)0x66;
    frame.rightTop.texture = (VIUITexId)0x67;
    frame.right.texture = (VIUITexId)0x68;
    frame.rightBottom.texture = (VIUITexId)0x6A;
    frame.bottom.texture = (VIUITexId)0x66;
    frame.leftBottom.texture = (VIUITexId)0x69;
    frame.left.texture = (VIUITexId)0x68;
    VIVect2I area[2];
    right = atX + popup;
    area[0].x = atX;
    area[0].y = atY + height;
    area[1].Set(right, atY + popupHeight + height);
    VIColor32F fill(0.5f, 0.5f, 0.5f, 0.5f);
    ui->FillRectangle(area, &fill);
    ui->BlitFrame(VIVect2I(atX, atY + height), VIVect2I(popup, popupHeight), frame, VIALPHABLEND_3, alpha, 1);
    int it = list->Begin();
    while (it != list->End() && n < top) {
        it = list->Next(it);
        n++;
    }
    int lineHeight = ui->TextHeight();
    int textY = y + height + 5;
    for (int i = 0; i < rows && it != list->End(); i++) {
        VIColor32F textColor = i + n == selection ? rollColor : color;
        ui->font.SetTextColor(textColor);
        const char *text = ((VIList<char *>::Node *)it)->item;
        if (text) {
            int length = strlen(text);
            if (length >= 1024) {
                unsigned short *wide = new unsigned short[length + 1];
                VIString::str8to16(wide, length + 1, text);
                ui->Print(x, textY + i * lineHeight, wide);
                if (wide)
                    delete[] wide;
            } else {
                char *fitted = GetFittedString(text, popup - 16);
                unsigned short wide[1024];
                VIString::str8to16(wide, sizeof(wide), fitted);
                ui->Print(x, textY + i * lineHeight, wide);
                free(fitted);
            }
        }
        it = list->Next(it);
    }
    if (list->Size() > rows) {
        area[0].x = right - 10;
        area[0].y = atY + height + 3;
        area[1].x = right - 5;
        area[1].y = atY + popupHeight + height - 3;
        VIColor32F gray(0.7f, 0.7f, 0.7f, 1.0f);
        ui->FillRectangle(area, &gray);
        float pages = list->Size() - rows + 1;
        int bar = (int)(popupHeight / pages);
        if (bar < 2)
            bar = 2;
        int from = atY + height + 3;
        int to = atY + popupHeight + height - bar - 3;
        float t = (float)top / (float)(list->Size() - rows);
        int barY = (int)(to * t + from * (1.0 - t));
        area[0].x = right - 10;
        area[1].x = right - 5;
        area[0].y = barY;
        area[1].y = barY + bar;
        VIColor32F black(0.0f, 0.0f, 0.0f, 1.0f);
        ui->FillRectangle(area, &black);
    }
}
