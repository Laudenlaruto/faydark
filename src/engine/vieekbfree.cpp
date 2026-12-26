// srs/VIEEDebugVU0Memory.

struct mallinfo {
    int arena;
    int ordblks;
    int smblks;
    int hblks;
    int hblkhd;
    int usmblks;
    int fsmblks;
    int uordblks;
    int fordblks;
    int keepcost;
};

extern "C" struct mallinfo mallinfo();

int VIEEKBFree()
{
    struct mallinfo info = mallinfo();
    return info.fordblks >> 10;
}
