// Small members of srs/VIGUIPage.
#include "viguipage.h"

extern "C" char *strncpy(char *, const char *, unsigned int);

void VIGUIPage::SetName(const char *a0)
{
    strncpy((char *)this, a0, 0x3F);
}
