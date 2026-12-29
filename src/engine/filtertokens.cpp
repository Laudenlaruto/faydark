// Text for a control of a page: "|12" stands for the string of that number.

extern "C" char *strcpy(char *to, const char *from);

class VIString {
public:
    static int str16to8(char *to, unsigned int size, const unsigned short *from);
    static int strlen16(const unsigned short *text);
};

class VIStringTable {
public:
    unsigned short *GetString(int id, int language);
    unsigned short *Get(int id) { return GetString(id, language); }

    char pad0[0x30];
    int language;               // 0x30
};

class VIUI {
public:
    VIStringTable strings;      // 0x00
};

#ifdef NONMATCHING
// 55/94 aligned: retail does not treat the loop over the text as one (constants inside it), and has the first digit apart.
inline bool IsDigit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

char *FilterTokens(VIUI *ui, const char *text)
{
    static char work_buf[512];
    char copy[512];
    char *from = copy;
    char *to = work_buf;
    if (!text) {
        strcpy(work_buf, "(null)");
        return work_buf;
    }
    strcpy(copy, text);
    while (*from) {
        char c = *from++;
        if (c == '|') {
            int id = 0;
            while ((c = *from) != 0 && IsDigit(c)) {
                id = id * 10 + c - '0';
                from++;
            }
            if (id) {
                unsigned short *string = ui->strings.Get(id);
                if (string) {
                    VIString::str16to8(to, work_buf + sizeof(work_buf) - to, string);
                    to += VIString::strlen16(string);
                }
            }
        }
        if (!c)
            break;
        *to++ = c;
    }
    *to = 0;
    return work_buf;
}
#endif
