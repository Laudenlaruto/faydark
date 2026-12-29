// VIUI: rectangles, bars and frames, made of the pictures of the user interface. The classes are partial.
#define VIVECT2I_COPY
#include "vimath.h"

struct VIColor32F {
    float r, g, b, a;

    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

enum VIUITexId {};
enum VIUIIconName { VIUIICON_TILE = 1 };      // the name is a guess: pictures with this row are laid out again and again
enum VIAlphaBlendMode {};

struct VIUITexture {
    VIUITexId id;               // 0x00
    VIUIIconName name;          // 0x04: the row of the icon's name in the table
    int x;                      // 0x08
    int y;                      // 0x0C
    int width;                  // 0x10
    int height;                 // 0x14
};

VIUITexture *GetUITexture(VIUITexId texture);

struct VIUIFrameParam {
    VIUITexId unknown0;         // the corner at the top on the left
    int unknown4[7];
    VIUITexId unknown20;        // the one at the bottom on the right
    int unknown24[7];
};

class VIRaster {
public:
    int SetSolidFillUIMaterial();
    int BeginTriFan();
    int Color(const VIColor32F &color);
    int Vertex(const VIVect2I &at);
    int EndTriFan();
};

class VIUI {
public:
    void FrameFillRectangle(const VIVect2I *corners);
    void FrameRectangle(const VIVect2I *corners, const VIColor32F *color, int width);
    void FillRectangle(const VIVect2I *corners, const VIColor32F *color);
    int BlitBar(const unsigned short *text, VIColor32F color, VIVect2I at, VIUITexId ends, VIUITexId middle, int width, VIAlphaBlendMode mode, float alpha, unsigned int flags, int shadow);
    int BlitBar(const unsigned short *text, VIColor32F color, VIVect2I at, VIUITexId left, VIUITexId right, VIUITexId middle, int width, VIAlphaBlendMode mode, float alpha, unsigned int flags, int shadow);
    int DrawCenteredStringEx(const unsigned short *text, int x, int y, VIColor32F color, unsigned int flags, int shadow);
    int BlitVertBar(VIVect2I at, VIUITexId top, VIUITexId bottom, VIUITexId middle, int height, VIAlphaBlendMode mode, float alpha);
    int BlitRect(VIUITexId texture, VIVect2I at, VIVect2I size, VIAlphaBlendMode mode, float alpha);
    int BlitFillFrame(VIVect2I at, VIVect2I size, VIUIFrameParam frame, VIUITexId fill, VIAlphaBlendMode mode, float alpha, unsigned char flags);
    int BlitFillStuddedFrame(VIVect2I at, VIVect2I size, VIUIFrameParam frame, VIUIFrameParam studs, VIUITexId fill, int studsAcross, int studsDown, VIAlphaBlendMode mode, float alpha, unsigned char flags);
    int BlitHorz(VIVect2I at, VIUITexId texture, int length, VIAlphaBlendMode mode, float alpha, unsigned int flags);
    int BlitVert(VIVect2I at, VIUITexId texture, int length, VIAlphaBlendMode mode, float alpha, unsigned int flags);
    int BlitEx(VIUITexId texture, VIVect2I at, VIAlphaBlendMode mode, float alpha, unsigned int flags);
    int BlitEx(VIUITexId texture, VIVect2I at, VIVect2I size, VIAlphaBlendMode mode, float alpha, unsigned int flags);
    int BlitFrame(VIVect2I at, VIVect2I size, VIUIFrameParam frame, VIAlphaBlendMode mode, float alpha, unsigned char flags);
    int BlitStuddedFrame(VIVect2I at, VIVect2I size, VIUIFrameParam frame, VIUIFrameParam studs, int studsAcross, int studsDown, VIAlphaBlendMode mode, float alpha, unsigned char flags);

