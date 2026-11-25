// 249/264, same size: retail stores f40 first, f3C after the four int stores, f34 last (in the call's delay slot);
// the alive-player test also multiplies with the three-operand mult.
void shopRun(int p)
{
    shopActiveFrame = frameNm;
    screenStruct *s = (screenStruct *)&shop[p];
    int who = s->f34;
    if (s->f4C != 2) {
        playerStruct *pl = (playerStruct *)&player[who];
        displayGold(pl, s);
        displayWeight(pl, s);
    }
    switch (shop[p].f4C) {
    case 3:
        doHelpfulMessage(p, who, s, -2, 0, 0);
        mainMenu(p, who);
        return;
    case 0:
        displayItems(p, who, s, 0);
        doHelpfulMessage(p, who, s, 0, 0, 0);
        break;
    case 1:
        displayItems(p, who, (screenStruct *)&inventory[p], 1);
        doHelpfulMessage(p, who, (screenStruct *)&inventory[p], 1, 0, 0);
        break;
    case 2: {
        int button = inventoryPadFindButton(padAcceptButton);
        if ((shop[0].f4C == 2 && shop[1].f4C == 2) || nmPlayers == 1) {
            msgHudSetPlayerBusy(netGetLocalPlayerNm(0), 0);
            shopKick();
        } else if (button != -1 && button != shop[p ^ 1].f34) {
            if (shop[0].f34 != button && shop[1].f34 != button && button >= 0 && shop[p].f34 != button) {
                s->f4C = 3;
                float still = 0.0f;
                PERM_LINESWAP(
                s->f3C = still;
                s->f24 = 0;
                s->f28 = 0;
                s->f18 = 0;
                s->f1C = 0;
                s->f40 = still;
                s->f14 = 0;
                s->f34 = button;
                )
                shopUnpackToGrid(button, p, 1);
            }
        } else {
            shop[p].f34 = -1;
            int alive = 0;
            for (int i = 0; i < nmPlayers; i++) {
                int other = shop[p ^ 1].f34;
                if (other >= 0 && player[other].hp > 0.0f) {
                    if (i != other && localNmPlayersAlive >= 2)
                        alive = 1;
                }
            }
            if (alive) {
                int x = s->f00;
                int mid = x + s->f08 / 2;
                int y = (int)((float)s->f0C * 0.75f);
                unsigned short text[0x80];
                textureDrawBorder(x + 0x1E, y + 0x19, 0x10E, 0x33, 4, 0x80616369, 0, 0, 0);
                fontStart(defaultFont, 5, 0x80323C3C, -1);
                usprintf(text, textGetString((char *)D_00466CC8), 0, 0, 0, 0, 0, 0, 0, 0);
                fontPrintCenteredu(mid, y + 0x23, text, 250);
                fontEnd();
            }
        }
        break;
    }
    }
}
