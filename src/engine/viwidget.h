// VIWidget: a button, a line to type in, a box to tick or a list to choose from, on a page of the user interface (srs/VIWidget).
#ifndef VIWIDGET_H
#define VIWIDGET_H

#include "vimath.h"

class VIUI;

enum VIWidgetType { WIDGET_NONE, WIDGET_BUTTON, WIDGET_EDIT, WIDGET_CHECKBOX, WIDGET_COMBO };
enum { WIDGET_HIDDEN = 1, WIDGET_NUMBERS = 2, WIDGET_CENTERED = 4 };    // VIWidget::flags

class VIWidget {
public:
    VIWidget();
    ~VIWidget();
    int InitButton(const unsigned short *text, VIVect2I location, int style, unsigned int id);
    int InitEdit(const unsigned short *text, int width, VIVect2I location, int style, unsigned int id);
    int InitCheckbox(const unsigned short *text, int checked, VIVect2I location);
    int InitCombo(const unsigned short *text, int width, VIVect2I location, int style, const unsigned short **items, int count, int selected);
    int InitCombo(const unsigned short *text, int width, VIVect2I location, int style, int first, int last, int selected);
    void Free();
    void Reset();
    int Type() const;
    const unsigned short *Label() const;
    void SetLabel(const unsigned short *text);
    const unsigned short *Value() const;
    void SetValue(const unsigned short *text);
    int State() const;
    void SetState(int newState);
    int OptionCount() const;
    int Selection() const;
    void SetSelection(int index);
    int ListSelection() const;
    void SetListSelection(int index);
    int Error() const;
    void SetError(int newError);
    VIVect2I TickPos(VIUI *ui) const;
    void Render(VIUI *ui, int focus);
    void RenderOverlay(VIUI *ui);
    unsigned short *FitString(VIUI *ui, const unsigned short *text, int width, int hidden);

    VIWidgetType type;          // 0x00
    unsigned short label[32];   // 0x04
    VIVect2I location;          // 0x44
    int width;                  // 0x4C
    int labelEnd;               // 0x50: right end of the label if it is negative
    unsigned short *value;      // 0x54
    int state;                  // 0x58: checked, or the option that is chosen
    int error;                  // 0x5C
    unsigned int flags;         // 0x60
    int rows;                   // 0x64: of the open list
    int selection;              // 0x68: in the open list
    int top;                    // 0x6C
    int glow;                   // 0x70: 0 to 30
    union {
        const unsigned short **options;     // 0x74
        int first;              // with WIDGET_NUMBERS
    };
    int count;                  // 0x78
};

#endif
