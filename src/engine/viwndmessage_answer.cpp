// VIWndMessage: a text in a window with one or two answers below it. The classes are partial.
#define VIWNDMESSAGE_WHOLE
#include "viuiwindow.h"

#ifdef NONMATCHING
// 46/58: the copy of the place is scheduled later than in retail.
void VIWndMessage::Setup(const unsigned short *newTitle, const unsigned short *newText, VIMESSAGEPROMPT newPrompt, const VIVect2I &newAt, int newWidth)
{
    VIString::strcpy16(title, sizeof(title), newTitle);
    VIString::strcpy16(text, sizeof(text), newText);
    prompt = newPrompt;
    at = newAt;
    width = newWidth;
    window.Init(mUI, VIVect2I(0, 0), at, newWidth, 20, 0);
    rows = window.CountLines(text, newWidth - 80) + 3;
    selection = 0;
}
#endif

void VIWndMessage::OnKeyDown(int key)
{
    switch (key) {
    case 136:
        if (selection > 0) {
            selection--;
            window.ResetTickPulse();
            mUI->SoundPlay(VIUISOUND_KEY);
            return;
        }
        break;
    case 137:
        if (selection < (prompt ? 1 : 0)) {
            selection++;
            window.ResetTickPulse();
            mUI->SoundPlay(VIUISOUND_KEY);
            return;
        }
        break;
    case 134:
        Hide();
        parent->OnMessage(this, 307, selection, 0);
        if (!prompt) {
            mUI->SoundPlay(VIUISOUND_OK);
            return;
        }
        mUI->SoundPlay(selection ? VIUISOUND_BACK : VIUISOUND_OK);
        break;
    }
}
