// Retail keeps the stores in source order; ours lets the scheduler move them. Try the orders of the stores.
void gameResetGameState()
{
    strcpy(startEntranceName, "");
    PERM_LINESWAP(
    objectDrawEnable = 1;
    engineCurrentLevelName[0] = 0;
    levelName[0xF2] = 0;
    gamePlayerLightAttenuate = 1.0f;
    floorDrawEnable = 1;
    gameAutoMapMode = 2;
    gameRecallInhibit = 0;
    cheatOn = 0;
    gameNoDraw = 0;
    hudNoDraw = 0;
    levelName[0x51] = 0;
    gameOver = 0;
    )
    MC_NewGame(0);
    textInit();
    memset(levelSeeds, 0, 0x1000);
    commInit();
    removeAllQuestsFromLog();
    playerGlobalInit();
    scriptSuperClear();
    scriptClearAllGameState();
    scriptSetGameState("needPlayers", 1);
}
