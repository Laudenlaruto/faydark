// Small window Free overrides.

class VIWnd {
public:
    void RemoveChild(VIWnd *child);

    char pad[0x28];
};

class VIWndMessage : public VIWnd {
public:
    void Free();
};

class VIWndConnect : public VIWnd {
public:
    void Free();

    VIWndMessage mMessage;
};

class VIWndDnas : public VIWnd {
public:
    void Free();

    char pad2[0x498 - 0x28];
    VIWndMessage mMessage;
};

void VIWndConnect::Free()
{
    RemoveChild(&mMessage);
    mMessage.Free();
}

void VIWndDnas::Free()
{
    RemoveChild(&mMessage);
    mMessage.Free();
}
