// 113/115: retail stores objectDrawEnable, gameNoDraw, floorDrawEnable in this order (ours schedules the floorDrawEnable byte
// store first) and msg[1] = inventory[i].f38 is a `lw` in retail, a `lbu` here.
void invShutDown(int)
{
    if (!interfaceOn)
        return;
    lightPopSceneLights();
    P_Pop();
    gameCam->SetMode(1);
    engineRemoveTask(inventoryFrameRun);
    int state = inventoryLoadState;
    if (state != 0 && state != 2) {
        do {
            cdWait();
            inventoryLoad();
            state = inventoryLoadState;
        } while (state != 2);
    }
    textureReleaseCacheBuffer();
    if (inventoryLump) {
        lumpUnload(inventoryLump);
        inventoryLump = 0;
    }
    invGrid = 0;
    shopGrid = 0;
    inventoryLoadState = 0;
    coreStartLoading();
    engineRemoveTask(inventoryFrameDraw);
    msgHudSetPlayerBusy(netGetLocalPlayerNm(0), 0);
    for (int i = 0; i < 2; i++) {
        if (netPlayerIsLocal(inventory[i].f38)) {
            unsigned char msg[0x190];
            PlayerGold *g = &player[inventory[i].f38];
            int set = g->weaponSet;
            item::description *weapon = g->weaponSets[set];
            int kind = 5;
            if (weapon) {
                if (g->equipped[1] && set == 0)
                    kind = 7;
                else
                    kind = weapon->entry->weaponKind;
            }
            msg[0] = 5;
            PERM_GENERAL(msg[1] = inventory[i].f38;, msg[1] = (unsigned char)inventory[i].f38;, msg[1] = (signed char)inventory[i].f38;)
            msg[2] = kind;
            netSendMessage(invMsgHandle, msg, 3);
        }
    }
    if (!netNetworkMode)
        DLG_ForceMutexRelease();
    gameControlPaused = 60;
    PERM_LINESWAP(
    objectDrawEnable = 1;
    gameNoDraw = 0;
    floorDrawEnable = 1;
    gamePause = 0;
    )
    engineSetBlur(0x80);
    interfaceOn = 0;
}
