// Unit main/ShopDaemon.

void shopClipGridCoordinates(int *unused0, int *x, int *unused2, int *y)
{
    if (*x < 0x69) *x = 0x69;
    if (*y < 0x69) *y = 0x69;
    if (*x >= 0x259) *x = 0x258;
    if (*y >= 0x259) *y = 0x258;
}
