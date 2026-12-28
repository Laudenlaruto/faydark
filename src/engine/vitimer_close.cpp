// VITimer shutdown.

extern "C" {
int DisableIntc(int cause);
int RemoveIntcHandler(int cause, int handler);
int EnableIntc(int cause);
}

class VITimer {
public:
    static int Ready;
    static int HandlerID;
    static void Close();
};

void VITimer::Close()
{
    Ready = 0;
    DisableIntc(9);
    RemoveIntcHandler(9, HandlerID);
    EnableIntc(9);
}
