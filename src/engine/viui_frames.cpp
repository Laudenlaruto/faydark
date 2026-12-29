// VIUI: frames made of four corners and four edges, and the studs on their edges. The classes are partial.
#include "viuiwindow.h"

struct VIUITexture {
    int unknown0[4];
    int width;                  // 0x10
    int height;                 // 0x14
};

VIUITexture *GetUITexture(VIUITexId id);

#ifdef NONMATCHING
// 270/272: in the place of the left edge retail takes the address of the sum before it stores the offset.
// Not it: the class VIVect2I (32 forms of its constructors, copy and operator+), the form of the call (39), a function for the sum (16).
int VIUI::BlitFrame(VIVect2I at, VIVect2I size, VIUIFrameParam frame, VIAlphaBlendMode mode, float alpha, unsigned char left)
{
    VIVect2I begin;
    VIVect2I end;
    VIVect2I unused1;
    VIVect2I unused2;

    if (size.x <= 0 || size.y <= 0)
        return 0;
    begin = at;
    end = size + at;
    VIUITexture *leftTop = GetUITexture(frame.leftTop.texture);
    VIUITexture *rightTop = GetUITexture(frame.rightTop.texture);
    VIUITexture *rightBottom = GetUITexture(frame.rightBottom.texture);
    VIUITexture *leftBottom = GetUITexture(frame.leftBottom.texture);
    if (!leftTop || !rightTop || !rightBottom || !leftBottom)
        return -1;
    BlitHorz(begin + VIVect2I(left ? leftTop->width : 0, 0), frame.top.texture,
             left ? size.x - leftTop->width - rightTop->width : size.x - rightTop->width, mode, alpha, frame.top.flags);
    BlitHorz(VIVect2I(left ? begin.x + leftBottom->width : begin.x, end.y - leftBottom->height), frame.bottom.texture,
             left ? size.x - leftBottom->width - rightBottom->width : size.x - rightBottom->width, mode, alpha,
             frame.bottom.flags);
    if (left)
        BlitVert(begin + VIVect2I(0, leftTop->height), frame.left.texture, size.y - leftTop->height - leftBottom->height, mode,
                 alpha, frame.left.flags);
    BlitVert(VIVect2I(end.x - rightTop->width, begin.y + rightTop->height), frame.right.texture,
             size.y - rightTop->height - rightBottom->height, mode, alpha, frame.right.flags);
    if (left)
        BlitEx(frame.leftTop.texture, begin, mode, alpha, frame.leftTop.flags);
    BlitEx(frame.rightTop.texture, VIVect2I(end.x - rightTop->width, begin.y), mode, alpha, frame.rightTop.flags);
    if (left)
        BlitEx(frame.leftBottom.texture, VIVect2I(begin.x, end.y - leftBottom->height), mode, alpha, frame.leftBottom.flags);
    BlitEx(frame.rightBottom.texture, VIVect2I(end.x - rightBottom->width, end.y - rightBottom->height), mode, alpha,
           frame.rightBottom.flags);
    return 0;
}
#endif

int VIUI::BlitStuddedFrame(VIVect2I at, VIVect2I size, VIUIFrameParam frame, VIUIFrameParam studs, int columns, int rows,
                           VIAlphaBlendMode mode, float alpha, unsigned char left)
{
    VIVect2I stud;
    int i;

    BlitFrame(at, size, frame, mode, alpha, left);
    stud = at;
    VIUITexture *texture = GetUITexture(studs.top.texture);
    if (!texture)
        return -1;
    int step = size.x / (columns + 1) - texture->width / 2;
    for (i = columns; i > 0; i--) {
        stud.x += step;
        BlitEx(studs.top.texture, stud, mode, alpha, studs.top.flags);
    }
    stud = at;
    texture = GetUITexture(studs.bottom.texture);
    if (!texture)
        return -1;
    stud.y += size.y - texture->height;
    step = size.x / (columns + 1) - texture->width / 2;
    for (i = columns; i > 0; i--) {
        stud.x += step;
        BlitEx(studs.bottom.texture, stud, mode, alpha, studs.bottom.flags);
    }
    if (left) {
        stud = at;
        texture = GetUITexture(studs.left.texture);
        if (!texture)
            return -1;
        step = size.y / (rows + 1) - texture->height / 2;
        for (i = rows; i > 0; i--) {
            stud.y += step;
            BlitEx(studs.left.texture, stud, mode, alpha, studs.left.flags);
        }
    }
    stud = at;
    texture = GetUITexture(studs.right.texture);
    if (!texture)
        return -1;
    stud.x += size.x - texture->width;
    step = size.y / (rows + 1) - texture->height / 2;
    for (i = rows; i > 0; i--) {
        stud.y += step;
        BlitEx(studs.right.texture, stud, mode, alpha, studs.right.flags);
    }
    return 0;
}
