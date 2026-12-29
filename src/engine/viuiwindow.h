// The user interface as the windows that draw themselves see it (srs/VIUI, srs/VIUIWindow, srs/VIWnd). The classes are partial.
#ifndef VIUIWINDOW_H
#define VIUIWINDOW_H

#pragma interface

#define VIVECT2I_COPY
#include "vimath.h"

class VIRaster;
class VIDictionary;

struct VIColor32 {
    unsigned char r, g, b, a;

    VIColor32(unsigned char ar, unsigned char ag, unsigned char ab, unsigned char aa = 255) { r = ar; g = ag; b = ab; a = aa; }
};

struct VIColor32F {
    float r, g, b, a;

    VIColor32F() { r = 0.0f; g = 0.0f; b = 0.0f; a = 0.0f; }
    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
    void Set(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
    void SetAlpha(float aa) { a = aa; }
};

class VIStringTable {
public:
    unsigned short *GetString(int id, int language);

    int unknown0[12];
};

class VIString {
public:
    static char *str16to8(char *to, unsigned int size, const unsigned short *from);
    static unsigned short *str8to16(unsigned short *to, unsigned int size, const char *from);
    static unsigned short *strcpy16(unsigned short *to, unsigned int size, const unsigned short *from);
    static unsigned short *strcat16(unsigned short *to, unsigned int size, const unsigned short *from);
    static unsigned short *strcat16(unsigned short *to, unsigned int size, const char *from);
#ifdef VISTRING_COMPARE
    static int strcmp16(const unsigned short *a, const unsigned short *b);
#endif
    static int strlen16(const unsigned short *text);
    static unsigned short *strncpy16(unsigned short *to, unsigned int size, const unsigned short *from, int count);
#ifdef VISTRING_SNPRINTF
    static void snprintf(char *to, int size, const char *format, ...);
#endif
    static void snprintf16(unsigned short *to, int size, const char *format, ...);
    static void snprintf16(unsigned short *to, int size, const unsigned short *format, ...);
};

enum VIUICOLOR { VIUICOLOR_NORMAL, VIUICOLOR_SELECTED, VIUICOLOR_2, VIUICOLOR_3 };
enum VIUISoundId { VIUISOUND_BACK = 8, VIUISOUND_NO = 9, VIUISOUND_KEY = 11, VIUISOUND_OK = 13, VIUISOUND_ALERT = 15 };
enum VIMESSAGEPROMPT { VIMESSAGEPROMPT_NONE };
enum VIAlphaBlendMode { VIALPHABLEND_NONE, VIALPHABLEND_3 = 3 };
enum VIUITexId {};

class VIFont {
public:
    void SetTextColor(const VIColor32 &color);
    int GetHeight(VIRaster *raster, VIDictionary *dictionary);
    int GetStringWidth(VIRaster *raster, VIDictionary *dictionary, const char *text);
    int GetStringWidth(VIRaster *raster, VIDictionary *dictionary, const unsigned short *text);
    void SetTextColor(const VIColor32F &color);
    int DrawString(VIRaster *raster, VIDictionary *dictionary, const unsigned short *text, int x, int y);
    int DrawString(VIRaster *raster, VIDictionary *dictionary, const char *text, int x, int y);
    int DrawCenteredString(VIRaster *raster, VIDictionary *dictionary, const unsigned short *text, int x, int y, unsigned int flags);
    int DrawCenteredString(VIRaster *raster, VIDictionary *dictionary, const char *text, int x, int y, unsigned int flags);

    int unknown0[4];
};

// the eight textures of a frame, each with its flags
struct VIUIFrameParam {
    struct Part {
        VIUITexId texture;
        unsigned int flags;
    };

