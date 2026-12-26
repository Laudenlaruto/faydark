// VIWndCombo::OnDrawSelf.

class VIUI {
public:
    void Begin2D();
    void End2D();
};

class VIWidget {
public:
    void RenderOverlay(VIUI *ui);
};

class VIWnd {
public:
    static VIUI *mUI;
    char pad[0x28];
};

class VIWndCombo : public VIWnd {
public:
    void OnDrawSelf();

    VIWidget *mWidget;
};

#ifdef NONMATCHING
// matches only with -G0 (retail engine uses no gp-relative access)
void VIWndCombo::OnDrawSelf()
{
    VIUI *ui = mUI;

    ui->Begin2D();
    mWidget->RenderOverlay(ui);
    ui->End2D();
}
#endif
