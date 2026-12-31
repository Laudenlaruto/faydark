// VIGUIPage::InternalInit.
#include "viguipage.h"

extern "C" void *memset(void *s, int c, __SIZE_TYPE__ n);

void VIGUIPage::InternalInit()
{
    memset(this, 0, 0x40);
    renderer = 0;
    selector = 0;
    selectorX = -1;
    selectorY = -1;
    alpha = 1.0f;
    alphaStep = 0.03f;
}
