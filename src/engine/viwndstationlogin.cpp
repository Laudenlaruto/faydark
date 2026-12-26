// Small accessors of srs/VIWndStationLogin. The classes are partial: only the members these functions touch.

extern "C" char *strcpy(char *, const char *);

class VIWndStationLogin {
public:
    void GetLogin(char *out);
    void GetPassword(char *out);
    void SetLogin(const char *login);
    void SetPassword(const char *password);
    char unknown0[0x24];
    char login[0x100];
    char password[0x100];
    void Free();
    void OnKeyUp(int a0);
};

void VIWndStationLogin::Free()
{
}

void VIWndStationLogin::OnKeyUp(int a0)
{
}

void VIWndStationLogin::SetLogin(const char *text)
{
    strcpy(login, text);
}

void VIWndStationLogin::SetPassword(const char *text)
{
    strcpy(password, text);
}

void VIWndStationLogin::GetLogin(char *out)
{
    strcpy(out, login);
}

void VIWndStationLogin::GetPassword(char *out)
{
    strcpy(out, password);
}
