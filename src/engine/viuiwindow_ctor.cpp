// srs/VIUIWindow: the constructor.
#define VIUIWINDOW_CTOR
#include "viuiwindow.h"

VIUIWindow::VIUIWindow()
{
    state = 0;
    openAmount = 0;
    openDirection = 0;
    title[0] = 0;
    tickStart = 0;
}
