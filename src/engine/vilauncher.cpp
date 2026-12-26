// Small accessors of srs/VILauncher. The classes are partial: only the members these functions touch.

void preparePowerOff();

class VILauncher {
public:
    ~VILauncher();
    void Client();
    int UnpackAndVerify(void * a0, int a1, void ** a2, int * a3, int a4);
    void PreparePowerOff();
};

void client_main(char * a0, char * a1)
{
}

void VILauncher::Client()
{
}

int VILauncher::UnpackAndVerify(void * a0, int a1, void ** a2, int * a3, int a4)
{
    return 1;
}

VILauncher::~VILauncher()
{
}

void VILauncher::PreparePowerOff()
{
    preparePowerOff();
}