    int unknown0[18];
    VIRaster *raster;           // 0x48
};

void VIUI::FillRectangle(const VIVect2I *corners, const VIColor32F *color)
{
    raster->SetSolidFillUIMaterial();
    VIVect2I second(corners[1].x, corners[0].y);
    VIVect2I fourth(corners[0].x, corners[1].y);
    raster->BeginTriFan();
    raster->Color(*color);
    raster->Vertex(corners[0]);
    raster->Vertex(second);
    raster->Vertex(corners[1]);
    raster->Vertex(fourth);
    raster->EndTriFan();
}

// White, with a black inside.
void VIUI::FrameFillRectangle(const VIVect2I *corners)
{
    VIVect2I r[2];
    VIColor32F white(1.0f, 1.0f, 1.0f, 1.0f);
    VIColor32F black(0.0f, 0.0f, 0.0f, 1.0f);
    r[0] = corners[0];
    r[1] = corners[1];
    FillRectangle(r, &white);
    r[0] += VIVect2I(2, 2);
    r[1] -= VIVect2I(2, 2);
    FillRectangle(r, &black);
}

void VIUI::FrameRectangle(const VIVect2I *corners, const VIColor32F *color, int width)
{
    VIVect2I r[2];
    r[0] = corners[0];
    r[1] = corners[1];
    r[1].x = r[0].x + width;
    FillRectangle(r, color);
    r[0] = corners[0];
    r[1] = corners[1];
    r[1].y = r[0].y + width;
    FillRectangle(r, color);
    r[0] = corners[0];
    r[1] = corners[1];
    r[0].x = r[1].x - width;
    FillRectangle(r, color);
    r[0] = corners[0];
    r[1] = corners[1];
    r[0].y = r[1].y - width;
    FillRectangle(r, color);
}

int VIUI::BlitBar(const unsigned short *text, VIColor32F color, VIVect2I at, VIUITexId ends, VIUITexId middle, int width, VIAlphaBlendMode mode, float alpha, unsigned int flags, int shadow)
{
    VIVect2I inset;
    VIVect2I textAt;
    VIVect2I to(at);
    VIUITexture *endPicture = GetUITexture(ends);
    VIUITexture *middlePicture = GetUITexture(middle);
    if (!endPicture || !middlePicture)
        return -1;
    BlitEx(ends, to, mode, alpha, 0);
    to.x += endPicture->width;
    if (middlePicture->name == VIUIICON_TILE) {
        BlitHorz(to, middle, width - endPicture->width * 2, mode, alpha, 0);
    } else {
        VIVect2I size(width - endPicture->width * 2, middlePicture->height);
        BlitEx(middle, to, size, mode, alpha, 0);
    }
    to.x = at.x + width - endPicture->width;
    BlitEx(ends, to, mode, alpha, 1);
    inset.Set(0, 3);
    if (flags == 1)
        textAt.Set(at.x + endPicture->width - inset.x, at.y + middlePicture->height / 2 - inset.y);
    else
        textAt.Set(at.x + width / 2 - inset.x, at.y + middlePicture->height / 2 - inset.y);
    DrawCenteredStringEx(text, textAt.x, textAt.y, color, flags, shadow);
    return 0;
}

int VIUI::BlitBar(const unsigned short *text, VIColor32F color, VIVect2I at, VIUITexId left, VIUITexId right, VIUITexId middle, int width, VIAlphaBlendMode mode, float alpha, unsigned int flags, int shadow)
{
    VIVect2I inset;
    VIVect2I textAt;
    VIVect2I to(at);
    VIUITexture *leftPicture = GetUITexture(left);
    VIUITexture *rightPicture = GetUITexture(right);
    VIUITexture *middlePicture = GetUITexture(middle);
    if (!leftPicture || !rightPicture || !middlePicture)
        return -1;
    BlitEx(left, to, mode, alpha, 0);
    to.x += leftPicture->width;
    if (middlePicture->name == VIUIICON_TILE) {
        BlitHorz(to, middle, width - leftPicture->width - rightPicture->width, mode, alpha, 0);
    } else {
        VIVect2I size(width - leftPicture->width - rightPicture->width, middlePicture->height);
        BlitEx(middle, to, size, mode, alpha, 0);
    }
    to.x = at.x + width - rightPicture->width;
    BlitEx(right, to, mode, alpha, 0);
    inset.Set(0, 3);
    if (flags == 1)
        textAt.Set(at.x + leftPicture->width - inset.x, at.y + middlePicture->height / 2 - inset.y);
    else
        textAt.Set(at.x + width / 2 - inset.x, at.y + middlePicture->height / 2 - inset.y);
    DrawCenteredStringEx(text, textAt.x, textAt.y, color, flags, shadow);
    return 0;
}

int VIUI::BlitVertBar(VIVect2I at, VIUITexId top, VIUITexId bottom, VIUITexId middle, int height, VIAlphaBlendMode mode, float alpha)
{
    VIVect2I to(at);
    VIUITexture *topPicture = GetUITexture(top);
    VIUITexture *bottomPicture = GetUITexture(bottom);
    VIUITexture *middlePicture = GetUITexture(middle);
    if (!topPicture || !bottomPicture || !middlePicture)
        return -1;
    BlitEx(top, to, mode, alpha, 0);
    to.y += topPicture->height;
    if (middlePicture->name == VIUIICON_TILE) {
        BlitVert(to, middle, height - topPicture->height - bottomPicture->height, mode, alpha, 0);
    } else {
        VIVect2I size(middlePicture->width, height - topPicture->height - bottomPicture->height);
        BlitEx(middlePicture->id, to, size, mode, alpha, 0);
    }
    to.y = at.y + height - bottomPicture->height;
    BlitEx(bottom, to, mode, alpha, 0);
    return 0;
}

// Fills the rectangle with whole pictures, and with parts of them on the right and at the bottom.
int VIUI::BlitRect(VIUITexId texture, VIVect2I at, VIVect2I size, VIAlphaBlendMode mode, float alpha)
{
    VIVect2I rest;
    VIUITexture *picture = GetUITexture(texture);
    if (!picture)
        return -1;
    VIVect2I to(at);
    if (picture->name == VIUIICON_TILE) {
        while (to.x + picture->width < at.x + size.x) {
            while (to.y + picture->height < at.y + size.y) {
                BlitEx(texture, to, mode, alpha, 0);
                to.y += picture->height;
            }
            to.x += picture->width;
            rest.y = at.y + size.y - to.y;
            to.y = at.y;
        }
        rest.x = at.x + size.x - to.x;
        while (to.y + picture->height < at.y + size.y) {
            BlitEx(texture, to, VIVect2I(rest.x, picture->height), mode, alpha, 0);
            to.y += picture->height;
        }
        to.x = at.x;
        while (to.x + picture->width < at.x + size.x) {
            BlitEx(texture, to, VIVect2I(picture->width, rest.y), mode, alpha, 0);
            to.x += picture->width;
        }
        BlitEx(texture, to, VIVect2I(rest.x, rest.y), mode, alpha, 0);
    } else {
        BlitEx(picture->id, VIVect2I(at.x, at.y), VIVect2I(size.x, size.y), mode, alpha, 0);
    }
    return 0;
}

int VIUI::BlitFillFrame(const VIVect2I at, const VIVect2I size, VIUIFrameParam frame, VIUITexId fill, VIAlphaBlendMode mode, float alpha, unsigned char flags)
{
    VIUITexture *first = GetUITexture(frame.unknown0);
    VIUITexture *last = GetUITexture(frame.unknown20);
    VIUITexture *picture = GetUITexture(fill);
    if (!first || !last || !picture)
        return -1;
    VIVect2I inside;
    VIVect2I insideSize;
    inside.Set(at.x + first->width, at.y + first->height);
    insideSize.Set(size.x - first->width - last->width, size.y - first->height - last->height);
    BlitRect(fill, inside, insideSize, mode, alpha);
    return BlitFrame(at, size, frame, mode, alpha, flags);
}

int VIUI::BlitFillStuddedFrame(const VIVect2I at, const VIVect2I size, VIUIFrameParam frame, VIUIFrameParam studs, VIUITexId fill, int studsAcross, int studsDown, VIAlphaBlendMode mode, float alpha, unsigned char flags)
{
    VIUITexture *first = GetUITexture(frame.unknown0);
    VIUITexture *last = GetUITexture(frame.unknown20);
    VIUITexture *picture = GetUITexture(fill);
    if (!first || !last || !picture)
        return -1;
    VIVect2I inside;
    VIVect2I insideSize;
    inside.Set(at.x + first->width, at.y + first->height);
    insideSize.Set(size.x - first->width - last->width, size.y - first->height - last->height);
    BlitRect(fill, inside, insideSize, mode, alpha);
    return BlitStuddedFrame(at, size, frame, studs, studsAcross, studsDown, mode, alpha, flags);
}

// One picture again and again, or stretched.
int VIUI::BlitHorz(VIVect2I at, VIUITexId texture, int length, VIAlphaBlendMode mode, float alpha, unsigned int flags)
{
    if (length <= 0)
        return 0;
    VIVect2I to(at);
    VIUITexture *picture = GetUITexture(texture);
    if (!picture)
        return -1;
    if (picture->name == VIUIICON_TILE) {
        while (to.x + picture->width < at.x + length) {
            BlitEx(texture, to, mode, alpha, flags);
            to.x += picture->width;
        }
        int rest = at.x + length - to.x;
        BlitEx(texture, to, VIVect2I(rest, picture->height), mode, alpha, flags);
    } else {
        VIVect2I size(length, picture->height);
        BlitEx(texture, to, size, mode, alpha, flags);
    }
    return 0;
}

// One picture again and again, downwards.
int VIUI::BlitVert(VIVect2I at, VIUITexId texture, int length, VIAlphaBlendMode mode, float alpha, unsigned int flags)
{
    if (length <= 0)
        return 0;
    VIVect2I to(at);
    VIUITexture *picture = GetUITexture(texture);
    if (!picture)
        return -1;
    if (picture->name == VIUIICON_TILE) {
        while (to.y + picture->height < at.y + length) {
            BlitEx(texture, to, mode, alpha, flags);
            to.y += picture->height;
        }
        int rest = at.y + length - to.y;
        BlitEx(texture, to, VIVect2I(picture->width, rest), mode, alpha, flags);
    } else {
        VIVect2I size(picture->width, length);
        BlitEx(texture, to, size, mode, alpha, flags);
    }
    return 0;
}
