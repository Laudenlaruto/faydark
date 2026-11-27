// Store order of the two tails (retail keeps f20 in the delay slot of netPlayerIsLocal's call).
void updateTaskBar(int p, screenStruct *s)
{
    if (multiHelpMessageOn[p] || sellMode[p] || helpMessageOn)
        return;
    int tabs = 6;
    if (shopRunning)
        tabs = 3;
    int hot = shopMouseOnHotSpot(s);
    if (netLocalPad[p].pressed & padAcceptButton) {
        if (hot >= 0) {
            ((struct pad *)&pad)[p].repeat = 0;
            netLocalPad[p].repeat = 0;
            PERM_LINESWAP(
            s->f50 = hot;
            s->f18 = 0;
            s->f1C = 0;
            s->f24 = 0;
            s->f28 = 0;
            s->f20 = 0;
            )
            if (netPlayerIsLocal(p))
                soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484930, (char *)D_00466C48), 0, 1.0f);
            PERM_LINESWAP(
            statsScreen[p].f24 = 0;
            statsScreen[p].f28 = 0;
            statsScreen[p].f18 = 0;
            s->f14 = 0;
            )
            return;
        }
    }
    int next;
    if ((netLocalPad[p].repeat & 8) || (netLocalPad[p].repeat & 2)) {
        int cur = s->f50;
        s->f14 = 0;
        if (cur > tabs - 2)
            return;
        next = cur + 1;
    } else if ((netLocalPad[p].repeat & 4) || (netLocalPad[p].repeat & 1)) {
        int cur = s->f50;
        s->f14 = 0;
        if (cur <= 0)
            return;
        next = cur - 1;
    } else {
        return;
    }
    PERM_LINESWAP(
    s->f30 = 0;
    s->f50 = next;
    s->f18 = 0;
    s->f1C = 0;
    s->f24 = 0;
    s->f28 = 0;
    s->f20 = 0;
    )
    if (netPlayerIsLocal(p))
        soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484930, (char *)D_00466C60), 0, 1.0f);
    PERM_LINESWAP(
    statsScreen[p].f24 = 0;
    statsScreen[p].f28 = 0;
    statsScreen[p].f18 = 0;
    )
}
