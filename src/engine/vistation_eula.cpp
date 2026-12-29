// VIStation EULA reception.

class VIWndEula {
public:
    int SetText(const unsigned short *text, int length);
};

class VIStation {
public:
    int ReceiveEula(int error, const unsigned short *text, int length);

    char pad[0x15408];
    VIWndEula mEula;
};

int VIStation::ReceiveEula(int error, const unsigned short *text, int length)
{
    if (error == 0)
        return mEula.SetText(text, length);
}
