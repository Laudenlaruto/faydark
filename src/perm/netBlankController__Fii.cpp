// 6/17 aligned: same operations; retail reads/writes maxValue through one address register and the other two stores
// through a second one (the two sums are formed in opposite operand order), li -1 first.
void netBlankController(int i, int v)
{
    PERM_LINESWAP(
    padBlank[i].maxValue = v < padBlank[i].maxValue ? padBlank[i].maxValue : v;
    padBlank[i].blank = 1;
    padBlank[i].buttons = -1;
    )
}
