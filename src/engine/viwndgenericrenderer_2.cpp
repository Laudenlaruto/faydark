// Small accessors of srs/VIWndGenericRenderer_2. The classes are partial: only the members these functions touch.

extern "C" char *strncpy(char *, const char *, unsigned int);

class VIWndGenericRenderer {
public:
    void SetPassword(const char *password);
    void SetStationName(const char *name);
    int GetWndEdit();
    int GetDialog();
    char *GetStationName();
    char *GetPassword();
    int GetReturnCode();
    void SetReturnCode(int a0);
    int GetCurrentPage();

    char pad0[0x24 - 0x0];
    int f24;
    char pad28[0x34 - 0x28];
    int f34;
    int f38;
    char pad3C[0x444 - 0x3C];
    char f444;
    char pad445[0x484 - 0x445];
    char f484;
    char pad485[0x578 - 0x485];
    int f578;
};

int VIWndGenericRenderer::GetWndEdit()
{
    return f24;
}

int VIWndGenericRenderer::GetDialog()
{
    return f38;
}

char *VIWndGenericRenderer::GetStationName()
{
    return &f444;
}

char *VIWndGenericRenderer::GetPassword()
{
    return &f484;
}

int VIWndGenericRenderer::GetReturnCode()
{
    return f578;
}

void VIWndGenericRenderer::SetReturnCode(int a0)
{
    f578 = a0;
}

int VIWndGenericRenderer::GetCurrentPage()
{
    return f34;
}

#include "vicontainers.h"

class VIGUIPage;

template VIList<VIGUIPage *>::VIList();
template int VIList<VIGUIPage *>::End() const;
template int VIList<VIGUIPage *>::Next(int) const;
template int VIList<VIGUIPage *>::Size() const;


template VIList<VIGUIPage *>::~VIList();

void VIWndGenericRenderer::SetPassword(const char *password)
{
    if (password)
        strncpy(&f484, password, 0x3F);
}

void VIWndGenericRenderer::SetStationName(const char *name)
{
    if (name)
        strncpy(&f444, name, 0x3F);
}
