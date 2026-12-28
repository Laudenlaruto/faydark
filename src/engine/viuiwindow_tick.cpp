// VIUIWindow: where a row is, and the arrows beside it. The classes are partial.
#include "vimath.h"

class VIRaster;
class VIDictionary;

class VIFont {
public:
    int GetHeight(VIRaster *raster, VIDictionary *dictionary);

    int unknown;
};

enum VIUITexId { UITEX_TICKR = 89, UITEX_TICKU = 90, UITEX_TICKD = 91 };
enum VIAlphaBlendMode {};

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

    VIUI *ui;                   // 0x00
    int unknown4[2];
    int x;                      // 0x0C
    int y;                      // 0x10
    int width;                  // 0x14
    int height;                 // 0x18
    int scroll;                 // 0x1C
};

#ifdef NONMATCHING
// 36/36 instructions, but in another order.
VIVect2I VIUIWindow::RowCenter(int row)
{
    VIVect2I at;
    int size = ui->font.GetHeight(ui->raster, ui->dictionary) - 4;
    at.x = x - 8;
    at.y = y - (height >> 1) + scroll + size * row + 5;
    return at;
}
#endif

#ifdef NONMATCHING
// RowCenter() expanded.
int VIUIWindow::TickR(int column, int row, bool pulse)
{
    VIVect2I at = RowCenter(row);
    VIVect2I tick(x - (width >> 1) + column - 16, at.y - 5);
    return ui->BlitEx(UITEX_TICKR, tick, (VIAlphaBlendMode)3, pulse ? TickPulse() : 1.0f, 0);
}
#endif

#ifdef NONMATCHING
// RowCenter() expanded.
int VIUIWindow::TickU(int column, int row, bool pulse)
{
    VIVect2I at = RowCenter(row);
    VIVect2I tick(x - (width >> 1) + column - 8, at.y - 5);
    return ui->BlitEx(UITEX_TICKU, tick, (VIAlphaBlendMode)3, pulse ? TickPulse() : 1.0f, 0);
}
#endif
