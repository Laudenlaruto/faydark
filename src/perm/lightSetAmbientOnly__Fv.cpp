// 9/13 aligned: bases are right, the scheduler emits the nine stores in another order than retail's
// D0,E0,A,D3,D2,D1,E3,E2,E1 (D = charDirect, E = charDirect2, A = ambientOnly).
void lightSetAmbientOnly()
{
    PERM_LINESWAP(
    charDirect[0] = 0;
    charDirect2[0] = 0;
    ambientOnly = 1;
    charDirect[3] = 0;
    charDirect[2] = 0;
    charDirect[1] = 0;
    charDirect2[3] = 0;
    charDirect2[2] = 0;
    charDirect2[1] = 0;
    )
}
