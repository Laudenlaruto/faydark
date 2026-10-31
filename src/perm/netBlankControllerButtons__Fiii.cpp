// 8/15 aligned: same operations; retail forms the address of padBlank[i] twice (read of maxValue, then the stores).
void netBlankControllerButtons(int i, int v, int buttons)
{
    PERM_LINESWAP(
    padBlank[i].maxValue = v < padBlank[i].maxValue ? padBlank[i].maxValue : v;
    padBlank[i].blank = 0;
    padBlank[i].buttons = buttons;
    )
}
