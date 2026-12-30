// VIGUIToggleButton: Render. The classes are partial.
#include "vimath.h"

enum VIUITexId {};

class VIUI {
public:
    int Blit(VIUITexId texture, VIVect2I at);
};

class VIStation {
public:
    char pad0[0xB3F0];
    VIUI ui;                    // 0xB3F0
};

class VIWnd {
public:
    VIStation *GetAppPtr();
};

class VIGUIToggleDataModel {
public:
    bool GetToggleState();
};

class VIGUIObject {
public:
    void Render(float alpha);

    char pad0[36];
    VIWnd *renderer;            // 0x24
    VIGUIToggleDataModel *model;    // 0x28
    int f2C;
    short x;                    // 0x30
    short y;                    // 0x32
    char pad34[108 - 52];
    short offsetX;              // 0x6C
    short offsetY;              // 0x6E
    char pad70[152 - 112];
};

class VIGUIToggleButton : public VIGUIObject {
public:
    void Render(float alpha);
    bool HasMark() const { return mark != 0; }

    VIUITexId mark;             // 0x98
};

void VIGUIToggleButton::Render(float alpha)
{
    if (renderer) {
        VIStation *station = renderer->GetAppPtr();
        VIUI *ui = &station->ui;
        if (station) {
            VIGUIToggleDataModel *toggle = model;
            if (toggle) {
                VIGUIObject::Render(1.0f);
                int markX = x + offsetX;
                int markY = y + offsetY;
                if (toggle->GetToggleState() && HasMark())
                    ui->Blit(mark, VIVect2I(markX, markY));
            }
        }
    }
}