    Part leftTop, top, rightTop, right, rightBottom, bottom, leftBottom, left;
};

class VIUI {
public:
    void Begin2D();
    void End2D();
    int SoundPlay(VIUISoundId sound);
    int Blit(int texture, VIVect2I at, VIAlphaBlendMode mode, float alpha, unsigned int flags);
    int Blit(VIUITexId texture, VIVect2I at);
    int BlitEx(VIUITexId texture, VIVect2I at, VIAlphaBlendMode mode, float alpha, unsigned int flags);
#if defined(VIUI_STRETCHBLIT) || defined(VIUIWINDOW_FRAMES)
    int StretchBlitEx(VIUITexId texture, VIVect2I at, VIVect2I size, VIAlphaBlendMode mode, float alpha);
#endif
    int BlitRect(VIUITexId texture, VIVect2I at, VIVect2I size, VIAlphaBlendMode mode, float alpha);
    int BlitHorz(VIVect2I at, VIUITexId texture, int width, VIAlphaBlendMode mode, float alpha, unsigned int flags);
    int BlitVert(VIVect2I at, VIUITexId texture, int height, VIAlphaBlendMode mode, float alpha, unsigned int flags);
    int BlitFrame(VIVect2I at, VIVect2I size, VIUIFrameParam frame, VIAlphaBlendMode mode, float alpha, unsigned char left);
    int BlitStuddedFrame(VIVect2I at, VIVect2I size, VIUIFrameParam frame, VIUIFrameParam studs, int columns, int rows,
                         VIAlphaBlendMode mode, float alpha, unsigned char left);
    int BlitFillFrame(VIVect2I at, VIVect2I size, VIUIFrameParam frame, VIUITexId fill, VIAlphaBlendMode mode, float alpha,
                      unsigned char left);
    int BlitBar(const char *text, VIColor32F color, VIVect2I at, VIUITexId texture, VIUITexId ends, int width,
                VIAlphaBlendMode mode, float alpha, unsigned int flags, int shadow);
    int BlitBar(const unsigned short *text, VIColor32F color, VIVect2I at, VIUITexId texture, VIUITexId ends, int width,
                VIAlphaBlendMode mode, float alpha, unsigned int flags, int shadow);
    void FillRectangle(const VIVect2I *corners, const VIColor32F *color);
    int DrawStringEx(const unsigned short *text, int x, int y, VIColor32F color, int shadow);
    int DrawCenteredStringEx(const unsigned short *text, int x, int y, VIColor32F color, unsigned int flags, int shadow);
    unsigned short *GetString(int id) { return strings.GetString(id, language); }

    // the font, with the raster and the dictionary filled in
    int TextWidth(const char *text) { return font.GetStringWidth(raster, dictionary, text); }
    int TextWidth(const unsigned short *text) { return font.GetStringWidth(raster, dictionary, text); }
    int TextHeight() { return font.GetHeight(raster, dictionary); }
    void Print(int x, int y, const unsigned short *text) { font.DrawString(raster, dictionary, text, x, y); }
    void PrintCentered(const char *text, int x, int y, unsigned int flags) { font.DrawCenteredString(raster, dictionary, text, x, y, flags); }

