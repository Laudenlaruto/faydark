// VIWndDnas::OnDrawSelf: the state of the check in, or why it failed. The classes are partial.
#include "viuiwindow.h"

enum VIResourceType { VIRESOURCE_SURFACE = 1 };

int VIHashResourceID_Icon(const char *name);

class VIDictionary {
public:
    int FindTyped(unsigned int id, VIResourceType type, int &index);
};

class VIRaster {
public:
    int Blit(int surface, unsigned int flags, const VIVect2I &at, VIAlphaBlendMode mode, float alpha);
};

class VIScene {
public:
    char unknown0[0x4B98];
    VIDictionary *dictionary;   // 0x4B98
    VIRaster *raster;           // 0x4B9C
};

struct sceDNAS2Status {
    int code;                   // 0x00
    int sub_code;               // 0x04
    int progress;               // 0x08
    int unknownC;
};

class VIWndDnas : public VIWnd {
public:
    void OnDrawSelf();
    void DrawFakeSplashInterface();
    const unsigned short *DnasErrorString(sceDNAS2Status *status);

    int unknown24;
    VIUIWindow windows[2];      // 0x028
    VIScene *scene;             // 0x308
    int logo;                   // 0x30C: -1 until it is looked up
    VIUIWindow window;          // 0x310
    sceDNAS2Status status;      // 0x480
    int failed;                 // 0x490
};

void VIWndDnas::OnDrawSelf()
{
    static int ellipseCount;
    ellipseCount++;
    VIUI *ui = UI();
    VIRaster *raster = scene->raster;
    if (logo == -1) {
        VIDictionary *dictionary = scene->dictionary;
        dictionary->FindTyped(VIHashResourceID_Icon("dnas_64"), VIRESOURCE_SURFACE, logo);
    }
    int withLogo = 0;
    unsigned short text[512];

    ui->Begin2D();
    DrawFakeSplashInterface();
    failed = 0;
    VIString::strcpy16(text, 1024, UI()->GetString(0x323));
    VIString::strcat16(text, 1024, " ");
    if (status.code == 0 && status.sub_code == 0) {
        withLogo = 1;
        VIString::strcat16(text, 1024, UI()->GetString(0x309));
    } else {
        switch (status.code) {
        case 1:
            VIString::strcat16(text, 1024, UI()->GetString(0x2FA));
            break;
        case 2:
        case 3:
        case 4:
            withLogo = 1;
            switch (status.progress) {
            case 0:
                VIString::strcat16(text, 1024, UI()->GetString(0x307));
                break;
            case 1:
                VIString::strcat16(text, 1024, UI()->GetString(0x2F6));
                if (ellipseCount > 120)
                    ellipseCount = 0;
                if (ellipseCount < 30)
                    VIString::snprintf16(text, 1024, text);
                else if (ellipseCount < 60)
                    VIString::snprintf16(text, 1024, "%S.", text);
                else if (ellipseCount < 90)
                    VIString::snprintf16(text, 1024, "%S..", text);
                else
                    VIString::snprintf16(text, 1024, "%S...", text);
                break;
            case 2:
                VIString::strcat16(text, 1024, UI()->GetString(0x2EC));
                break;
            case 3:
                VIString::strcat16(text, 1024, UI()->GetString(0x2ED));
                withLogo = 0;
                break;
            case 5:
                VIString::strcat16(text, 1024, UI()->GetString(0x2FE));
                break;
            case 7:
                VIString::strcat16(text, 1024, UI()->GetString(0x2FD));
                break;
            case 8:
                VIString::strcat16(text, 1024, UI()->GetString(0x306));
                break;
            }
            break;
        case 5:
            VIString::strcat16(text, 1024, UI()->GetString(0x2FC));
            break;
        case 6:
            failed = 1;
            VIString::strcpy16(text, 1024, DnasErrorString(&status));
            break;
        case 7:
            failed = 1;
            VIString::strcpy16(text, 1024, DnasErrorString(&status));
            break;
        case 8:
        case 9:
            break;
        }
    }
    if (failed)
        withLogo = 0;
    int left = withLogo ? 150 : 40;
    int lines = window.CountLines(text, window.Width() - left - 40);
    if (failed)
        window.Init(UI(), VIVect2I(0, 0), VIVect2I(320, 246), 470, lines + 3, 0);
    else if (withLogo)
        window.Init(UI(), VIVect2I(0, 0), VIVect2I(320, 246), 470, 10, 0);
    else
        window.Init(UI(), VIVect2I(0, 0), VIVect2I(320, 246), 470, lines + 2, 0);
    window.Draw();
    if (logo >= 0 && withLogo)
        raster->Blit(logo, 0, VIVect2I(window.Corner().x + 20, window.Corner().y + 13), VIALPHABLEND_3, window.Amount());
    if (withLogo) {
        window.TextBox(text, left, 3, window.Width() - left - 40, 4, VIUICOLOR_NORMAL, 0);
        window.TextBox(UI()->GetString(0x741), 40, 8, window.Width() - 80, 2, VIUICOLOR_NORMAL, 8);
    } else {
        window.TextBox(text, left, 1, window.Width() - left - 40, lines, VIUICOLOR_NORMAL, 0);
    }
    if (failed) {
        VIString::str8to16(text, 1024, "|x ");
        if (status.sub_code == -9999)
            VIString::strcat16(text, 1024, UI()->GetString(0x312));
        else
            VIString::strcat16(text, 1024, UI()->GetString(0x2F8));
        if (withLogo)
            window.Text(text, 40, 6, VIUICOLOR_NORMAL, 0);
        else
            window.Text(text, 40, lines + 2, VIUICOLOR_NORMAL, 0);
    }
    ui->End2D();
}
