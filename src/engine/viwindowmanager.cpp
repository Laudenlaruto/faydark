// Small accessors of srs/VIWindowManager.

#include "viwindowmanager.h"

extern "C" void *memset(void *, int, unsigned int);

void VIWindowManager::Free()
{
}

VIWnd *VIWindowManager::Root() const
{
    return root;
}

void VIWindowManager::SetRoot(VIWnd *a0)
{
    root = a0;
}

int VIWindowManager::Init(VIPad *a0, VIKeyboard *a1)
{
    pad = a0;
    keyboard = a1;
    memset(&last, 0, sizeof(last));
    return 0;
}
