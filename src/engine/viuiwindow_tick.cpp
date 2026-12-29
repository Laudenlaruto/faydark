// VIUIWindow: where a row is, and the arrows beside it. The classes are partial.
#define VIVECT2I_COPY_SET
#include "vimath.h"

class VIRaster;
class VIDictionary;

class VIFont {
public:
    int GetHeight(VIRaster *raster, VIDictionary *dictionary);

    int unknown;
};

enum VIUITexId { UITEX_TICKD = 87, UITEX_TICKR = 89, UITEX_TICKU = 90 };
enum VIAlphaBlendMode {};

struct VIUITexture {
    int unknown[9];
};

VIUITexture &GetUITexture(VIUITexId id);

class VIUI {
public:
    int BlitEx(VIUITexId texture, VIVect2I at, VIAlphaBlendMode mode, float alpha, unsigned int flags);

    char pad0[56];
    VIFont font;                // 0x38
    char pad3C[72 - 60];
    VIRaster *raster;           // 0x48
    int f4C;
    VIDictionary *dictionary;   // 0x50
};

class VIUIWindow {
public:
    VIVect2I RowCenter(int row);
    int TickR(int column, int row, bool pulse);
    int TickU(int column, int row, bool pulse);
    int TickD(int column, int row, bool pulse);
    float TickPulse() const;
    void DrawFrame(int column, int row, int newWidth, int rows, unsigned int flags);
    void DrawFrameVScroll(int column, int row, int newWidth, int rows, float amount);
    int DrawVScroll(VIVect2I at, int size, float amount, unsigned int flags);
    int RowTop(int row) { return RowCenter(row).y - 4; }
    int Left(int column) { return Corner().x + column; }
    static int Grow(int a, int b) { return a + b; }
    static VIVect2I OuterAt(const VIVect2I &a) { return VIVect2I(a.x - 4, a.y - 3); }
    static VIVect2I OuterSize(const VIVect2I &a, int f) { return VIVect2I(a.x + 8, a.y + (f ? 0 : 4)); }
    int RowHeight() const { return ui->font.GetHeight(ui->raster, ui->dictionary) - 4; }
    VIVect2I Corner() const { return VIVect2I(x - (width >> 1), y - (height >> 1)); }

    VIUI *ui;                   // 0x00
    int unknown4[2];
    int x;                      // 0x0C
    int y;                      // 0x10
    int width;                  // 0x14
    int height;                 // 0x18
    int scroll;                 // 0x1C
};

VIVect2I VIUIWindow::RowCenter(int row)
{
    VIVect2I at;
    int size = ui->font.GetHeight(ui->raster, ui->dictionary) - 4;
    at.x = x;
    at.y = y - (height >> 1);
    at.x -= 8;
    at.y += scroll + size * row + 5;
    return at;
}

int VIUIWindow::TickR(int column, int row, bool pulse)
{
    VIVect2I at = RowCenter(row);
    at.x = x - (width >> 1) + column - 16;
    at.y -= 5;
    return ui->BlitEx(UITEX_TICKR, at, (VIAlphaBlendMode)3, pulse ? TickPulse() : 1.0f, 0);
}

int VIUIWindow::TickU(int column, int row, bool pulse)
{
    VIVect2I at = RowCenter(row);
    at.x = x - (width >> 1) + column - 8;
    at.y -= 5;
    return ui->BlitEx(UITEX_TICKU, at, (VIAlphaBlendMode)3, pulse ? TickPulse() : 1.0f, 0);
}

int VIUIWindow::TickD(int column, int row, bool pulse)
{
    VIVect2I at = RowCenter(row);
    at.x = x - (width >> 1) + column - 8;
    at.y -= 5;
    return ui->BlitEx(UITEX_TICKD, at, (VIAlphaBlendMode)3, pulse ? TickPulse() : 1.0f, 0);
}

#ifdef NONMATCHING
// 82/127 aligned: retail keeps the place of the frame in registers and adds to copies of them.
void VIUIWindow::DrawFrameVScroll(int column, int row, int newWidth, int rows, float amount)
{
    int size = rows * RowHeight();
    VIVect2I at(Corner().x + column, RowCenter(row).y - 4);
    VIVect2I inner(newWidth, size);
    VIVect2I outerAt(at.x - 4, at.y - 3);
    VIVect2I outerSize(inner.x + 8, inner.y + 4);
    DrawFrame(column, row, newWidth, rows, 0);
    if (amount >= 0.0f && amount <= 1.0f) {
        GetUITexture((VIUITexId)84);
        VIVect2I bar(outerAt.x + outerSize.x - 4, outerAt.y);
        DrawVScroll(bar, outerSize.y, amount, 0);
    }
}
#endif
