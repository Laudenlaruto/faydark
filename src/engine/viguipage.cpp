// Small members of srs/VIGUIPage. The class is partial: only the members these functions touch.

extern "C" char *strncpy(char *, const char *, unsigned int);

class VIGUIPage {
public:
    void SetName(const char *a0);
};

void VIGUIPage::SetName(const char *a0)
{
    strncpy((char *)this, a0, 0x3F);
}
