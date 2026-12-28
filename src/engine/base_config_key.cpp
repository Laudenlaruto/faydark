// Base::CConfig: finding a section.

extern "C" {
char *strcpy(char *to, const char *from);
char *strcat(char *to, const char *from);
char *strstr(const char *s, const char *wanted);
char *strchr(const char *s, int c);
}

namespace Base {

void strupr(char *s);

class CConfig {
public:
    int FindKey(char *key);

    char *text;                 // 0x00
    char *position;             // 0x04
    char name[64];              // 0x08
};

int CConfig::FindKey(char *key)
{
    if (!text)
        return 0;
    if (!key)
        return 1;
    strcpy(name, "[");
    strcat(name, key);
    strcat(name, "]");
    strupr(name);
    position = strstr(text, name);
    if (!position)
        return 0;
    position = strchr(position, ']');
    if (!position)
        return 0;
    position++;
    return 1;
}

}
