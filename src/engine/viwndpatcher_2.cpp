// Small accessors of srs/VIWndPatcher_2. The classes are partial: only the members these functions touch.

class VIWndReadMessage {
public:
    void AppendMessage(const unsigned short *text);
};

class VIWndPatcher {
public:
    void AppendMessage(const unsigned short *text);
    int State();
    void SetState(int a0);
    int Selection() const;
    void SetRestartRequired(int a0);

    char pad0[0x478 - 0x0];
    int f478;
    int f47C;
    char pad480[0x484 - 0x480];
    int f484;
    char pad488[0x908 - 0x488];
    VIWndReadMessage message;
};

int VIWndPatcher::State()
{
    return f47C;
}

void VIWndPatcher::SetState(int a0)
{
    f47C = a0;
}

int VIWndPatcher::Selection() const
{
    return f478;
}

void VIWndPatcher::SetRestartRequired(int a0)
{
    f484 = a0;
}

#include "vicontainers.h"

class VIVect3;

template VIArray<VIVect3>::VIArray();
#include "vimath.h"


template VIArray<VIVect3>::~VIArray();

void VIWndPatcher::AppendMessage(const unsigned short *text)
{
    message.AppendMessage(text);
}
