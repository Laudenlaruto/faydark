// VIGUIObject::Render: the picture, frame or colour behind every element of a page. The classes are partial.
#include "viuiwindow.h"

enum GUIType {};
class VIGUIDataStore;

class VIStation {
public:
    char unknown0[0xB3F0];
    VIUI ui;                    // 0xB3F0
};

class VIWndGenericRenderer : public VIWnd {
};

enum { SELECT_NONE, SELECT_SLIDE, SELECT_FADE, SELECT_FADE_TO };
enum { TILE_NONE, TILE_HORIZONTAL, TILE_VERTICAL, TILE_BOTH };

extern VIUIFrameParam g_frameTiles[];
extern VIUITexId g_tileTexIds[];

class VIGUIObject {
public:

    void Render(float time);
    void FillRectangle(const VIVect2I *corners, const VIColor32F *color, VIAlphaBlendMode mode);

    char name[32];              // 0x00
    GUIType type;               // 0x20
    VIWndGenericRenderer *renderer; // 0x24
    void *model;                // 0x28
    VIGUIDataStore *store;      // 0x2C
    short x;                    // 0x30
    short y;                    // 0x32
    short targetX;              // 0x34
    short left;                 // 0x36
    short selectedX;            // 0x38
    short width;                // 0x3A
    short height;               // 0x3C
    int effect;                 // 0x40: what selecting it does
    int tileSet;                // 0x44
    int tileType;               // 0x48
    char f4C;
    VIUITexId texture;          // 0x50
    VIUITexId selectedTexture;  // 0x54
    VIUITexId barTexture;       // 0x58
    int image;                  // 0x5C
    int selectedImage;          // 0x60
    int selected;               // 0x64
    short buttonX;              // 0x68
    short buttonY;              // 0x6A
    short imageX;               // 0x6C
    short imageY;               // 0x6E
    float alpha;                // 0x70
    float targetAlpha;          // 0x74
    float normalAlpha;          // 0x78
    float selectedAlpha;        // 0x7C
    float alphaStep;            // 0x80
    VIColor32F background;      // 0x84
};

#ifdef NONMATCHING
// 77/317, 309 aligned without registers: retail loads the texture from the stack again before each call.
// 50 rows by exact comparison. It is not a question of types: the texture has no register in retail (the load before BlitRect stands without a store in front
// of it). One more register is taken there: the station (t0) and its ui (t5) do not share one, as they do here. The 3 of `tileType == TILE_BOTH` is loaded
// at the start of the block (0x01031568); with a variable for the blend mode, set before it, that load comes out, but nothing else changes.
void VIGUIObject::Render(float time)
{
    VIStation *station = (VIStation *)renderer->GetAppPtr();
    if (!station)
        return;
    VIUIFrameParam::Part tile;
    tile.texture = texture;
    if (selected && selectedTexture)
        tile.texture = selectedTexture;
    switch (effect) {
    case SELECT_FADE:
        if (selected)
            targetAlpha = selectedAlpha;
        else
            targetAlpha = normalAlpha;
        if (alpha != targetAlpha) {
            if (alpha < targetAlpha)
                alpha += alphaStep;
            else
                alpha -= alphaStep;
        }
        break;
    case SELECT_FADE_TO:
        if (alpha != targetAlpha) {
            if (alpha < targetAlpha)
                alpha += alphaStep;
            else
                alpha -= alphaStep;
        }
        break;
    }
    switch (effect) {
    case SELECT_NONE:
        break;
    case SELECT_SLIDE:
        if (selected)
            targetX = selectedX;
        else
            targetX = left;
        if (x != targetX) {
            if (x < targetX)
                x++;
            else
                x--;
        }
        break;
    }
    int atX = x + imageX;
    int atY = y + imageY;
    float opacity = alpha;
    VIUI *ui = &station->ui;
    if (tile.texture) {
        if (tileType == TILE_NONE) {
            ui->BlitEx(tile.texture, VIVect2I(atX, atY), VIALPHABLEND_3, opacity, 0);
        } else if (tileType == TILE_HORIZONTAL) {
            if (!barTexture)
                ui->BlitHorz(VIVect2I(atX, atY), tile.texture, width, VIALPHABLEND_3, opacity, 0);
            else
                ui->BlitBar("", VIColor32F(), VIVect2I(atX, atY), barTexture, tile.texture, width, VIALPHABLEND_3, opacity, 0, 1);
        } else if (tileType == TILE_VERTICAL) {
            ui->BlitVert(VIVect2I(atX, atY), tile.texture, height, VIALPHABLEND_3, opacity, 0);
        } else if (tileType == TILE_BOTH) {
            ui->BlitRect(tile.texture, VIVect2I(atX, atY), VIVect2I(width, height), VIALPHABLEND_3, opacity);
        }
    } else if (tileSet != -1) {
        if (width != -1 && height != -1)
            ui->BlitFillFrame(VIVect2I(atX, atY), VIVect2I(width, height), g_frameTiles[tileSet], g_tileTexIds[tileSet],
                              VIALPHABLEND_3, 1.0f, 1);
    } else if (background.a > 0.001f) {
        VIVect2I corners[2];
        corners[0] = VIVect2I(atX, atY);
        corners[1] = VIVect2I(atX + width, atY + height);
        FillRectangle(corners, &background, VIALPHABLEND_3);
    } else {
        int picture = image;
        if (selected && selectedImage != -1)
            picture = selectedImage;
        ui->Blit(picture, VIVect2I(atX, atY), VIALPHABLEND_3, 1.0f, 0);
    }
}
#endif
