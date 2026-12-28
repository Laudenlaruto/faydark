// VIWndEula: SetText. The class is partial.

class VIWndEula {
public:
    void SetText(const unsigned short *newText, int length);

    char pad0[1548];
    int f60C;                   // 0x60C
    unsigned short *text;       // 0x610
};

// Tabs become spaces.
void VIWndEula::SetText(const unsigned short *newText, int length)
{
    text = new unsigned short[length + 1];
    for (int i = 0; i < length; i++) {
        text[i] = newText[i];
        if (text[i] == '\t')
            text[i] = ' ';
    }
    text[length] = 0;
    f60C = 1;
}
