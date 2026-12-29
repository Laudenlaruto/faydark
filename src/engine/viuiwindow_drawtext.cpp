// VIUIWindow::DrawTextInternal: a line of text with pictures of the pad's buttons in it, each written as | and a letter. The class is partial.
#define VIVECT2I_COPY
#include "viuiwindow.h"
#include "vitimer.h"

extern "C" float sinf(float x);

#ifdef NONMATCHING
// DrawTextInternal: 888/902 aligned without registers. Retail has the three tests of the loop (the end, '|', the end behind it) twice, before the
// loop and at its end. The compiler doubles a test only when no label stands in it; every form tried (60: while, for, do, the character in a
// variable or declared in the condition, both ends in the condition) has one.
// By exact comparison 890 of 902 are right, registers included: only the doubled test is missing. 16 more forms of the condition: worse.
// TickPulse is a second copy.
float VIUIWindow::TickPulse() const
{
    float fade = 1.0f - openAmount;
    fade = 1.0f - fade * fade;
    float t = (VITimer::GetTime() - tickStart) * 0.01f;
    if (t > 6.2831853f)
        t -= 6.2831853f;
    return fade * (sinf(t + 1.5707963f) * 0.5f + 0.5f);
}

void VIUIWindow::DrawTextInternal(const unsigned short *text, int x, int y, const VIColor32F &color, unsigned int flags)
{
    unsigned short line[1024];
    unsigned short *out = line;
    float alpha = 1.0f;
    VIColor32F shade = color;
    float pulse = TickPulse();

    while (*text) {
        if (*text == '|') {
            if (text[1] == 0)
                break;
            *out = 0;
            if (out - line) {
                ui->DrawCenteredStringEx(line, x, y, VIColor32F(shade.r, shade.g, shade.b, shade.a * alpha), 1, flags & 1);
                x += ui->TextWidth(line);
            }
            out = line;
            switch (text[1]) {
            case 't':
                if (frame == 0)
                    ui->BlitEx((VIUITexId)0x41, VIVect2I(x, y - 5), VIALPHABLEND_3, openAmount * alpha, 0);
                else if (frame == 1 || frame == 2)
                    ui->BlitEx((VIUITexId)0x45, VIVect2I(x, y - 5), VIALPHABLEND_3, openAmount * alpha, 0);
                x += 18;
                break;
            case 's':
                if (frame == 0)
                    ui->BlitEx((VIUITexId)0x43, VIVect2I(x, y - 5), VIALPHABLEND_3, openAmount * alpha, 0);
                else if (frame == 1 || frame == 2)
                    ui->BlitEx((VIUITexId)0x47, VIVect2I(x, y - 5), VIALPHABLEND_3, openAmount * alpha, 0);
                x += 18;
                break;
            case 'c':
                if (frame == 0)
                    ui->BlitEx((VIUITexId)0x44, VIVect2I(x, y - 5), VIALPHABLEND_3, openAmount * alpha, 0);
                else if (frame == 1 || frame == 2)
                    ui->BlitEx((VIUITexId)0x48, VIVect2I(x, y - 5), VIALPHABLEND_3, openAmount * alpha, 0);
                x += 18;
                break;
            case 'x':
                if (frame == 0)
                    ui->BlitEx((VIUITexId)0x42, VIVect2I(x, y - 5), VIALPHABLEND_3, openAmount * alpha, 0);
                else if (frame == 1 || frame == 2)
                    ui->BlitEx((VIUITexId)0x46, VIVect2I(x, y - 5), VIALPHABLEND_3, openAmount * alpha, 0);
                x += 18;
                break;
            case '>':
                ui->BlitEx((VIUITexId)0x59, VIVect2I(x, y - 6), VIALPHABLEND_3, openAmount * alpha, 0);
                x += 16;
                break;
            case 'q':
                ui->BlitEx((VIUITexId)0x59, VIVect2I(x, y - 6), VIALPHABLEND_3, pulse * alpha, 0);
                x += 16;
                break;
            case 'e':
                ui->BlitEx((VIUITexId)0x59, VIVect2I(x, y - 6), VIALPHABLEND_3, (1.0f - pulse) * alpha, 0);
                x += 16;
                break;
            case '<':
                ui->BlitEx((VIUITexId)0x58, VIVect2I(x, y - 6), VIALPHABLEND_3, openAmount * alpha, 0);
                x += 16;
                break;
            case 'w':
                ui->BlitEx((VIUITexId)0x58, VIVect2I(x, y - 6), VIALPHABLEND_3, pulse * alpha, 0);
                x += 16;
                break;
            case 'r':
                ui->BlitEx((VIUITexId)0x58, VIVect2I(x, y - 6), VIALPHABLEND_3, (1.0f - pulse) * alpha, 0);
                x += 16;
                break;
            case '}':
                ui->BlitEx((VIUITexId)0x80, VIVect2I(x, y - 6), VIALPHABLEND_3, openAmount * alpha, 1);
                x += 12;
                break;
            case 'y':
                ui->BlitEx((VIUITexId)0x80, VIVect2I(x, y - 6), VIALPHABLEND_3, pulse * alpha, 1);
                x += 12;
                break;
            case 'i':
                ui->BlitEx((VIUITexId)0x80, VIVect2I(x, y - 6), VIALPHABLEND_3, (1.0f - pulse) * alpha, 1);
                x += 12;
                break;
            case '{':
                ui->BlitEx((VIUITexId)0x80, VIVect2I(x, y - 6), VIALPHABLEND_3, openAmount * alpha, 0);
                x += 12;
                break;
            case 'u':
                ui->BlitEx((VIUITexId)0x80, VIVect2I(x, y - 6), VIALPHABLEND_3, pulse * alpha, 0);
                x += 12;
                break;
            case 'o':
                ui->BlitEx((VIUITexId)0x80, VIVect2I(x, y - 6), VIALPHABLEND_3, (1.0f - pulse) * alpha, 0);
                x += 12;
                break;
            case '-':
                alpha = 0.3f;
                break;
            case '+':
                alpha = color.a;
                break;
            case '|':
                *out++ = '|';
                break;
            case 'a':
                if (frame == 0)
                    ui->BlitEx((VIUITexId)0xBE, VIVect2I(x, y - 4), VIALPHABLEND_3, openAmount * alpha, 0);
                else if (frame == 1 || frame == 2)
                    ui->BlitEx((VIUITexId)0xC4, VIVect2I(x, y - 4), VIALPHABLEND_3, openAmount * alpha, 0);
                x += 27;
                break;
            case 'A':
                if (frame == 0)
                    ui->BlitEx((VIUITexId)0xBD, VIVect2I(x, y - 4), VIALPHABLEND_3, openAmount * alpha, 0);
                else if (frame == 1 || frame == 2)
                    ui->BlitEx((VIUITexId)0xC3, VIVect2I(x, y - 4), VIALPHABLEND_3, openAmount * alpha, 0);
                x += 27;
                break;
            case '7':
                if (frame == 0)
                    ui->BlitEx((VIUITexId)0xB9, VIVect2I(x, y - 6), VIALPHABLEND_3, openAmount * alpha, 0);
                else if (frame == 1 || frame == 2)
                    ui->BlitEx((VIUITexId)0xBF, VIVect2I(x, y - 7), VIALPHABLEND_3, openAmount * alpha, 0);
                x += 32;
                break;
            case '&':
                if (frame == 0)
                    ui->BlitEx((VIUITexId)0xBA, VIVect2I(x, y - 6), VIALPHABLEND_3, openAmount * alpha, 0);
                else if (frame == 1 || frame == 2)
                    ui->BlitEx((VIUITexId)0xC0, VIVect2I(x, y - 7), VIALPHABLEND_3, openAmount * alpha, 0);
                x += 32;
                break;
            case '8':
                if (frame == 0)
                    ui->BlitEx((VIUITexId)0xBB, VIVect2I(x, y - 6), VIALPHABLEND_3, openAmount * alpha, 0);
                else if (frame == 1 || frame == 2)
                    ui->BlitEx((VIUITexId)0xC1, VIVect2I(x, y - 7), VIALPHABLEND_3, openAmount * alpha, 0);
                x += 32;
                break;
            case '*':
                if (frame == 0)
                    ui->BlitEx((VIUITexId)0xBC, VIVect2I(x, y - 6), VIALPHABLEND_3, openAmount * alpha, 0);
                else if (frame == 1 || frame == 2)
                    ui->BlitEx((VIUITexId)0xC2, VIVect2I(x, y - 7), VIALPHABLEND_3, openAmount * alpha, 0);
                x += 32;
                break;
            case '9':
                if (frame == 0)
                    ui->BlitEx((VIUITexId)0xD6, VIVect2I(x, y - 6), VIALPHABLEND_3, openAmount * alpha, 0);
                else if (frame == 1 || frame == 2)
                    ui->BlitEx((VIUITexId)0xDA, VIVect2I(x, y - 7), VIALPHABLEND_3, openAmount * alpha, 0);
                x += 32;
                break;
            case '(':
                if (frame == 0)
                    ui->BlitEx((VIUITexId)0xD7, VIVect2I(x, y - 6), VIALPHABLEND_3, openAmount * alpha, 0);
                else if (frame == 1 || frame == 2)
                    ui->BlitEx((VIUITexId)0xDB, VIVect2I(x, y - 7), VIALPHABLEND_3, openAmount * alpha, 0);
                x += 32;
                break;
            case 'z':
                if (frame == 0)
                    ui->BlitEx((VIUITexId)0xD4, VIVect2I(x, y - 5), VIALPHABLEND_3, openAmount * alpha, 0);
                else if (frame == 1 || frame == 2)
                    ui->BlitEx((VIUITexId)0xD8, VIVect2I(x, y - 5), VIALPHABLEND_3, openAmount * alpha, 0);
                x += 17;
                break;
            case 'Z':
                if (frame == 0)
                    ui->BlitEx((VIUITexId)0xD4, VIVect2I(x, y - 5), VIALPHABLEND_3, openAmount * alpha, 2);
                else if (frame == 1 || frame == 2)
                    ui->BlitEx((VIUITexId)0xD8, VIVect2I(x, y - 5), VIALPHABLEND_3, openAmount * alpha, 2);
                x += 17;
                break;
            case 'v':
                if (frame == 0)
                    ui->BlitEx((VIUITexId)0xD5, VIVect2I(x, y - 5), VIALPHABLEND_3, openAmount * alpha, 0);
                else if (frame == 1 || frame == 2)
                    ui->BlitEx((VIUITexId)0xD9, VIVect2I(x, y - 5), VIALPHABLEND_3, openAmount * alpha, 0);
                x += 17;
                break;
            case 'V':
                if (frame == 0)
                    ui->BlitEx((VIUITexId)0xD5, VIVect2I(x, y - 5), VIALPHABLEND_3, openAmount * alpha, 1);
                else if (frame == 1 || frame == 2)
                    ui->BlitEx((VIUITexId)0xD9, VIVect2I(x, y - 5), VIALPHABLEND_3, openAmount * alpha, 1);
                x += 17;
                break;
            }
            text++;
        } else {
            if (*text == '\r')
                *out = ' ';
            else
                *out = *text;
            out++;
        }
        text++;
    }
    *out = 0;
    if (out - line)
        ui->DrawCenteredStringEx(line, x, y, VIColor32F(shade.r, shade.g, shade.b, shade.a * alpha), 1, flags & 1);
}
#endif