    VIStringTable strings;      // 0x00
    int language;               // 0x30
    int unknown34;
    VIFont font;                // 0x38
    VIRaster *raster;           // 0x48
#ifdef VIUI_SOUNDDEVICE
    class VISoundDevice *soundDevice;   // 0x4C
#else
    int unknown4C;
#endif
    VIDictionary *dictionary;   // 0x50
};

// a colour without a constructor
struct VIPlainColor {
    float r, g, b, a;
};

class VIUIWindow {
public:
#ifdef VIUIWINDOW_CTOR
    VIUIWindow();
    ~VIUIWindow();
#endif
    int Init(VIUI *ui, const VIVect2I &at, const VIVect2I &middle, int width, int rowCount, int flags);
    void Open(bool now);
    void Close(bool now);
    void SetTitle(const char *text);
    void SetTitle(const unsigned short *text);
    int Draw();
#ifdef VIUIWINDOW_STATE
    int IsOpening() const;
    int IsOpen() const;
#endif
    void Text(const unsigned short *text, int column, int row, VIUICOLOR color, unsigned int flags);
    int TextBox(const unsigned short *text, int column, int row, int width, int rows, VIUICOLOR color, unsigned int flags);
    int TextBox(const unsigned short *text, int column, int row, int width, int rows, const VIColor32F &color, unsigned int flags);
    int TickR(int column, int row, bool pulse);
    void DrawProgress(int column, int row, int width, float progress);
    void ResetTickPulse();
    float TickPulse() const;
    void DrawFrame(int column, int row, int width, int rows, unsigned int flags);
#if defined(VIUIWINDOW_HSCROLL) || defined(VIUIWINDOW_FRAMES)
    void DrawHScroll(int column, int row, int width, float amount, unsigned int flags);
#endif
#ifdef VIUIWINDOW_FRAMES
    void DrawVScroll(VIVect2I at, int size, float amount, unsigned int flags);
    void Text(const unsigned short *text, int column, int row, const VIColor32F &color, unsigned int flags);
    int RowHeight() const { return ui->font.GetHeight(ui->raster, ui->dictionary) - 4; }
#endif
#if defined(VIUIWINDOW_VSCROLL) || defined(VIUIWINDOW_FRAMES)
    void DrawFrameVScroll(int column, int row, int width, int rows, float amount);
#endif
    const unsigned short *T(const char *text);
#ifdef VIUIWINDOW_T16
    const unsigned short *T(const unsigned short *text);
#endif
    int CountLines(const unsigned short *text, int width);
    VIVect2I RowCenter(int row);
    void CopyAsteriks(unsigned short *to, int size, int count);
    void AppendEllipsis(unsigned short *text, int width);
    int TextWidth(const unsigned short *text);
    void DrawTextInternal(const unsigned short *text, int x, int y, const VIColor32F &color, unsigned int flags);
    int Width() const { return size.x; }
    VIVect2I Corner() const { return VIVect2I(middle.x - (size.x >> 1), middle.y - (size.y >> 1)); }
    VIVect2I Middle() const { return middle; }
    VIVect2I End() const { return VIVect2I(middle.x + (size.x >> 1), middle.y + (size.y >> 1)); }
    float Amount() const { return openAmount; }

    VIUI *ui;                   // 0x000
    VIVect2I at;                // 0x004
    VIVect2I middle;            // 0x00C
    VIVect2I size;              // 0x014
    int scroll;                 // 0x01C
    int rows;                   // 0x020
    int state;                  // 0x024
    float openAmount;           // 0x028
    float openDirection;        // 0x02C: 1 opening, -1 closing
    char title[256];            // 0x030
    VIPlainColor colors[3];     // 0x130
    long tickStart;             // 0x160
    int frame;                  // 0x168: 0 to 2
    int unknown16C;
};

class VIApp;

class VIWnd {
public:
    static VIUI *mUI;
    static VIWnd *mFocus;

#ifdef VIWND_CTOR
    VIWnd();
#endif
    static VIUI *UI() { return mUI; }
    VIApp *GetAppPtr();
#ifdef VIWND_SETAPPPTR
    void SetAppPtr(void *app);
#endif
    void SetFocus(VIWnd *child, bool now);
    void AddChild(VIWnd *child);
    void RemoveChild(VIWnd *child);
    void Show() { visible = 1; }
    void Hide() { visible = 0; }

    int unknown0[5];
    VIWnd *parent;              // 0x14
    int unknown18;
    int visible;                // 0x1C

    virtual ~VIWnd();           // the table is at 0x20
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void OnKeyDown(int key);
    virtual void OnMessage(VIWnd *from, int message, int value, int extra);
};

class VIWndMessage : public VIWnd {
public:
    void Setup(const unsigned short *title, const unsigned short *text, VIMESSAGEPROMPT prompt, const VIVect2I &at, int width);
#ifdef VIWNDMESSAGE_WHOLE
#ifdef VIWNDMESSAGE_DRAW
    virtual void OnDrawSelf();
    const unsigned short *PromptText(const unsigned short *text, int marked);
    void Setup(const char *title, const unsigned short *text, VIMESSAGEPROMPT prompt, const VIVect2I &at, int width);
    void Setup(const char *title, const char *text, VIMESSAGEPROMPT prompt, const VIVect2I &at, int width);
#endif
    virtual void OnKeyDown(int key);

    int unknown24;
    VIUIWindow window;          // 0x028
    unsigned short title[32];   // 0x198
    unsigned short text[256];   // 0x1D8
    int selection;              // 0x3D8
    VIVect2I at;                // 0x3DC
    int width;                  // 0x3E4
    int rows;                   // 0x3E8
    int prompt;                 // 0x3EC
    int unknown3F0[32];
#else

    int unknown24[275];
#endif
};

#endif
