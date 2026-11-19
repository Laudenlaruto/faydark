// Unit main/menuRun: the debug menu (selection, colours, drawing).
#include "debugrecall.h"
#include "resource.h"
#include "creature.h"
#include "pad.h"

extern char D_004844F0[];               // the lump of the menu sounds
extern char D_00464450[];               // the sound of a move or a change
extern char D_00464468[];               // the sound of the accept button
extern float t_004844E8;                // 0..1: how far the menu has faded in; it takes input once it is 1
extern int gameBailFromGameLoop;
extern int padAcceptButton;             // the button bit that accepts
extern const float D_004801E4;
extern const float D_004801E8;
extern const float D_004801EC;
extern const float D_004801F0;
extern const float D_004801F4;
extern struct pad pad[4];               // the variable hides the type name

static inline void menuSound(char *name)
{
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_004844F0, name), 0, 1.0f);
}

static inline bool menuLineLocked(Menu *line) { return line->color == 5 || (line->flags & 1); }

#ifdef NONMATCHING
// Draft. Runs the menu for a frame: it fades in, then the pad (the given one, or all four ORed) moves the selection over the
// lines that can be selected and changes the selected line's value (left/right on ints, floats, sliders and on/off lines, the
// accept button on on/off lines). Returns the selected line, and tells in *changed whether it moved.
int menuRun(Menu *menu, struct pad *p, int *changed)
{
    int n = 0;
    while (menu[n].name)
        n++;
    int pressed = 0;
    int held = 0;
    int state = menu[n].color;
    int selected = state & 0x7F;
    int old = selected;
    t_004844E8 += D_004801E4;
    if (t_004844E8 >= 1.0f)
        t_004844E8 = 1.0f;
    if (t_004844E8 >= 1.0f) {
        if (p) {
            held = p->buttons;
            pressed = p->repeat;
        } else {
            for (int i = 0; i < 4; i++) {
                pressed |= pad[i].repeat;
                held |= pad[i].buttons;
            }
        }
        int dir = 0;
        if (pressed & 0x101000) {
            selected--;
            dir = -1;
        }
        if (pressed & 0x204000) {
            selected++;
            dir = 1;
        }
        int last = n - 1;
        if (selected < 0)
            selected = 0;
        if (selected > last)
            selected = last;
        while (dir) {
            if (!menuLineLocked(&menu[selected]))
                break;
            selected += dir;
            if (selected < 0) {
                selected = 0;
                break;
            }
            if (selected > last) {
                selected = last;
                break;
            }
        }
        if (menuLineLocked(&menu[selected])) {
            selected = old;
            if (menuLineLocked(&menu[selected]))
                selected = 0;
        }
        if (selected != old && gameBailFromGameLoop != 0x65)
            menuSound(D_00464450);
        if (pressed & 0x408000) {
            Menu *line = &menu[selected];
            switch (line->color) {
            case 1:
                (*line->value)--;
                menuSound(D_00464450);
                break;
            case 2:
                *(float *)line->value -= D_004801E8;
                menuSound(D_00464450);
                break;
            case 3:
                *line->value = *line->value == 0;
                menuSound(D_00464450);
                break;
            }
        }
        if (held & 0x408000) {
            Menu *line = &menu[selected];
            if (line->color == 4) {
                float *v = (float *)line->value;
                *v -= D_004801EC;
                if (*v < 0.0f)
                    *v = 0.0f;
            }
        }
        if (held & 0x802000) {
            Menu *line = &menu[selected];
            if (line->color == 4) {
                float *v = (float *)line->value;
                *v += D_004801F0;
                if (*v > 1.0f)
                    *v = 1.0f;
            }
        }
        if (pressed & padAcceptButton) {
            Menu *line = &menu[selected];
            if (line->color == 3) {
                *line->value = *line->value == 0;
                menuSound(D_00464468);
            }
        }
        if (pressed & 0x802000) {
            Menu *line = &menu[selected];
            switch (line->color) {
            case 3:
                *line->value = *line->value == 0;
                menuSound(D_00464450);
                break;
            case 1:
                (*line->value)++;
                menuSound(D_00464450);
                break;
            case 2:
                *(float *)line->value += D_004801F4;
                menuSound(D_00464450);
                break;
            }
        }
        int previous = (state >> 8) << 8;
        if (selected != old) {
            t_004844E8 = 0.0f;
            previous = old << 8;
        }
        menu[n].color = selected | previous;
    }
    if (changed)
        *changed = old != selected;
    return selected;
}
#endif

#ifdef NONMATCHING
// 160/176 aligned, same size: only the numbering of the three result registers is left (retail keeps red in v1 and reuses a0 for
// blue and green); tools/regalloc/rasolve.py finds no allocation order that changes it.
// The colour `t` of the way from `a` to `b` (0.0 = a, 1.0 = b), channel by channel.
unsigned int lerpColor(unsigned int a, unsigned int b, float t)
{
    float ar = a & 0xFF;
    float ag = (a & 0xFF00) >> 8;
    float ab = (a & 0xFF0000) >> 16;
    float aa = (a & 0xFF000000) >> 24;
    float br = b & 0xFF;
    float bg = (b & 0xFF00) >> 8;
    float bb = (b & 0xFF0000) >> 16;
    float ba = (b & 0xFF000000) >> 24;
    unsigned int r = (unsigned int)(ar + (br - ar) * t);
    unsigned int al = (unsigned int)(aa + (ba - aa) * t);
    r |= al << 24;
    unsigned int bl = (unsigned int)(ab + (bb - ab) * t);
    unsigned int g = (unsigned int)(ag + (bg - ag) * t);
    return r | (bl << 16 | g << 8);
}
#endif

// Selects line `line` of the menu, clamped to its lines: the position is kept in the colour field of the terminating line
// (both bytes of the low half), where menuRun reads it.
void menuSetPos(Menu *menu, int line)
{
    int n = 0;
    while (menu[n].name)
        n++;
    int last = n - 1;
    if (line < 0)
        line = 0;
    if (line > last)
        line = last;
    menu[n].color = line | line << 8;
}
