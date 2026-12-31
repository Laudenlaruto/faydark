// VIGUIDialog constructor.
#include "viguidialog.h"

extern "C" void *memset(void *s, int c, unsigned int n);

VIGUIDialog::VIGUIDialog()
{
    memset(action, 0, sizeof(action));
    waiting = 0;
    ticks = 0;
}
