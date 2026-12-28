// Base::CConfig: the text of a configuration file.

namespace Base {

class CConfig {
public:
    void UnloadFile();

    char *text;                 // 0x00
};

void CConfig::UnloadFile()
{
    if (text)
        delete[] text;
    text = 0;
}

}
