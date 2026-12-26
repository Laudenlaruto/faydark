// VIStation EULA reception.

class VIWndEula {
public:
    void SetText(const unsigned short *text, int length);
};

class VIStation {
public:
    void ReceiveEula(int error, const unsigned short *text, int length);

    char pad[0x15408];
    VIWndEula mEula;
};

#ifdef NONMATCHING
// retail tail-calls SetText, ours does not
void VIStation::ReceiveEula(int error, const unsigned short *text, int length)
{
    if (error != 0) {
        return;
    }
    mEula.SetText(text, length);
}
#endif
